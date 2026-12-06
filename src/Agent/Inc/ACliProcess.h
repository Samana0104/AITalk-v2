#pragma once

#include <QByteArray>
#include <QElapsedTimer>
#include <QObject>
#include <QProcess>
#include <QProcessEnvironment>
#include <QTimer>

namespace AITalk
{

struct ACliResult
{
    int exitCode = -1;
    bool timedOut = false;
    bool failedToStart = false;
    QByteArray out;
    QByteArray err;
    qint64 ms = 0;
};

// 헤드리스 CLI 한 번 실행: stdin 을 넣고, 시간 제한을 걸고, stdout/stderr 를 모은다.
// 시간이 지나거나 kill() 하면 자식 프로세스 트리까지 끝낸다.
// finished 는 항상 이벤트 루프를 한 번 거쳐서(queued) 딱 한 번 나온다.
class ACliProcess final : public QObject
{
    Q_OBJECT
public:
    explicit ACliProcess(QObject* parent = nullptr);
    ~ACliProcess() override;

    void Start(const QString& program, const QStringList& args, const QByteArray& input,
               const QString& workDir, int timeoutMs,
               const QProcessEnvironment& env = QProcessEnvironment::systemEnvironment());
    void Kill();
    [[nodiscard]] bool IsRunning() const;

signals:
    void finished(const ACliResult& result);

private:
    void Finish(int exitCode, bool failedToStart);
    void KillTree();

    QProcess process;
    QTimer timer;
    QElapsedTimer clock;
    QByteArray input;
    QByteArray standardOutput;
    QByteArray standardError;
    bool timedOut = false;
    bool done = false;
};

}
