#include <QDirIterator>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <cstdlib>

int main(int argc, char* argv[])
{
    const QGuiApplication app(argc, argv);

    // Fonts placed in design/AITalk_v2Content/fonts
    QDirIterator fonts(":/qt/qml/AITalk_v2Content/fonts", {"*.ttf", "*.otf"}, QDir::Files);
    while (fonts.hasNext())
    {
        QFontDatabase::addApplicationFont(fonts.next());
    }

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(EXIT_FAILURE); },
        Qt::QueuedConnection);
    engine.loadFromModule("AITalk", "Main");

    return QGuiApplication::exec();
}
