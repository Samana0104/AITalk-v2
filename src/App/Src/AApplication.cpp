#include "AApplication.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QStandardPaths>

#include "AAgentHub.h"
#include "AAppPaths.h"
#include "AChatExporter.h"
#include "AChatSession.h"
#include "ACsvTranslator.h"
#include "ADataManager.h"
#include "AMembers.h"
#include "ARoomEngine.h"
#include "ASessionManager.h"

namespace AITalk
{

AApplication::AApplication(QObject* parent)
    : QObject(parent)
{
}

AApplication::~AApplication()
{
    if(this->roomEngine)
    {
        this->roomEngine->Stop();
    }
}

bool AApplication::Initialize()
{
    const QString configFile = AAppPaths::GetConfigFile();
    this->appConfig = AAppConfig::Load(configFile);

    // 문자열 표는 화면보다 먼저 준비한다.
    ADataManager& data = ADataManager::GetInstance();
    QString error;
    if(!data.LoadLocales(QStringLiteral(":/qt/Res/Locale"), &error))
    {
        qCritical().noquote() << "string table:" << error;
        return false;
    }
    data.SetFallbackLanguage(QStringLiteral("ko-kr"));
    data.SetLanguage(this->appConfig.language);
    QCoreApplication::installTranslator(new ACsvTranslator(this));

    if(!QFile::exists(configFile))
    {
        // 처음 실행: 이름 기본값도 고른 언어로
        this->appConfig.userName = Text("config.defaultUserName");
        this->appConfig.defaultRoomName = Text("config.defaultRoomName");
        WriteConfigFile();
    }

    this->agentHub = new AAgentHub(this);
    this->agentHub->SetConfig(&this->appConfig);

    this->sessionManager = new ASessionManager(AAppPaths::GetSessionsDir(), &this->appConfig, this);
    this->sessionManager->Load();

    this->roomEngine = new ARoomEngine(this->agentHub, &this->appConfig, this);

    this->sessionModel = new ASessionModel(this->sessionManager, this);
    this->messageModel = new AMessageModel(this);
    this->messageModel->SetUserName(this->appConfig.userName);
    this->memberModel = new AMemberModel(this->roomEngine, this->agentHub, this);
    this->doctorModel = new ADoctorModel(this->agentHub, this);
    this->roomController = new ARoomController(this->roomEngine, this);

    connect(this->sessionManager, &ASessionManager::currentChanged, this, &AApplication::OnCurrentSessionChanged);
    connect(this->agentHub, &AAgentHub::binsChanged, this->memberModel, &AMemberModel::Refresh);
    connect(this->roomController, &ARoomController::roomChanged, this->memberModel, &AMemberModel::Refresh);
    OnCurrentSessionChanged(this->sessionManager->GetCurrent());
    return true;
}

ASessionModel* AApplication::GetSessions() const
{
    return this->sessionModel;
}

AMessageModel* AApplication::GetMessageModel() const
{
    return this->messageModel;
}

AMemberModel* AApplication::GetMembers() const
{
    return this->memberModel;
}

ADoctorModel* AApplication::GetDoctor() const
{
    return this->doctorModel;
}

ARoomController* AApplication::GetRoom() const
{
    return this->roomController;
}

QUrl AApplication::GetUiSettingsUrl() const
{
    return QUrl::fromLocalFile(AAppPaths::GetUiSettingsFile());
}

QVariantMap AApplication::GetConfig() const
{
    return this->appConfig.ToJson().toVariantMap();
}

void AApplication::SaveConfig(const QVariantMap& edited)
{
    const QString previousLanguage = this->appConfig.language;
    this->appConfig = AAppConfig::FromJson(QJsonObject::fromVariantMap(edited));
    if(this->appConfig.userName.isEmpty())
    {
        this->appConfig.userName = Text("config.defaultUserName");
    }
    if(this->appConfig.defaultRoomName.isEmpty())
    {
        this->appConfig.defaultRoomName = Text("config.defaultRoomName");
    }
    WriteConfigFile();

    this->agentHub->SetConfig(&this->appConfig); // CLI 경로 다시 탐지
    this->messageModel->SetUserName(this->appConfig.userName);
    emit configChanged();
    // 문자열은 화면을 만들 때 정해지므로 언어는 다시 시작해야 바뀐다.
    emit toastRequested(previousLanguage == this->appConfig.language ? Text("toast.settingsSaved") : Text("toast.restartForLanguage"));
}

QVariantList AApplication::GetLanguageOptions() const
{
    const auto makeOption = [](const QString& text, const QString& value)
    {
        return QVariantMap{ { QStringLiteral("text"), text }, { QStringLiteral("value"), value } };
    };
    const ADataManager& data = ADataManager::GetInstance();
    QVariantList options{ makeOption(Text("settings.languageAuto"), QStringLiteral("auto")) };
    for(const QString& code : data.GetLanguages())
    {
        options << makeOption(data.GetLanguageName(code), code);
    }
    return options;
}

QString AApplication::GetSelectedLanguage() const
{
    const QString configured = this->appConfig.language.trimmed();
    const bool isAuto = configured.isEmpty() || configured.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0;
    return isAuto ? QStringLiteral("auto") : ADataManager::GetInstance().ResolveLanguage(configured);
}

QVariantMap AApplication::GetAgentSummary(const QString& memberId) const
{
    const AMemberInfo* member = AMembers::Find(memberId);
    if(!member)
    {
        return {};
    }
    const AAgentConfig agent = this->appConfig.agents.value(memberId);
    return {
        { QStringLiteral("name"), member->name },
        { QStringLiteral("cli"), member->cli },
        { QStringLiteral("cliPath"), this->agentHub->BinOf(memberId) },
        { QStringLiteral("model"), agent.GetLabel(false) },
        { QStringLiteral("boostModel"), agent.HasBoost() ? agent.GetLabel(true) : QString() },
        { QStringLiteral("lastError"), this->roomEngine->GetRuntime(memberId).lastError },
    };
}

QString AApplication::ToLocalPath(const QUrl& url) const
{
    return QDir::toNativeSeparators(url.toLocalFile());
}

void AApplication::RescanCli()
{
    this->agentHub->RefreshBins();
    emit toastRequested(Text("toast.cliRescanned"));
}

QUrl AApplication::GetExportUrl(const QString& sessionId) const
{
    const AChatSession* session = this->sessionManager->Find(sessionId);
    if(!session)
    {
        return {};
    }
    const QDir documents(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
    return QUrl::fromLocalFile(documents.filePath(AChatExporter::GetSuggestedFileName(*session)));
}

void AApplication::ExportSession(const QString& sessionId, const QUrl& file)
{
    const AChatSession* session = this->sessionManager->Find(sessionId);
    if(!session)
    {
        return;
    }
    const QString path = file.toLocalFile();
    QString error;
    if(AChatExporter::ExportMarkdown(*session, this->appConfig.userName, path, &error))
    {
        emit toastRequested(Text("toast.exported", QDir::toNativeSeparators(path)));
    }
    else
    {
        emit toastRequested(Text("toast.exportFailed", error));
    }
}

void AApplication::WriteConfigFile() const
{
    if(!this->appConfig.Save(AAppPaths::GetConfigFile()))
    {
        qWarning().noquote() << "cannot save" << AAppPaths::GetConfigFile();
    }
}

void AApplication::OnCurrentSessionChanged(AChatSession* session)
{
    this->roomEngine->Attach(session);
    this->messageModel->SetSession(session);
    this->roomController->SetSession(session);
}

}
