#pragma once

#include <QMap>
#include <QObject>
#include <map>
#include <memory>

namespace AITalk
{

class AAgentBackend;
class AAgentCall;
struct AAppConfig;

// 멤버 id(claude, gpt, gemini) -> CLI 백엔드 연결, CLI 경로 탐지, 호출 시작.
class AAgentHub final : public QObject
{
    Q_OBJECT
public:
    explicit AAgentHub(QObject* parent = nullptr);
    ~AAgentHub() override;

    void SetConfig(const AAppConfig* config); // CLI 경로를 다시 찾는다
    void RefreshBins();

    [[nodiscard]] QString BinOf(const QString& memberId) const;
    [[nodiscard]] bool IsAvailable(const QString& memberId) const;
    [[nodiscard]] int GetMaxPromptChars(const QString& memberId) const;

    // 한 턴 호출. 반환된 호출 객체의 finished 를 받으면 된다.
    AAgentCall* Chat(const QString& memberId, const QString& brief, const QString& turn, bool boost, QObject* parent);

signals:
    void binsChanged();

private:
    [[nodiscard]] AAgentBackend* GetBackend(const QString& memberId) const;

    const AAppConfig* config = nullptr;
    std::map<QString, std::unique_ptr<AAgentBackend>> backends;
    QMap<QString, QString> bins; // CLI 키 -> 경로 (없으면 빈 문자열)
};

}
