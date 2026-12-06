#pragma once

#include <QObject>
#include <QPointer>
#include <QtQml/qqmlregistration.h>

namespace AITalk
{

class AChatSession;
class ARoomEngine;

// 현재 방(세션)과 대화 엔진을 QML 에 묶는다.
class ARoomController final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("AApplication.room 을 사용한다")
    Q_PROPERTY(QString sessionId READ GetSessionId NOTIFY sessionChanged)
    Q_PROPERTY(QString title READ GetTitle WRITE SetTitle NOTIFY roomChanged)
    Q_PROPERTY(QString speed READ GetSpeed WRITE SetSpeed NOTIFY roomChanged)
    Q_PROPERTY(QString boostMode READ GetBoostMode WRITE SetBoostMode NOTIFY roomChanged)
    Q_PROPERTY(bool isRunning READ IsRunning WRITE SetRunning NOTIFY stateChanged)
    Q_PROPERTY(bool isSleeping READ IsSleeping NOTIFY stateChanged)

public:
    explicit ARoomController(ARoomEngine* engine, QObject* parent = nullptr);

    void SetSession(AChatSession* newSession);

    [[nodiscard]] QString GetSessionId() const;
    [[nodiscard]] QString GetTitle() const;
    void SetTitle(const QString& title);
    [[nodiscard]] QString GetSpeed() const;
    void SetSpeed(const QString& speed);
    [[nodiscard]] QString GetBoostMode() const;
    void SetBoostMode(const QString& mode);
    [[nodiscard]] bool IsRunning() const;
    void SetRunning(bool isOn);
    [[nodiscard]] bool IsSleeping() const;

    Q_INVOKABLE void SendText(const QString& text, qint64 replyTo);
    Q_INVOKABLE void React(qint64 messageId, const QString& emoji);
    Q_INVOKABLE bool IsMemberEnabled(const QString& memberId) const;
    Q_INVOKABLE void SetMemberEnabled(const QString& memberId, bool isEnabled);
    Q_INVOKABLE QString ReadNote(const QString& memberId) const;
    Q_INVOKABLE void WriteNote(const QString& memberId, const QString& text);

signals:
    void sessionChanged();
    void roomChanged();
    void stateChanged();
    void noteChanged(const QString& memberId);

private:
    ARoomEngine* engine;
    QPointer<AChatSession> session;
};

}
