#include <QDirIterator>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <cstdlib>

#include "AApplication.h"

int main(int argc, char* argv[])
{
    QGuiApplication guiApp(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("AITalk"));
    QGuiApplication::setApplicationVersion(QStringLiteral(AITALK_VERSION));
    QGuiApplication::setWindowIcon(QIcon(QStringLiteral(":/qt/Res/Icons/app.svg")));
    // 창을 닫아도 트레이에 남을 수 있으니 종료는 Main.qml 이 직접 정한다.
    QGuiApplication::setQuitOnLastWindowClosed(false);

    QFont font = QGuiApplication::font();
    font.setFamilies({ QStringLiteral("Segoe UI Variable Text"), QStringLiteral("Segoe UI"),
                       QStringLiteral("Malgun Gothic"), QStringLiteral("Apple SD Gothic Neo"), QStringLiteral("Noto Sans KR") });
    QGuiApplication::setFont(font);

    // Design/AITalk_v2Content/fonts 에 넣은 글꼴
    QDirIterator fonts(QStringLiteral(":/qt/qml/AITalk_v2Content/fonts"), { QStringLiteral("*.ttf"), QStringLiteral("*.otf") }, QDir::Files);
    while(fonts.hasNext())
    {
        QFontDatabase::addApplicationFont(fonts.next());
    }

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
