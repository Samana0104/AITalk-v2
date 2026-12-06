#pragma once

#include <QList>
#include <QObject>
#include <QPointer>

namespace AITalk
{

class AChatSession;
struct AAppConfig;

// 세션 목록 관리: 불러오기·만들기·이름 바꾸기·삭제(휴지통으로 이동)·검색, 현재 세션 선택.
class ASessionManager final : public QObject
{
    Q_OBJECT
public:
    ASessionManager(const QString& root, const AAppConfig* config, QObject* parent = nullptr);

    void Load();

    [[nodiscard]] QList<AChatSession*> GetSessions() const; // 최근 활동 순
    [[nodiscard]] AChatSession* GetCurrent() const
    {
        return this->currentSession;
    }
    [[nodiscard]] AChatSession* Find(const QString& id) const;

    AChatSession* CreateSession(const QString& title = {});
    void SetCurrent(AChatSession* session);
    void RenameSession(AChatSession* session, const QString& title);
    void RemoveSession(AChatSession* session);

    struct ASearchHit
    {
        AChatSession* session = nullptr;
        qint64 messageId = 0;
        QString excerpt;
    };
    [[nodiscard]] QList<ASearchHit> Search(const QString& query, int limit = 60) const;

signals:
    void sessionsChanged();
    void currentChanged(AChatSession* session);

private:
    void Adopt(AChatSession* session);

    QString root;
    const AAppConfig* config;
    QList<AChatSession*> loadedSessions;
    QPointer<AChatSession> currentSession;
};

}
