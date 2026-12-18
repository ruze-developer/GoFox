#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>
#include <QDir>
#include <QtWebEngineQuick/QtWebEngineQuick>
#include "BrowserController.h"

int main(int argc, char *argv[]) {
    QtWebEngineQuick::initialize();
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName("GoFox");
    QGuiApplication::setOrganizationName("GoGram");
    QGuiApplication::setApplicationVersion("0.1.0");
    const auto dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    BrowserController browser(dir);
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("browser", &browser);
    engine.loadFromModule("GoFox", "Main");
    if (engine.rootObjects().isEmpty()) return -1;
    return app.exec();
}
