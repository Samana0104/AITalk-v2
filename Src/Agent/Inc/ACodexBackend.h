#pragma once

#include "AAgentBackend.h"

namespace AITalk
{

// Codex CLI (ChatGPT): `codex exec` 를 읽기 전용 샌드박스·도구 끔으로 호출하고
// 마지막 답을 -o 파일로 받는다.
class ACodexBackend final : public AAgentBackend
{
public:
    [[nodiscard]] QString GetCliKey() const override
    {
        return QStringLiteral("codex");
    }
    AAgentCall* Start(const QString& bin, const AAgentRequest& req, QObject* parent) override;
};

}
