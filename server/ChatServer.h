#pragma once

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QList>
#include <QHash>

class ChatServer : public QObject
{
    Q_OBJECT

public:
    explicit ChatServer(QObject *parent = nullptr);
    void start(quint16 port);

private slots:
    void onNewConnection();
    void onMessageReceived(QString message);
    void onDisconnected();

private:
    void broadcast(const QString &message);
    void updateUserList();

    QWebSocketServer m_server;
    QList<QWebSocket*> m_clients;
    QHash<QWebSocket*, QString> m_userNames;
};