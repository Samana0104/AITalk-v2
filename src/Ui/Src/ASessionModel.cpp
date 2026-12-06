#include "ASessionModel.h"

#include <QDateTime>
#include <QRegularExpression>

#include "AChatSession.h"
#include "ADataManager.h"
#include "AMembers.h"
#include "ASessionManager.h"

namespace AITalk
{

namespace
{

constexpr int REBUILD_DELAY_MS = 150;
constexpr qint64 MINUTE_SEC = 60;
constexpr qint64 HOUR_SEC = 60 * MINUTE_SEC;
constexpr qint64 DAY_SEC = 24 * HOUR_SEC;

QString MakePreview(const AChatSession& session)
{
    static const QRegularExpression markdownMarks(QStringLiteral("[*_`#>~]+"));
    const QList<AChatMessage>& all = session.GetMessages();
    for(auto it = all.crbegin(); it != all.crend(); ++it)
    {
        if(!it->IsSystem() && !it->GetDisplayText().isEmpty())
        {
            return QStringLiteral("%1: %2").arg(AMembers::GetDisplayName(it->from, Text("common.me")),
                                                it->GetDisplayText().remove(markdownMarks).simplified());
        }
    }
    return Text("sessions.empty");
}

QString MakeRelativeTime(qint64 ts)
{
    const qint64 secs = (QDateTime::currentMSecsSinceEpoch() - ts) / 1000;
    if(secs < MINUTE_SEC)
    {
        return Text("time.justNow");
    }
    if(secs < HOUR_SEC)
    {
        return Text("time.minutesAgo", secs / MINUTE_SEC);
    }
    if(secs < DAY_SEC)
    {
        return Text("time.hoursAgo", secs / HOUR_SEC);
    }
    if(secs < 2 * DAY_SEC)
    {
        return Text("time.yesterday");
    }
    return QDateTime::fromMSecsSinceEpoch(ts).toString(QStringLiteral("M/d"));
}

}

ASessionModel::ASessionModel(ASessionManager* manager, QObject* parent)
    : QAbstractListModel(parent)
    , manager(manager)
{
    this->rebuildTimer.setSingleShot(true);
    this->rebuildTimer.setInterval(REBUILD_DELAY_MS);
    connect(&this->rebuildTimer, &QTimer::timeout, this, &ASessionModel::Rebuild);
    connect(manager, &ASessionManager::sessionsChanged, &this->rebuildTimer, qOverload<>(&QTimer::start));
    connect(manager, &ASessionManager::currentChanged, &this->rebuildTimer, qOverload<>(&QTimer::start));
    Rebuild();
}

QString ASessionModel::GetQuery() const
{
    return this->query;
}

void ASessionModel::SetQuery(const QString& text)
{
    if(text == this->query)
    {
        return;
    }
    this->query = text;
    emit queryChanged();
    this->rebuildTimer.start();
}

int ASessionModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(this->rows.size());
}

QVariant ASessionModel::data(const QModelIndex& index, int role) const
{
    if(!checkIndex(index, CheckIndexOption::IndexIsValid))
    {
        return {};
    }
    const ARow& row = this->rows.at(index.row());
    switch(static_cast<ARole>(role))
    {
    case ARole::SESSION_ID:
        return row.sessionId;
    case ARole::TITLE:
        return row.title;
    case ARole::PREVIEW:
        return row.preview;
    case ARole::TIME_TEXT:
        return row.timeText;
    case ARole::IS_CURRENT:
        return this->manager->GetCurrent() && this->manager->GetCurrent()->GetId() == row.sessionId;
    }
    return {};
}

QHash<int, QByteArray> ASessionModel::roleNames() const
{
    return {
        { static_cast<int>(ARole::SESSION_ID), "sessionId" },
        { static_cast<int>(ARole::TITLE), "title" },
        { static_cast<int>(ARole::PREVIEW), "preview" },
        { static_cast<int>(ARole::TIME_TEXT), "timeText" },
        { static_cast<int>(ARole::IS_CURRENT), "isCurrent" },
    };
}

void ASessionModel::CreateSession()
{
    SetQuery({});
    this->manager->SetCurrent(this->manager->CreateSession());
}

void ASessionModel::SelectSession(const QString& sessionId)
{
    this->manager->SetCurrent(this->manager->Find(sessionId));
}

void ASessionModel::RenameSession(const QString& sessionId, const QString& title)
{
    this->manager->RenameSession(this->manager->Find(sessionId), title);
}

void ASessionModel::RemoveSession(const QString& sessionId)
{
    this->manager->RemoveSession(this->manager->Find(sessionId));
}

void ASessionModel::Rebuild()
{
    beginResetModel();
    this->rows.clear();
    if(this->query.trimmed().isEmpty())
    {
        for(const AChatSession* session : this->manager->GetSessions())
        {
            this->rows.append({ session->GetId(), session->GetTitle(), MakePreview(*session), MakeRelativeTime(session->GetUpdatedAt()) });
        }
    }
    else
    {
        for(const ASessionManager::ASearchHit& hit : this->manager->Search(this->query))
        {
            this->rows.append({ hit.session->GetId(), hit.session->GetTitle(), hit.excerpt, MakeRelativeTime(hit.session->GetUpdatedAt()) });
        }
    }
    endResetModel();
}

}
