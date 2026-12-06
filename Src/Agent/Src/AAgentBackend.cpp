#include "AAgentBackend.h"

#include <QSaveFile>
#include <QUuid>

namespace AITalk
{

AAgentReply AAgentReply::FromProcess(const ACliResult& r, const QString& text)
{
    AAgentReply reply;
    reply.text = text;
    reply.ms = r.ms;
    reply.ok = r.exitCode == 0 && !r.timedOut && !text.trimmed().isEmpty();
    if(!reply.ok)
    {
        reply.detail = QStringLiteral("exit=%1%2 %3")
                           .arg(r.exitCode)
                           .arg(r.timedOut ? QStringLiteral(" (timeout)") : QString())
                           .arg(QString::fromUtf8(r.err.right(600)));
    }
    return reply;
}

AProcessAgentCall::AProcessAgentCall(Parser parser, QObject* parent)
    : AAgentCall(parent)
    , parser(std::move(parser))
    , process(new ACliProcess(this))
{
    connect(this->process, &ACliProcess::finished, this, [this](const ACliResult& r)
            {
                if(!this->aborted)
                {
                    emit finished(this->parser(r));
                }
                deleteLater();
            });
}

void AProcessAgentCall::Run(const QString& program, const QStringList& args, const QByteArray& input,
                            const QString& workDir, int timeoutMs, const QProcessEnvironment& env)
{
    if(program.isEmpty())
    {
        ACliResult r;
        r.failedToStart = true;
        r.err = "CLI not found";
        QMetaObject::invokeMethod(this, [this, r]
                                  {
                                      if(!this->aborted)
                                      {
                                          emit finished(this->parser(r));
                                      }
                                      deleteLater();
                                  },
                                  Qt::QueuedConnection);
        return;
    }
    this->process->Start(program, args, input, workDir, timeoutMs, env);
}

void AProcessAgentCall::Abort()
{
    this->aborted = true;
    if(this->process->IsRunning())
    {
        this->process->Kill(); // 끝나면 finished 핸들러에서 deleteLater
    }
    else
    {
        deleteLater();
    }
}

bool ABackendUtil::WriteText(const QString& path, const QString& text)
{
    QSaveFile f(path);
    if(!f.open(QIODevice::WriteOnly))
    {
        return false;
    }
    f.write(text.toUtf8());
    return f.commit();
}

QString ABackendUtil::UniqueName(const QString& prefix, const QString& suffix)
{
    return prefix + QUuid::createUuid().toString(QUuid::WithoutBraces) + suffix;
}

}
