#include "ARoomController.h"

#include "AChatSession.h"
#include "ARoomEngine.h"

namespace AITalk
{

ARoomController::ARoomController(ARoomEngine* engine, QObject* parent)
    : QObject(parent)
    , engine(engine)
{
    connect(engine, &ARoomEngine::stateChanged, this, &ARoomController::stateChanged);
}

void ARoomController::SetSession(AChatSession* newSession)
{
    if(this->session)
    {
        this->session->disconnect(this);
    }
    this->session = newSession;
    if(newSession)
    {
        connect(newSession, &AChatSession::metaChanged, this, &ARoomController::roomChanged);
        connect(newSession, &AChatSession::noteChanged, this, &ARoomController::noteChanged);
    }
    emit sessionChanged();
    emit roomChanged();
}

QString ARoomController::GetSessionId() const
{
    return this->session ? this->session->GetId() : QString();
}

QString ARoomController::GetTitle() const
{
    return this->session ? this->session->GetTitle() : QString();
}

void ARoomController::SetTitle(const QString& title)
{
    if(this->session)
    {
        this->session->SetTitle(title);
    }
}

QString ARoomController::GetSpeed() const
{
    return this->session ? this->session->GetSpeed() : QString();
}

void ARoomController::SetSpeed(const QString& speed)
{
    if(this->session)
    {
        this->session->SetSpeed(speed);
    }
}

QString ARoomController::GetBoostMode() const
{
    return this->session ? this->session->GetBoostMode() : QString();
}

void ARoomController::SetBoostMode(const QString& mode)
{
    if(this->session)
    {
        this->session->SetBoostMode(mode);
    }
}

bool ARoomController::IsRunning() const
{
    return this->engine->IsRunning();
}

void ARoomController::SetRunning(bool isOn)
{
    if(isOn)
    {
        this->engine->Start();
    }
    else
    {
        this->engine->Stop();
    }
}

bool ARoomController::IsSleeping() const
{
    return this->engine->IsSleeping();
}

void ARoomController::SendText(const QString& text, qint64 replyTo)
{
    this->engine->SendUserMessage(text, replyTo);
}

void ARoomController::React(qint64 messageId, const QString& emoji)
{
    this->engine->ReactAsUser(messageId, emoji);
}

bool ARoomController::IsMemberEnabled(const QString& memberId) const
{
    return this->session && this->session->IsMemberEnabled(memberId);
}

void ARoomController::SetMemberEnabled(const QString& memberId, bool isEnabled)
{
    if(this->session)
    {
        this->session->SetMemberEnabled(memberId, isEnabled);
    }
}

QString ARoomController::ReadNote(const QString& memberId) const
{
    return this->session ? this->session->ReadNote(memberId) : QString();
}

void ARoomController::WriteNote(const QString& memberId, const QString& text)
{
    if(this->session)
    {
        this->session->WriteNote(memberId, text);
    }
}

}
