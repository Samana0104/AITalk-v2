#include "AMessageModel.h"

#include <QClipboard>
#include <QDateTime>
#include <QGuiApplication>
#include <QRegularExpression>

#include "AChatSession.h"
#include "AEmoticons.h"
#include "AMembers.h"

namespace AITalk
{

namespace
{

constexpr int PAGE_SIZE = 50;
constexpr int REPLY_EXCERPT_CHARS = 60;

QString MakeExcerpt(const AChatMessage& message)
{
    static const QRegularExpression markdownMarks(QStringLiteral("[*_`#>~]+"));
    return message.GetDisplayText().remove(markdownMarks).simplified();
}

QString MakeMeta(const AChatMessage& message)
{
    QString meta = QDateTime::fromMSecsSinceEpoch(message.ts).toString(QStringLiteral("HH:mm"));
    if(!message.model.isEmpty())
    {
        meta += QStringLiteral(" · ") + message.model;
    }
    if(message.boosted)
    {
        meta += QStringLiteral(" · 🔥");
    }
    return meta;
}

}

AMessageModel::AMessageModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

void AMessageModel::SetSession(AChatSession* newSession)
{
    beginResetModel();
    if(this->session)
    {
        this->session->disconnect(this);
    }
    this->session = newSession;
    const int total = newSession ? static_cast<int>(newSession->GetMessages().size()) : 0;
    this->newestIndex = total - 1;
    this->shownCount = qMin(total, PAGE_SIZE);
    if(newSession)
    {
        connect(newSession, &AChatSession::messageAdded, this, &AMessageModel::OnMessageAdded);
        connect(newSession, &AChatSession::messageUpdated, this, &AMessageModel::OnMessageUpdated);
    }
    endResetModel();
}

void AMessageModel::SetUserName(const QString& name)
{
    if(name == this->userName)
    {
        return;
    }
    this->userName = name;
    if(this->shownCount > 0)
    {
        emit dataChanged(index(0), index(this->shownCount - 1));
    }
}

int AMessageModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : this->shownCount;
}

QVariant AMessageModel::data(const QModelIndex& index, int role) const
{
    if(!this->session || !checkIndex(index, CheckIndexOption::IndexIsValid))
    {
        return {};
    }
    const AChatMessage& message = this->session->GetMessages().at(this->newestIndex - index.row());
    const AMemberInfo* member = AMembers::Find(message.from);

    switch(static_cast<ARole>(role))
    {
    case ARole::MESSAGE_ID:
        return message.id;
    case ARole::IS_USER:
        return message.IsUser();
    case ARole::IS_SYSTEM:
        return message.IsSystem();
    case ARole::KIND:
        return message.kind;
    case ARole::BODY:
        return message.GetDisplayText();
    case ARole::AUTHOR_NAME:
        return AMembers::GetDisplayName(message.from, this->userName);
    case ARole::AUTHOR_COLOR:
        return AMembers::ColorOf(message.from);
    case ARole::AVATAR_SOURCE:
        return member ? member->GetAvatarSource() : QString();
    case ARole::AVATAR_COLOR:
        return member ? member->avatarBg : QColor();
    case ARole::META:
        return MakeMeta(message);
    case ARole::IS_BOOSTED:
        return message.boosted;
    case ARole::EMOTICON_SOURCE:
    {
        const QString path = AEmoticons::GetResourcePath(message.from, message.emoticon);
        return path.isEmpty() ? QString() : QStringLiteral("qrc") + path;
    }
    case ARole::REPLY_TEXT:
        return MakeReplyText(message);
    case ARole::REACTIONS:
        return MakeReactions(message);
    }
    return {};
}

QHash<int, QByteArray> AMessageModel::roleNames() const
{
    return {
        { static_cast<int>(ARole::MESSAGE_ID), "messageId" },
        { static_cast<int>(ARole::IS_USER), "isUser" },
        { static_cast<int>(ARole::IS_SYSTEM), "isSystem" },
        { static_cast<int>(ARole::KIND), "kind" },
        { static_cast<int>(ARole::BODY), "body" },
        { static_cast<int>(ARole::AUTHOR_NAME), "authorName" },
        { static_cast<int>(ARole::AUTHOR_COLOR), "authorColor" },
        { static_cast<int>(ARole::AVATAR_SOURCE), "avatarSource" },
        { static_cast<int>(ARole::AVATAR_COLOR), "avatarColor" },
        { static_cast<int>(ARole::META), "meta" },
        { static_cast<int>(ARole::IS_BOOSTED), "isBoosted" },
        { static_cast<int>(ARole::EMOTICON_SOURCE), "emoticonSource" },
        { static_cast<int>(ARole::REPLY_TEXT), "replyText" },
        { static_cast<int>(ARole::REACTIONS), "reactions" },
    };
}

bool AMessageModel::canFetchMore(const QModelIndex& parent) const
{
    return !parent.isValid() && this->shownCount <= this->newestIndex;
}

void AMessageModel::fetchMore(const QModelIndex& parent)
{
    const int more = qMin(PAGE_SIZE, this->newestIndex + 1 - this->shownCount);
    if(parent.isValid() || more <= 0)
    {
        return;
    }
    beginInsertRows({}, this->shownCount, this->shownCount + more - 1);
    this->shownCount += more;
    endInsertRows();
}

QVariantMap AMessageModel::GetReplyPreview(qint64 messageId) const
{
    const AChatMessage* message = this->session ? this->session->ById(messageId) : nullptr;
    if(!message)
    {
        return {};
    }
    return {
        { QStringLiteral("author"), AMembers::GetDisplayName(message->from, this->userName) },
        { QStringLiteral("excerpt"), message->GetDisplayText().simplified() },
    };
}

void AMessageModel::CopyMessage(qint64 messageId) const
{
    if(const AChatMessage* message = this->session ? this->session->ById(messageId) : nullptr)
    {
        QGuiApplication::clipboard()->setText(message->GetDisplayText());
    }
}

void AMessageModel::OnMessageAdded()
{
    beginInsertRows({}, 0, 0);
    ++this->newestIndex;
    ++this->shownCount;
    endInsertRows();
}

void AMessageModel::OnMessageUpdated(const AChatMessage& message)
{
    const int row = this->newestIndex - this->session->IndexOf(message.id);
    if(row >= 0 && row < this->shownCount)
    {
        emit dataChanged(index(row), index(row), { static_cast<int>(ARole::REACTIONS) });
    }
}

QString AMessageModel::MakeReplyText(const AChatMessage& message) const
{
    const AChatMessage* target = this->session->ById(message.replyTo);
    if(!target)
    {
        return {};
    }
    return QStringLiteral("↪ %1: %2").arg(AMembers::GetDisplayName(target->from, this->userName), MakeExcerpt(*target).left(REPLY_EXCERPT_CHARS));
}

QVariantList AMessageModel::MakeReactions(const AChatMessage& message) const
{
    QVariantList out;
    for(auto it = message.reactions.cbegin(); it != message.reactions.cend(); ++it)
    {
        if(it.value().isEmpty())
        {
            continue;
        }
        QStringList names;
        for(const QString& who : it.value())
        {
            names << AMembers::GetDisplayName(who, this->userName);
        }
        out << QVariantMap{
            { QStringLiteral("emoji"), it.key() },
            { QStringLiteral("count"), it.value().size() },
            { QStringLiteral("isMine"), it.value().contains(AMembers::USER) },
            { QStringLiteral("names"), names.join(QStringLiteral(", ")) },
        };
    }
    return out;
}

}
