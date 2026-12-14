#include <QDebug>
#include <QDirIterator>
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>

#include "AApplication.h"
#include "ADefine.h"

int main(int argc, char* argv[])
{
    QGuiApplication guiApp(argc, argv);
    QGuiApplication::setApplicationName(AITalk::APP_NAME);
    QGuiApplication::setApplicationVersion(AITalk::APP_VERSION);
    QGuiApplication::setWindowIcon(QIcon(AITalk::APP_ICON));
    QGuiApplication::setQuitOnLastWindowClosed(false);

    QDirIterator fonts(AITalk::APP_FONT_DIR, { QStringLiteral("*.otf"), QStringLiteral("*.ttf") }, QDir::Files);
    while(fonts.hasNext())
    {
        const QString path = fonts.next();
        if(QFontDatabase::addApplicationFont(path) < 0)
        {
            qWarning().noquote() << "[main] font load failed:" << path;
        }
    }
    QFont font = QGuiApplication::font();
    font.setFamily(AITalk::APP_FONT);
    QGuiApplication::setFont(font);

    AITalk::AApplication app;
    if(!app.Initialize())
    {
        return EXIT_FAILURE;
    }

    // engine 이 app 보다 먼저 사라져야 화면이 죽은 객체를 보지 않는다.
    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &guiApp, []()
        {
            QCoreApplication::exit(EXIT_FAILURE);
        },
        Qt::QueuedConnection);
    engine.setInitialProperties({ { QStringLiteral("app"), QVariant::fromValue(&app) } });
    engine.loadFromModule("AITalk", "Main");

    return QGuiApplication::exec();
}
