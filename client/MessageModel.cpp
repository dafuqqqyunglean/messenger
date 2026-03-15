#include "MessageModel.h"

MessageModel::MessageModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int MessageModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return m_messages.size();
}

QVariant MessageModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return {};

    const Message &msg = m_messages[index.row()];

    switch (role) {
    case UserRole:
        return msg.user;
    case TextRole:
        return msg.text;
    }

    return {};
}

QHash<int, QByteArray> MessageModel::roleNames() const
{
    return {
        {UserRole, "user"},
        {TextRole, "text"}
    };
}

void MessageModel::addMessage(const QString &user, const QString &text)
{
    beginInsertRows(QModelIndex(), m_messages.size(), m_messages.size());

    m_messages.append({user, text});

    endInsertRows();
}