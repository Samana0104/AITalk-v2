#pragma once

#include <QHash>
#include <QObject>
#include <QSet>
#include <QStringList>
#include <mutex>
#include <shared_mutex>

#include "ASingleton.h"

namespace AITalk
{

// 앱 전역 데이터 창구 (싱글턴). 지금은 다국어 문자열 표를 맡는다.
//
// 문자열 표: Res/Locale/<언어-지역>.csv (key,value). 파일 이름이 언어 코드다.
// 폴더의 모든 CSV를 검증한 뒤 한 번에 교체한다.
//
// 표는 읽기/쓰기 잠금으로 보호하므로 다른 스레드에서 불러와도 된다.
class ADataManager final : public QObject, public ASingleton<ADataManager>
{
    Q_OBJECT
    friend class ASingleton<ADataManager>;

public:
    bool LoadLocales(const QString& directory, QString* error = nullptr);
    QString ResolveLanguage(const QString& code) const;

    QStringList GetLanguages() const;                   // 파일 이름 순서의 언어 코드
    QString GetLanguageName(const QString& code) const; // "lang.name" 키 값 (한국어, English …)
    QString GetLanguage() const;
    // "auto"(또는 빈 값)면 OS 언어. 미지원 언어면 en-us, 없으면 대체 언어.
    void SetLanguage(const QString& code);
    QString GetFallbackLanguage() const;
    void SetFallbackLanguage(const QString& code);

    // 현재 언어 → 대체 언어 → 키 그대로 (빠진 키는 한 번만 경고)
    QString GetText(const QString& key) const;
    bool Contains(const QString& key) const;

signals:
    void languageChanged(const QString& code);

private:
    ADataManager() = default;

    QString ResolveLanguageLocked(const QString& code) const;

    mutable std::shared_mutex stringsMutex;
    QStringList availableLanguages;
    QHash<QString, QHash<QString, QString>> strings; // key -> (언어 -> 문자열)
    QString currentLanguage = QStringLiteral("ko-kr");
    QString fallback = QStringLiteral("ko-kr");

    mutable std::mutex missingMutex;
    mutable QSet<QString> missing;
};

// 언리얼 LOCTEXT 처럼 키로 현재 언어의 문자열을 가져온다.
//   Text("session.new")                 -> "새 채팅" / "New chat"
//   Text("toast.exported", path)        -> 값의 %1, %2 … 에 인자를 차례로 넣는다
inline QString Text(const QString& key)
{
    return ADataManager::GetInstance().GetText(key);
}

inline QString Text(const char* key)
{
    return ADataManager::GetInstance().GetText(QString::fromLatin1(key));
}

template <typename... Args>
QString Text(const char* key, const Args&... args)
{
    QString s = Text(key);
    ((s = s.arg(args)), ...);
    return s;
}

}
