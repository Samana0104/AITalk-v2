#pragma once

#include "AAgentBackend.h"

namespace AITalk
{

// Claude Code: `claude -p` 를 도구 전부 끈 채로 호출. 시스템 프롬프트는 파일로, 턴은 stdin 으로.
class AClaudeBackend final : public AAgentBackend
{
public:
    [[nodiscard]] QString GetCliKey() const override
    {
        return QStringLiteral("claude");
    }
    AAgentCall* Start(const QString& bin, const AAgentRequest& req, QObject* parent) override;
};

}
