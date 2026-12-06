#include "AAgentHub.h"

#include "AAgyBackend.h"
#include "AAppConfig.h"
#include "AAppPaths.h"
#include "AClaudeBackend.h"
#include "ACliLocator.h"
#include "ACodexBackend.h"
#include "AMembers.h"

namespace AITalk
{

AAgentHub::AAgentHub(QObject* parent)
    : QObject(parent)
{
    this->backends.emplace(QStringLiteral("claude"), std::make_unique<AClaudeBackend>());
    this->backends.emplace(QStringLiteral("gpt"), std::make_unique<ACodexBackend>());
    this->backends.emplace(QStringLiteral("gemini"), std::make_unique<AAgyBackend>());
}

AAgentHub::~AAgentHub() = default;

void AAgentHub::SetConfig(const AAppConfig* config)
{
    this->config = config;
    if(auto* agy = dynamic_cast<AAgyBackend*>(GetBackend(QStringLiteral("gemini"))))
    {
        agy->SetRotate(this->config->agents.value(QStringLiteral("gemini")).rotate);
    }
    RefreshBins();
}

void AAgentHub::RefreshBins()
{
    this->bins = ACliLocator::ResolveAll(this->config ? this->config->bins : QMap<QString, QString>());
    emit binsChanged();
}

AAgentBackend* AAgentHub::GetBackend(const QString& memberId) const
{
    const auto it = this->backends.find(memberId);
    return it == this->backends.end() ? nullptr : it->second.get();
}

QString AAgentHub::BinOf(const QString& memberId) const
{
    const AMemberInfo* m = AMembers::Find(memberId);
    return m ? this->bins.value(m->cli) : QString();
}

bool AAgentHub::IsAvailable(const QString& memberId) const
{
    return GetBackend(memberId) && !BinOf(memberId).isEmpty();
}

int AAgentHub::GetMaxPromptChars(const QString& memberId) const
{
    const AAgentBackend* b = GetBackend(memberId);
    return b ? b->GetMaxPromptChars() : 120000;
}

AAgentCall* AAgentHub::Chat(const QString& memberId, const QString& brief, const QString& turn, bool boost, QObject* parent)
{
    AAgentBackend* b = GetBackend(memberId);
    if(!b || !this->config)
    {
        return nullptr;
    }
    const AAgentConfig a = this->config->agents.value(memberId);

    AAgentRequest req;
    req.memberId = memberId;
    req.brief = brief;
    req.turn = turn;
    req.boost = boost && a.HasBoost();
    req.model = a.GetEffectiveModel(req.boost);
    req.effort = a.GetEffectiveEffort(req.boost);
    req.timeoutMs = (req.boost ? this->config->boostTimeoutSec : this->config->turnTimeoutSec) * 1000;
    req.workDir = AAppPaths::GetWorkDir(memberId);
    return b->Start(BinOf(memberId), req, parent);
}

}
