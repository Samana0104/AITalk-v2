#include "AMemberModel.h"

#include "AAgentHub.h"
#include "ADataManager.h"
#include "AMembers.h"
#include "ARoomEngine.h"

namespace AITalk
{

namespace
{

QString MakeStatusText(const QString& status)
{
    return Text(QStringLiteral("status.") + status);
}

QString MakeActivityText(const QString& status, bool isBoosting)
{
    if(status == QLatin1String("typing"))
    {
        return Text("status.typing");
    }
    if(status == QLatin1String("reading"))
    {
        return isBoosting ? Text("status.thinkingHard") : Text("status.reading");
    }
    return {};
}

}

AMemberModel::AMemberModel(const ARoomEngine* engine, const AAgentHub* hub, QObject* parent)
    : QAbstractListModel(parent)
    , engine(engine)
    , hub(hub)
{
    connect(engine, &ARoomEngine::memberChanged, this, &AMemberModel::OnMemberChanged);
}

int AMemberModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(AMembers::GetAll().size());
}

QVariant AMemberModel::data(const QModelIndex& index, int role) const
{
    if(!checkIndex(index, CheckIndexOption::IndexIsValid))
    {
        return {};
    }
    const AMemberInfo& member = AMembers::GetAll().at(index.row());
    const AMemberRuntime& runtime = this->engine->GetRuntime(member.id);
    const QString status = this->engine->StatusOf(member.id);

    switch(static_cast<ARole>(role))
    {
    case ARole::MEMBER_ID:
        return member.id;
    case ARole::NAME:
        return member.name;
    case ARole::AVATAR_SOURCE:
        return member.GetAvatarSource();
    case ARole::AVATAR_COLOR:
        return member.avatarBg;
    case ARole::STATUS:
        return status;
    case ARole::STATUS_TEXT:
        return MakeStatusText(status);
    case ARole::ACTIVITY_TEXT:
        return MakeActivityText(status, runtime.deepNow);
    case ARole::MODEL_NAME:
        return this->hub->IsAvailable(member.id) ? this->engine->ModelLabelOf(member.id) : Text("member.noCli");
    case ARole::STATS_TEXT:
        return runtime.calls > 0 ? Text("member.stats").arg(runtime.calls).arg(static_cast<double>(runtime.lastMs) / 1000.0, 0, 'f', 1) : Text("member.noCalls");
    case ARole::LAST_ERROR:
        return runtime.lastError;
    case ARole::CLI_PATH:
        return this->hub->BinOf(member.id);
    case ARole::IS_BOOSTING:
        return runtime.deepNow;
    }
    return {};
}

QHash<int, QByteArray> AMemberModel::roleNames() const
{
    return {
        { static_cast<int>(ARole::MEMBER_ID), "memberId" },
        { static_cast<int>(ARole::NAME), "name" },
        { static_cast<int>(ARole::AVATAR_SOURCE), "avatarSource" },
        { static_cast<int>(ARole::AVATAR_COLOR), "avatarColor" },
        { static_cast<int>(ARole::STATUS), "status" },
        { static_cast<int>(ARole::STATUS_TEXT), "statusText" },
        { static_cast<int>(ARole::ACTIVITY_TEXT), "activityText" },
        { static_cast<int>(ARole::MODEL_NAME), "modelName" },
        { static_cast<int>(ARole::STATS_TEXT), "statsText" },
        { static_cast<int>(ARole::LAST_ERROR), "lastError" },
        { static_cast<int>(ARole::CLI_PATH), "cliPath" },
        { static_cast<int>(ARole::IS_BOOSTING), "isBoosting" },
    };
}

void AMemberModel::Refresh()
{
    emit dataChanged(index(0), index(rowCount() - 1));
}

QVariantList AMemberModel::FindMentions(const QString& prefix) const
{
    const QString query = prefix.toLower();
    QVariantList out;
    for(const AMemberInfo& member : AMembers::GetAll())
    {
        bool isMatch = member.name.toLower().startsWith(query);
        for(const QString& alias : member.aliases)
        {
            isMatch = isMatch || alias.startsWith(query);
        }
        if(isMatch)
        {
            out << QVariantMap{
                { QStringLiteral("name"), member.name },
                { QStringLiteral("avatarSource"), member.GetAvatarSource() },
                { QStringLiteral("avatarColor"), member.avatarBg },
            };
        }
    }
    return out;
}

void AMemberModel::OnMemberChanged(const QString& memberId)
{
    const int row = static_cast<int>(AMembers::GetIds().indexOf(memberId));
    if(row >= 0)
    {
        emit dataChanged(index(row), index(row));
    }
}

}
