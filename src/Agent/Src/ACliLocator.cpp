#include "ACliLocator.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

namespace AITalk
{

namespace
{

#ifdef Q_OS_WIN
constexpr bool IS_WINDOWS = true;
#else
constexpr bool isWindows = false;
#endif

QString Exe(const QString& name)
{
    return IS_WINDOWS ? name + QStringLiteral(".exe") : name;
}

bool IsFile(const QString& path)
{
    if(path.isEmpty())
    {
        return false;
    }
    const QFileInfo fi(path);
    return fi.exists() && fi.isFile();
}

QString FirstExisting(const QStringList& candidates)
{
    for(const QString& c : candidates)
    {
        if(IsFile(c))
        {
            return QDir::cleanPath(c);
        }
    }
    return {};
}

QString OnPath(const QString& name)
{
    return QStandardPaths::findExecutable(name);
}

// <root>/<버전 폴더>/<rest>: 가장 최근에 바뀐 것
QString NewestUnder(const QString& root, const QString& rest)
{
    const QDir d(root);
    if(root.isEmpty() || !d.exists())
    {
        return {};
    }
    QString best;
    QDateTime bestTime;
    for(const QString& sub : d.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
    {
        const QFileInfo fi(d.filePath(sub + QLatin1Char('/') + rest));
        if(fi.isFile() && (best.isEmpty() || fi.lastModified() > bestTime))
        {
            best = fi.filePath();
            bestTime = fi.lastModified();
        }
    }
    return best;
}

QString Home()
{
    return QDir::homePath();
}
QString AppData()
{
    return qEnvironmentVariable("APPDATA", Home() + QStringLiteral("/AppData/Roaming"));
}
QString LocalAppData()
{
    return qEnvironmentVariable("LOCALAPPDATA", Home() + QStringLiteral("/AppData/Local"));
}
QString NpmRoot()
{
    return IS_WINDOWS ? AppData() + QStringLiteral("/npm/node_modules") : QString();
}

}

QStringList ACliLocator::GetKeys()
{
    return { QStringLiteral("claude"), QStringLiteral("codex"), QStringLiteral("agy") };
}

QString ACliLocator::Resolve(const QString& key, const QMap<QString, QString>& overrides)
{
    const QString manual = overrides.value(key).trimmed();
    if(!manual.isEmpty())
    {
        return IsFile(manual) ? manual : QString();
    }

    if(key == QLatin1String("claude"))
    {
        return FirstExisting({
            OnPath(Exe(QStringLiteral("claude"))),
            Home() + QStringLiteral("/.local/bin/") + Exe(QStringLiteral("claude")),
            IS_WINDOWS ? NpmRoot() + QStringLiteral("/@anthropic-ai/claude-code/bin/claude.exe") : QString(),
        });
    }
    if(key == QLatin1String("codex"))
    {
        return FirstExisting({
            OnPath(Exe(QStringLiteral("codex"))),
            IS_WINDOWS ? LocalAppData() + QStringLiteral("/Programs/OpenAI/Codex/bin/codex.exe")
                       : Home() + QStringLiteral("/.local/bin/codex"),
            IS_WINDOWS ? NewestUnder(LocalAppData() + QStringLiteral("/OpenAI/Codex/bin"), QStringLiteral("codex.exe")) : QString(),
            IS_WINDOWS ? NewestUnder(NpmRoot() + QStringLiteral("/@openai/codex/vendor"), QStringLiteral("codex/codex.exe")) : QString(),
        });
    }
    if(key == QLatin1String("agy"))
    {
        return FirstExisting({
            OnPath(Exe(QStringLiteral("agy"))),
            IS_WINDOWS ? LocalAppData() + QStringLiteral("/agy/bin/agy.exe") : Home() + QStringLiteral("/.local/bin/agy"),
        });
    }
    return {};
}

QMap<QString, QString> ACliLocator::ResolveAll(const QMap<QString, QString>& overrides)
{
    QMap<QString, QString> out;
    for(const QString& k : GetKeys())
    {
        out.insert(k, Resolve(k, overrides));
    }
    return out;
}

QString ACliLocator::GetInstallHint(const QString& key)
{
    if(IS_WINDOWS)
    {
        if(key == QLatin1String("claude"))
        {
            return QStringLiteral("irm https://claude.ai/install.ps1 | iex");
        }
        if(key == QLatin1String("codex"))
        {
            return QStringLiteral("irm https://chatgpt.com/codex/install.ps1 | iex");
        }
        if(key == QLatin1String("agy"))
        {
            return QStringLiteral("irm https://antigravity.google/cli/install.ps1 | iex");
        }
    }
    else
    {
        if(key == QLatin1String("claude"))
        {
            return QStringLiteral("curl -fsSL https://claude.ai/install.sh | bash");
        }
        if(key == QLatin1String("codex"))
        {
            return QStringLiteral("curl -fsSL https://chatgpt.com/codex/install.sh | sh");
        }
        if(key == QLatin1String("agy"))
        {
            return QStringLiteral("curl -fsSL https://antigravity.google/cli/install.sh | bash");
        }
    }
    return {};
}

}
