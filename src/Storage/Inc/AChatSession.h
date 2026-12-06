#pragma once

#include <QHash>
#include <QList>
#include <QMap>
#include <QObject>
#include <QString>

#include "AChatMessage.h"

namespace AITalk
{

// 대화방(세션) 하나. 폴더 하나에 저장된다.
//   session.json     제목, 방 설정(속도·진심모드·참여 멤버), 멤버별 읽은 위치
//   messages.jsonl   메시지 (추가만 하는 로그. 반응은 별도 레코드로 덧붙인다)
//   notes/<id>.md    멤버 개인 메모
//   logs/<id>.log    CLI 호출 기록 (디버깅용)
class AChatSession final : public QObject
{
    Q_OBJECT
public:
    explicit AChatSession(const QString& dir, QObject* parent = nullptr);
    static AChatSession* Create(const QString& parentDir, const QString& title, const QString& speed,
                                const QString& boostMode, QObject* parent = nullptr);

    [[nodiscard]] QString GetId() const
    {
        return this->sessionId;
    }
    [[nodiscard]] QString GetDir() const
    {
        return this->directory;
    }
    [[nodiscard]] QString GetTitle() const
    {
        return this->sessionTitle;
    }
    void SetTitle(const QString& title);
    [[nodiscard]] qint64 GetCreatedAt() const
    {
        return this->creationTime;
    }
    [[nodiscard]] qint64 GetUpdatedAt() const
    {
        return this->lastUpdateTime;
    }

    // 방 설정
    [[nodiscard]] QString GetSpeed() const
    {
        return this->conversationSpeed;
    }
    void SetSpeed(const QString& speed);
    [[nodiscard]] QString GetBoostMode() const
    {
        return this->boostPolicy;
    }
    void SetBoostMode(const QString& mode);
    [[nodiscard]] bool IsMemberEnabled(const QString& memberId) const;
    void SetMemberEnabled(const QString& memberId, bool enabled);
    [[nodiscard]] qint64 SeenOf(const QString& memberId) const;
    void SetSeen(const QString& memberId, qint64 messageId);

    // 메시지
    [[nodiscard]] const QList<AChatMessage>& GetMessages() const
    {
        return this->messageHistory;
    }
    [[nodiscard]] const AChatMessage* ById(qint64 id) const;
    [[nodiscard]] int IndexOf(qint64 id) const;
    [[nodiscard]] qint64 GetLastId() const
    {
        return this->nextId - 1;
    }
    [[nodiscard]] const AChatMessage* GetLastMessage() const;
    [[nodiscard]] QList<AChatMessage> After(qint64 id) const;
    [[nodiscard]] QList<AChatMessage> Recent(int n) const;

    AChatMessage AddMessage(AChatMessage m);
    // 같은 사람이 같은 이모지는 한 번만.
    bool ApplyReaction(qint64 targetId, const QString& by, const QString& emoji);

    // 개인 메모
    [[nodiscard]] QString ReadNote(const QString& memberId) const;
    void WriteNote(const QString& memberId, const QString& text);
    void AppendNote(const QString& memberId, const QString& line);

    void Log(const QString& who, const QString& text) const;

signals:
    void messageAdded(const AChatMessage& message);
    void messageUpdated(const AChatMessage& message);
    void noteChanged(const QString& memberId);
    void metaChanged();

private:
    void LoadMeta();
    void SaveMeta() const;
    void LoadMessages();
    void AppendRecord(const QJsonObject& record) const;
    AChatMessage* MutableById(qint64 id);
    [[nodiscard]] QString NotePath(const QString& memberId) const;

    QString directory;
    QString sessionId;
    QString sessionTitle;
    qint64 creationTime = 0;
    qint64 lastUpdateTime = 0;
    QString conversationSpeed;
    QString boostPolicy;
    QMap<QString, bool> enabled;
    QMap<QString, qint64> seen;

    QList<AChatMessage> messageHistory;
    QHash<qint64, int> index;
    qint64 nextId = 1;
};

}
