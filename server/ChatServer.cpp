#include "ChatServer.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QHostAddress>

ChatServer::ChatServer(QObject *parent)
    : QObject(parent),
    m_server("ChatServer", QWebSocketServer::NonSecureMode)
{
}

void ChatServer::start(quint16 port)
{
    if (m_server.listen(QHostAddress::Any, port)) {
        connect(&m_server, &QWebSocketServer::newConnection,
                this, &ChatServer::onNewConnection);
    }
}

void ChatServer::onNewConnection()
{
    QWebSocket *socket = m_server.nextPendingConnection();

    connect(socket, &QWebSocket::textMessageReceived,
            this, &ChatServer::onMessageReceived);

    connect(socket, &QWebSocket::disconnected,
            this, &ChatServer::onDisconnected);

    m_clients.append(socket);
}

void ChatServer::onMessageReceived(QString message)
{
    QWebSocket *client = qobject_cast<QWebSocket*>(sender());
    if (!client)
        return;

    auto doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isObject())
        return;

    QJsonObject obj = doc.object();
    QString type = obj["type"].toString();

    if (type == "join") {
        QString requestedName = obj["user"].toString().trimmed();

        if (requestedName.isEmpty())
            return;

        QString finalName = requestedName;
        int suffix = 1;

        while (m_userNames.values().contains(finalName)) {
            finalName = requestedName + QString::number(suffix);
            suffix++;
        }

        m_userNames[client] = finalName;
        updateUserList();
        return;
    }

    if (type == "message") {
        if (!m_userNames.contains(client))
            return;

        obj["user"] = m_userNames.value(client);

        QString normalized = QJsonDocument(obj).toJson(QJsonDocument::Compact);
        broadcast(normalized);
    }
}

void ChatServer::broadcast(const QString &message)
{
    for (QWebSocket *client : m_clients)
        client->sendTextMessage(message);
}

void ChatServer::onDisconnected()
{
    QWebSocket *client = qobject_cast<QWebSocket*>(sender());
    if (!client)
        return;

    m_clients.removeAll(client);
    m_userNames.remove(client);
    client->deleteLater();

    updateUserList();
}

void ChatServer::updateUserList()
{
    QJsonArray users;

    for (QWebSocket *client : m_clients) {
        if (m_userNames.contains(client))
            users.append(m_userNames.value(client));
    }

    QJsonObject obj;
    obj["type"] = "user_list";
    obj["users"] = users;

    QString message = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    broadcast(message);
}