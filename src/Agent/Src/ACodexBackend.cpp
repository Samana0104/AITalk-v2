#include "ACodexBackend.h"

#include <QDir>
#include <QFile>

namespace AITalk
{

AAgentCall* ACodexBackend::Start(const QString& bin, const AAgentRequest& req, QObject* parent)
{
    const QString outFile = QDir(req.workDir).filePath(ABackendUtil::UniqueName(QStringLiteral("reply-"), QStringLiteral(".txt")));
    const QString effort = req.effort.isEmpty() ? QStringLiteral("low") : req.effort;

    const QStringList args{
        QStringLiteral("exec"),
        QStringLiteral("-m"),
        req.model,
        QStringLiteral("-c"),
        QStringLiteral("model_reasoning_effort=\"%1\"").arg(effort),
        QStringLiteral("--skip-git-repo-check"),
        QStringLiteral("--ignore-user-config"),
        QStringLiteral("--ephemeral"),
        QStringLiteral("-s"),
        QStringLiteral("read-only"),
        QStringLiteral("--disable"),
        QStringLiteral("shell_tool"),
        QStringLiteral("--disable"),
        QStringLiteral("computer_use"),
        QStringLiteral("--disable"),
        QStringLiteral("browser_use"),
        QStringLiteral("--disable"),
        QStringLiteral("apps"),
        QStringLiteral("-c"),
        QStringLiteral("web_search=\"disabled\""),
        QStringLiteral("-c"),
        QStringLiteral("windows.sandbox=\"unelevated\""),
        QStringLiteral("--color"),
        QStringLiteral("never"),
        QStringLiteral("-o"),
        outFile,
        QStringLiteral("-"),
    };
    const QString input = req.brief + QStringLiteral("\n\n=====\n\n") + req.turn;

    auto* call = new AProcessAgentCall([outFile](const ACliResult& r)
                                       {
                                           QString text;
                                           QFile f(outFile);
                                           if(f.open(QIODevice::ReadOnly))
                                           {
                                               text = QString::fromUtf8(f.readAll());
                                               f.close();
                                               f.remove();
                                           }
                                           return AAgentReply::FromProcess(r, text);
                                       },
                                       parent);
    call->Run(bin, args, input.toUtf8(), req.workDir, req.timeoutMs);
    return call;
}

}
