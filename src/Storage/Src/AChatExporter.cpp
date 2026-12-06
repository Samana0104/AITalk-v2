#include "AChatExporter.h"

#include <QDateTime>
#include <QRegularExpression>
#include <QSaveFile>

#include "AChatSession.h"
#include "ADataManager.h"
#include "AMembers.h"

namespace AITalk
{

QString AChatExporter::GetSuggestedFileName(const AChatSession& session)
{
    static const QRegularExpression bad(QStringLiteral(R"([\\/:*?"<>|]+)"));
    QString name = session.GetTitle();
    name.replace(bad, QStringLiteral("_"));
    return QStringLiteral("%1-%2.md").arg(name, QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmm")));
}

bool AChatExporter::ExportMarkdown(const AChatSession& session, const QString& userName, const QString& filePath, QString* error)
{
    QString out;
    out += QStringLiteral("# %1\n\n").arg(session.GetTitle());
    out += Text("export.exportedAt", QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm"))) + QLatin1Char('\n');
    out += Text("export.messageCount", session.GetMessages().size()) + QStringLiteral("\n\n---\n\n");

    for(const AChatMessage& m : session.GetMessages())
    {
        const QString when = QDateTime::fromMSecsSinceEpoch(m.ts).toString(QStringLiteral("yyyy-MM-dd HH:mm"));
        if(m.IsSystem())
        {
            out += QStringLiteral("_%1 · %2_\n\n").arg(m.text, when);
            continue;
        }
        out += QStringLiteral("**%1** · %2").arg(AMembers::GetDisplayName(m.from, userName), when);
        if(!m.model.isEmpty())
        {
            out += QStringLiteral(" · `%1`").arg(m.model);
        }
        out += QStringLiteral("\n\n");
        if(const AChatMessage* r = session.ById(m.replyTo))
        {
            out += QStringLiteral("> ↪ %1: %2\n\n").arg(AMembers::GetDisplayName(r->from, userName), r->GetDisplayText().left(80).simplified());
        }
        out += m.GetDisplayText() + QStringLiteral("\n\n");
        if(!m.reactions.isEmpty())
        {
            QStringList parts;
            for(auto it = m.reactions.cbegin(); it != m.reactions.cend(); ++it)
            {
                parts << QStringLiteral("%1 %2").arg(it.key()).arg(it.value().size());
            }
            out += Text("export.reactions", parts.join(QStringLiteral(" · "))) + QStringLiteral("\n\n");
        }
    }

    QSaveFile f(filePath);
    if(!f.open(QIODevice::WriteOnly))
    {
        if(error)
        {
            *error = f.errorString();
        }
        return false;
    }
    f.write(out.toUtf8());
    if(!f.commit())
    {
        if(error)
        {
            *error = f.errorString();
        }
        return false;
    }
    return true;
}

}
