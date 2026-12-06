#include "AMembers.h"

#include <QRegularExpression>

#include "ADataManager.h"

namespace AITalk
{

namespace
{

const QList<AMemberInfo>& Registry()
{
    static const QList<AMemberInfo> list = {
        { "claude", "Claude", "Anthropic", QColor::fromRgb(0xd97a3a), QColor::fromRgb(0xf7d9c8), "claude", { "claude", "클로드" }, false },
        { "gpt", "ChatGPT", "OpenAI", QColor::fromRgb(0x2f7cf6), QColor::fromRgb(0xd8f3ea), "codex", { "chatgpt", "gpt", "지피티", "챗지피티" }, false },
        { "gemini", "Gemini", "Google", QColor::fromRgb(0x5b6cf0), QColor::fromRgb(0xdceaff), "agy", { "gemini", "제미나이", "제미니" }, false },
    };
    return list;
}

// 라틴 별명은 단어로 떨어져 있어야 한다 ("gpt" 는 "gpts" 가 아니다).
// 한국어는 조사가 붙으니 아무 데나 들어 있으면 된다.
bool HasAlias(const QString& lowerText, const QString& alias)
{
    static const QRegularExpression latin(QStringLiteral("^[a-z0-9 ]+$"));
    if(!latin.match(alias).hasMatch())
    {
        return lowerText.contains(alias);
    }
    const QRegularExpression re(QStringLiteral("(^|[^a-z0-9])%1($|[^a-z0-9])").arg(QRegularExpression::escape(alias)));
    return re.match(lowerText).hasMatch();
}

bool EndsWithBatchim(const QString& word)
{
    if(word.isEmpty())
    {
        return false;
    }
    const char16_t c = word.back().unicode();
    return c >= 0xAC00 && c <= 0xD7A3 && (c - 0xAC00) % 28 != 0;
}

}

QString AMemberInfo::GetAvatarSource() const
{
    return QStringLiteral("qrc:/qt/Res/Avatars/%1.png").arg(this->id);
}

const QList<AMemberInfo>& AMembers::GetAll()
{
    return Registry();
}

QStringList AMembers::GetIds()
{
    QStringList out;
    for(const AMemberInfo& m : Registry())
    {
        out << m.id;
    }
    return out;
}

const AMemberInfo* AMembers::Find(const QString& id)
{
    for(const AMemberInfo& m : Registry())
    {
        if(m.id == id)
        {
            return &m;
        }
    }
    return nullptr;
}

bool AMembers::IsAgent(const QString& id)
{
    return Find(id) != nullptr;
}

QString AMembers::GetDisplayName(const QString& id, const QString& userName)
{
    if(id == USER)
    {
        return userName.isEmpty() ? Text("config.defaultUserName") : userName;
    }
    if(id == SYSTEM)
    {
        return Text("member.system");
    }
    if(const AMemberInfo* m = Find(id))
    {
        return m->name;
    }
    return id;
}

QColor AMembers::ColorOf(const QString& id)
{
    if(const AMemberInfo* m = Find(id))
    {
        return m->color;
    }
    if(id == USER)
    {
        return QColor::fromRgb(0x0f172a);
    }
    return QColor::fromRgb(0x71717a);
}

bool AMembers::Mentions(const QString& text, const QString& id)
{
    const AMemberInfo* m = Find(id);
    if(!m)
    {
        return false;
    }
    const QString t = text.toLower();
    for(const QString& a : m->aliases)
    {
        if(t.contains(QLatin1Char('@') + a) || HasAlias(t, a))
        {
            return true;
        }
    }
    return false;
}

bool AMembers::AtMentions(const QString& text, const QString& id)
{
    const AMemberInfo* m = Find(id);
    if(!m)
    {
        return false;
    }
    const QString t = text.toLower();
    for(const QString& a : m->aliases)
    {
        if(t.contains(QLatin1Char('@') + a))
        {
            return true;
        }
    }
    return false;
}

QString AMembers::WithJosa(const QString& id, const QString& userName, const QString& pair)
{
    const QStringList p = pair.split(QLatin1Char('/'));
    const QString word = GetDisplayName(id, userName);
    const AMemberInfo* m = Find(id);
    const bool fin = m ? m->finalConsonant : EndsWithBatchim(word);
    return word + (fin ? p.value(0) : p.value(1));
}

}
