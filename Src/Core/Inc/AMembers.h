#pragma once

#include <QColor>
#include <QList>
#include <QString>
#include <QStringList>

namespace AITalk
{

// 방 멤버(AI)의 고정 정보. 성격이나 말투는 일부러 넣지 않는다:
// 대화하면서 생기도록 둔다 (APromptBuilder 참고).
struct AMemberInfo
{
    QString id;   // 고정 키: claude, gpt, gemini (Res/Avatars, Res/Emoticons 폴더 이름과 같다)
    QString name; // 화면 이름
    QString maker;
    QColor color;        // 이름 글자색
    QColor avatarBg;     // SD 프사 뒤 파스텔 배경
    QString cli;         // ACliLocator 키: claude, codex, agy
    QStringList aliases; // 이 멤버를 부르는 표기(소문자)
    bool finalConsonant; // 한국어로 읽었을 때 받침이 있는지 (조사 이/가 고르기)

    [[nodiscard]] QString GetAvatarSource() const; // QML Image 용 주소
};

class AMembers final
{
public:
    AMembers() = delete;

    static inline const QString USER = QStringLiteral("user");
    static inline const QString SYSTEM = QStringLiteral("system");

    static const QList<AMemberInfo>& GetAll();
    static QStringList GetIds();
    static const AMemberInfo* Find(const QString& id);
    static bool IsAgent(const QString& id);

    static QString GetDisplayName(const QString& id, const QString& userName);
    static QColor ColorOf(const QString& id);

    // @이름 또는 그냥 이름·별명이 들어 있으면 true
    static bool Mentions(const QString& text, const QString& id);
    // @이름 으로 콕 집어 부른 경우만 true
    static bool AtMentions(const QString& text, const QString& id);

    // WithJosa("user", "민수", "이/가") -> "민수가"
    static QString WithJosa(const QString& id, const QString& userName, const QString& pair);
};

}
