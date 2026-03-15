#include <iostream>

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>

#include "server/ChatServer.h"
#include "client/ChatClient.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QStringList args = app.arguments();

    if (args.contains("--server")) {
        ChatServer server;
        server.start(5555);
        return app.exec();
    }

    ChatClient client;
    client.connectToServer("127.0.0.1", 5555); // Выставлен localhost, в дальнейшем поменять, порт опционально

    QQmlApplicationEngine engine;

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() {
            std::cerr << "QML object creation failed" << std::endl;
            QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection
    );

    engine.rootContext()->setContextProperty("chatClient", &client);
    engine.load(QUrl(QStringLiteral("qrc:/ui/Main.qml")));

    if (engine.rootObjects().isEmpty()) {
        std::cerr << "Failed to load QML: qrc:/ui/Main.qml" << std::endl;
        return -1;
    }

    return app.exec();
}