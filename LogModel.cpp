#include "LogModel.h"

LogModel::LogModel(QObject* parent)
    : QAbstractListModel(parent)
{}

int LogModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid())
        return 0;
    return m_entries.size();
}

QVariant LogModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_entries.size())
        return {};

    const Entry& e = m_entries.at(index.row());
    switch (role) {
    case FormattedRole:  return e.formatted;
    case SourceRole:     return e.source;
    case SeverityRole:   return e.severity;
    case TimestampRole:  return e.timestamp;
    case MessageRole:    return e.message;
    }
    return {};
}

QHash<int, QByteArray> LogModel::roleNames() const
{
    return {
        { FormattedRole, "formatted" },
        { SourceRole,    "source" },
        { SeverityRole,  "severity" },
        { TimestampRole, "timestamp" },
        { MessageRole,   "message" }
    };
}

void LogModel::addEntry(const QString& formatted,
                         const QString& source,
                         const QString& severity,
                         const QString& timestamp,
                         const QString& message)
{
    // Remove oldest entries if we've hit the cap
    if (m_entries.size() >= MaxEntries) {
        int toRemove = m_entries.size() - MaxEntries + 1;
        beginRemoveRows(QModelIndex(), 0, toRemove - 1);
        m_entries.erase(m_entries.begin(), m_entries.begin() + toRemove);
        endRemoveRows();
    }

    beginInsertRows(QModelIndex(), m_entries.size(), m_entries.size());
    m_entries.append({ formatted, source, severity, timestamp, message });
    endInsertRows();

    emit countChanged();
}

void LogModel::clear()
{
    beginResetModel();
    m_entries.clear();
    endResetModel();
    emit countChanged();
}
