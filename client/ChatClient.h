#pragma once

#include <QObject>
#include <QWebSocket>

#include "MessageModel.h"
#include "UserModel.h"

class ChatClient : public QObject
{
    Q_OBJECT

    Q_PROPERTY(MessageModel* messages READ messages CONSTANT)
    Q_PROPERTY(UserModel* users READ users CONSTANT)
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString username READ username WRITE setUsername NOTIFY usernameChanged)

public:
    explicit ChatClient(QObject *parent = nullptr);

    Q_INVOKABLE void connectToServer(QString host, int port);
    Q_INVOKABLE void join();
    Q_INVOKABLE void sendMessage(QString text);

    MessageModel* messages();
    UserModel* users();

    bool connected() const;

    QString username() const;
    void setUsername(const QString &username);

signals:
    void connectedChanged();
    void usernameChanged();

private slots:
    void onConnected();
    void onMessageReceived(QString message);

private:
    QWebSocket m_socket;
    MessageModel *m_messages = nullptr;
    UserModel *m_users = nullptr;
    QString m_username;
};