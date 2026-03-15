#pragma once

#include <QAbstractListModel>
#include <QString>

struct Message
{
    QString user;
    QString text;
};

class MessageModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        UserRole = Qt::UserRole + 1,
        TextRole
    };

    explicit MessageModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addMessage(const QString &user, const QString &text);

private:
    QList<Message> m_messages;
};