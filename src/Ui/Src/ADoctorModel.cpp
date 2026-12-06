#include "ADoctorModel.h"

#include <QRegularExpression>

#include "AAgentHub.h"
#include "ACliLocator.h"
#include "ACliProcess.h"
#include "ADataManager.h"
#include "AMembers.h"

namespace AITalk
{

namespace
{
constexpr int VERSION_TIMEOUT_MS = 20000;
constexpr int MAX_VERSION_CHARS = 40;
}

ADoctorModel::ADoctorModel(AAgentHub* hub, QObject* parent)
    : QAbstractListModel(parent)
    , hub(hub)
{
}

QString ADoctorModel::GetSummary() const
{
    return this->summary;
}

QString ADoctorModel::GetInstallText() const
{
    return this->installText;
}

int ADoctorModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(this->rows.size());
}

QVariant ADoctorModel::data(const QModelIndex& index, int role) const
{
    if(!checkIndex(index, CheckIndexOption::IndexIsValid))
    {
        return {};
    }
    const ARow& row = this->rows.at(index.row());
    switch(static_cast<ARole>(role))
    {
    case ARole::NAME:
        return row.name;
    case ARole::CLI:
        return row.cli;
    case ARole::STATUS_TEXT:
        return row.statusText;
    case ARole::VERSION:
        return row.version;
    case ARole::PATH:
        return row.path;
    }
    return {};
}

QHash<int, QByteArray> ADoctorModel::roleNames() const
{
    return {
        { static_cast<int>(ARole::NAME), "name" },
        { static_cast<int>(ARole::CLI), "cli" },
        { static_cast<int>(ARole::STATUS_TEXT), "statusText" },
        { static_cast<int>(ARole::VERSION), "version" },
        { static_cast<int>(ARole::PATH), "path" },
    };
}

void ADoctorModel::RunChecks()
{
    this->hub->RefreshBins();
    const int currentCheck = ++this->checkCount;

    int foundCount = 0;
    QStringList installCommands;
    beginResetModel();
    this->rows.clear();
    for(const AMemberInfo& member : AMembers::GetAll())
    {
        const QString path = this->hub->BinOf(member.id);
        const bool isFound = !path.isEmpty();
        this->rows.append({ member.name, member.cli, isFound ? Text("doctor.statusChecking") : Text("doctor.statusMissing"), {}, isFound ? path : QStringLiteral("-") });
        if(isFound)
        {
            ++foundCount;
        }
        else
        {
            installCommands << QStringLiteral("# %1\n%2").arg(member.name, ACliLocator::GetInstallHint(member.cli));
        }
    }
    endResetModel();

    this->installText = installCommands.isEmpty() ? Text("doctor.allFound") : installCommands.join(QStringLiteral("\n\n"));
    this->summary = Text("doctor.summary", foundCount, this->rows.size());
    emit checked();

    for(int row = 0; row < this->rows.size(); ++row)
    {
        const QString path = this->hub->BinOf(AMembers::GetAll().at(row).id);
        if(path.isEmpty())
        {
            continue;
        }
        auto* process = new ACliProcess(this);
        connect(process, &ACliProcess::finished, this, [this, process, row, currentCheck](const ACliResult& result)
                {
                    if(currentCheck == this->checkCount)
                    {
                        OnVersionReceived(row, result);
                    }
                    process->deleteLater();
                });
        process->Start(path, { QStringLiteral("--version") }, {}, {}, VERSION_TIMEOUT_MS);
    }
}

void ADoctorModel::OnVersionReceived(int row, const ACliResult& result)
{
    static const QRegularExpression versionPattern(QStringLiteral(R"(\d+\.\d+(\.\d+)?)"));
    const QString output = QString::fromUtf8(result.out + result.err).trimmed();
    const QString version = versionPattern.match(output).captured(0);

    ARow& target = this->rows[row];
    target.version = version.isEmpty() ? output.section(QLatin1Char('\n'), 0, 0).left(MAX_VERSION_CHARS) : version;
    target.statusText = result.exitCode == 0 ? Text("doctor.statusOk") : Text("doctor.statusFailed");
    emit dataChanged(index(row), index(row));
}

}
