#include "AAppPaths.h"
#include "ADefine.h"

#include <QDir>
#include <QStandardPaths>

namespace AITalk
{

namespace
{
QString Ensure(const QString& path)
{
    QDir().mkpath(path);
    return path;
}
}

QString AAppPaths::GetDataRoot()
{
    static const QString root = []
    {
        const QString env = qEnvironmentVariable(ENV_AITALK_HOME);
        if(!env.isEmpty())
        {
            return Ensure(QDir::cleanPath(env));
        }
        return Ensure(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    }();
    return root;
}

QString AAppPaths::GetConfigFile()
{
    return QDir(GetDataRoot()).filePath(QStringLiteral("config.json"));
}
QString AAppPaths::GetUiSettingsFile()
{
    return QDir(GetDataRoot()).filePath(QStringLiteral("ui.ini"));
}
QString AAppPaths::GetSessionsDir()
{
    return Ensure(QDir(GetDataRoot()).filePath(QStringLiteral("sessions")));
}
QString AAppPaths::GetTrashDir()
{
    return Ensure(QDir(GetDataRoot()).filePath(QStringLiteral("trash")));
}
QString AAppPaths::GetWorkDir(const QString& memberId)
{
    return Ensure(QDir(GetDataRoot()).filePath(QStringLiteral("cwd/") + memberId));
}
QString AAppPaths::GetTempDir(const QString& name)
{
    return Ensure(QDir(GetDataRoot()).filePath(QStringLiteral("tmp/") + name));
}

}
