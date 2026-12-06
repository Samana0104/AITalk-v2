#include "ASessionManager.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <algorithm>

#include "AAppConfig.h"
#include "AAppPaths.h"
#include "AChatSession.h"

namespace AITalk
{

ASessionManager::ASessionManager(const QString& root, const AAppConfig* config, QObject* parent)
    : QObject(parent)
    , root(root)
    , config(config)
{
}

void ASessionManager::Load()
{
    const QDir dir(this->root);
    for(const QString& name : dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
    {
        if(!QFileInfo::exists(dir.filePath(name + QStringLiteral("/session.json"))))
        {
            continue;
        }
        Adopt(new AChatSession(dir.filePath(name), this));
    }
    const QList<AChatSession*> list = GetSessions();
    SetCurrent(list.isEmpty() ? CreateSession() : list.first());
}

QList<AChatSession*> ASessionManager::GetSessions() const
{
    QList<AChatSession*> out = this->loadedSessions;
    std::sort(out.begin(), out.end(), [](AChatSession* a, AChatSession* b)
              {
                  return a->GetUpdatedAt() > b->GetUpdatedAt();
              });
    return out;
}

AChatSession* ASessionManager::Find(const QString& id) const
{
    for(AChatSession* s : this->loadedSessions)
    {
        if(s->GetId() == id)
        {
            return s;
        }
    }
    return nullptr;
}

AChatSession* ASessionManager::CreateSession(const QString& title)
{
    QString t = title.trimmed();
    if(t.isEmpty())
    {
        t = this->loadedSessions.isEmpty() ? this->config->defaultRoomName
                                           : QStringLiteral("%1 %2").arg(this->config->defaultRoomName).arg(this->loadedSessions.size() + 1);
    }
    AChatSession* s = AChatSession::Create(this->root, t, this->config->speed, this->config->boostMode, this);
    Adopt(s);
    emit sessionsChanged();
    return s;
}

void ASessionManager::Adopt(AChatSession* session)
{
    this->loadedSessions.append(session);
    connect(session, &AChatSession::messageAdded, this, &ASessionManager::sessionsChanged);
    connect(session, &AChatSession::metaChanged, this, &ASessionManager::sessionsChanged);
}

void ASessionManager::SetCurrent(AChatSession* session)
{
    if(!session || session == this->currentSession)
    {
        return;
    }
    this->currentSession = session;
    emit currentChanged(session);
}

void ASessionManager::RenameSession(AChatSession* session, const QString& title)
{
    if(session)
    {
        session->SetTitle(title);
    }
}

void ASessionManager::RemoveSession(AChatSession* session)
{
    if(!session || !this->loadedSessions.contains(session))
    {
        return;
    }
    // 지우기 전에 현재 세션을 다른 곳으로 옮겨서 엔진이 먼저 떨어지게 한다.
    if(session == this->currentSession)
    {
        AChatSession* next = nullptr;
        for(AChatSession* s : GetSessions())
        {
            if(s != session)
            {
                next = s;
                break;
            }
        }
        SetCurrent(next ? next : CreateSession());
    }
    this->loadedSessions.removeAll(session);
    const QString dir = session->GetDir();
    session->deleteLater();

    const QString target = QDir(AAppPaths::GetTrashDir())
                               .filePath(QStringLiteral("%1-%2").arg(QFileInfo(dir).fileName()).arg(QDateTime::currentMSecsSinceEpoch()));
    if(!QDir().rename(dir, target))
    {
        QDir(dir).removeRecursively();
    }
    emit sessionsChanged();
}

QList<ASessionManager::ASearchHit> ASessionManager::Search(const QString& query, int limit) const
{
    QList<ASearchHit> hits;
    const QString q = query.trimmed();
    if(q.isEmpty())
    {
        return hits;
    }
    for(AChatSession* s : GetSessions())
    {
        if(s->GetTitle().contains(q, Qt::CaseInsensitive))
        {
            hits.append({ s, 0, s->GetTitle() });
        }
        const QList<AChatMessage>& msgs = s->GetMessages();
        for(qsizetype i = msgs.size() - 1; i >= 0 && hits.size() < limit; --i)
        {
            const AChatMessage& m = msgs.at(i);
            if(m.IsSystem())
            {
                continue;
            }
            const qsizetype at = m.text.indexOf(q, 0, Qt::CaseInsensitive);
            if(at < 0)
            {
                continue;
            }
            const qsizetype from = qMax<qsizetype>(0, at - 20);
            QString excerpt = m.text.mid(from, 80).simplified();
            if(from > 0)
            {
                excerpt.prepend(QStringLiteral("…"));
            }
            hits.append({ s, m.id, excerpt });
        }
        if(hits.size() >= limit)
        {
            break;
        }
    }
    return hits;
}

}
