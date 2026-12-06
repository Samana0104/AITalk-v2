#pragma once

#include <QObject>
#include <QUrl>
#include <QVariant>
#include <QtQml/qqmlregistration.h>

#include "AAppConfig.h"
#include "ADoctorModel.h"
#include "AMemberModel.h"
#include "AMessageModel.h"
#include "ARoomController.h"
#include "ASessionModel.h"

namespace AITalk
{

class AAgentHub;
class AChatSession;
class ARoomEngine;
class ASessionManager;

// 앱 전체의 조립 지점. 설정과 서비스(AAgentHub, ASessionManager, ARoomEngine)를 만들고
// 화면이 쓸 모델을 QML 에 내준다. QML 은 이 객체를 통해서만 C++ 에 접근한다.
class AApplication final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("main.cpp 가 만들어 Main.qml 에 넘긴다")
    Q_PROPERTY(AITalk::ASessionModel* sessions READ GetSessions CONSTANT)
    Q_PROPERTY(AITalk::AMessageModel* messages READ GetMessageModel CONSTANT)
    Q_PROPERTY(AITalk::AMemberModel* members READ GetMembers CONSTANT)
    Q_PROPERTY(AITalk::ADoctorModel* doctor READ GetDoctor CONSTANT)
    Q_PROPERTY(AITalk::ARoomController* room READ GetRoom CONSTANT)
    Q_PROPERTY(QUrl uiSettingsUrl READ GetUiSettingsUrl CONSTANT)
    Q_PROPERTY(QVariantMap config READ GetConfig NOTIFY configChanged)

public:
    explicit AApplication(QObject* parent = nullptr);
    ~AApplication() override;

    [[nodiscard]] bool Initialize();

    [[nodiscard]] ASessionModel* GetSessions() const;
    [[nodiscard]] AMessageModel* GetMessageModel() const;
    [[nodiscard]] AMemberModel* GetMembers() const;
    [[nodiscard]] ADoctorModel* GetDoctor() const;
    [[nodiscard]] ARoomController* GetRoom() const;
    [[nodiscard]] QUrl GetUiSettingsUrl() const;

    // config.json 과 같은 모양의 맵
    [[nodiscard]] QVariantMap GetConfig() const;
    Q_INVOKABLE void SaveConfig(const QVariantMap& edited);

    Q_INVOKABLE QVariantList GetLanguageOptions() const; // [{ text, value }]
    Q_INVOKABLE QString GetSelectedLanguage() const;
    Q_INVOKABLE QVariantMap GetAgentSummary(const QString& memberId) const; // { name, cli, cliPath, model, boostModel, lastError }

    Q_INVOKABLE QString ToLocalPath(const QUrl& url) const; // 파일 대화상자의 file:/// 주소 → 경로
    Q_INVOKABLE void RescanCli();
    Q_INVOKABLE QUrl GetExportUrl(const QString& sessionId) const;
    Q_INVOKABLE void ExportSession(const QString& sessionId, const QUrl& file);

signals:
    void configChanged();
    void toastRequested(const QString& text);

private:
    void WriteConfigFile() const;
    void OnCurrentSessionChanged(AChatSession* session);

    AAppConfig appConfig;
    AAgentHub* agentHub = nullptr;
    ASessionManager* sessionManager = nullptr;
    ARoomEngine* roomEngine = nullptr;
    ASessionModel* sessionModel = nullptr;
    AMessageModel* messageModel = nullptr;
    AMemberModel* memberModel = nullptr;
    ADoctorModel* doctorModel = nullptr;
    ARoomController* roomController = nullptr;
};

}
