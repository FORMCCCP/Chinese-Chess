#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "appcontroller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;
    AppController controller;
    engine.rootContext()->setContextProperty("appController", &controller);
    engine.rootContext()->setContextProperty("game", controller.game());
    controller.game()->startAiGame();

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("Chinese_Chess", "Main");


    return QGuiApplication::exec();
}
