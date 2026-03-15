#include "ChatClient.h"
#include "MessageModel.h"
#include "UserModel.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

ChatClient::ChatClient(QObject *parent)
    : QObject(parent)
{
    m_messages = new MessageModel(this);
    m_users = new UserModel(this);

    connect(&m_socket, &QWebSocket::connected,
            this, &ChatClient::onConnected);

    connect(&m_socket, &QWebSocket::textMessageReceived,
            this, &ChatClient::onMessageReceived);
}

void ChatClient::connectToServer(QString host, int port)
{
    QString url = QString("ws://%1:%2").arg(host).arg(port);
    m_socket.open(QUrl(url));
}

void ChatClient::join()
{
    if (m_socket.state() != QAbstractSocket::ConnectedState)
        return;

    if (m_username.trimmed().isEmpty())
        return;

    QJsonObject obj;
    obj["type"] = "join";
    obj["user"] = m_username;

    QString msg = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    m_socket.sendTextMessage(msg);
}

void ChatClient::sendMessage(QString text)
{
    if (text.trimmed().isEmpty())
        return;

    if (m_socket.state() != QAbstractSocket::ConnectedState)
        return;

    if (m_username.trimmed().isEmpty())
        return;

    QJsonObject obj;
    obj["type"] = "message";
    obj["user"] = m_username;
    obj["text"] = text;

    QString msg = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    m_socket.sendTextMessage(msg);
}

void ChatClient::onMessageReceived(QString message)
{
    auto doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isObject())
        return;

    auto obj = doc.object();
    QString type = obj["type"].toString();

    if (type == "message") {
        m_messages->addMessage(
            obj["user"].toString(),
            obj["text"].toString()
            );
    }

    if (type == "user_list") {
        QStringList users;

        for (auto u : obj["users"].toArray())
            users.append(u.toString());

        m_users->setUsers(users);
    }
}

MessageModel* ChatClient::messages()
{
    return m_messages;
}

UserModel* ChatClient::users()
{
    return m_users;
}

bool ChatClient::connected() const
{
    return m_socket.state() == QAbstractSocket::ConnectedState;
}

QString ChatClient::username() const
{
    return m_username;
}

void ChatClient::setUsername(const QString &username)
{
    if (m_username == username)
        return;

    m_username = username;
    emit usernameChanged();
}

void ChatClient::onConnected()
{
    emit connectedChanged();
}