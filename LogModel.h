#ifndef LOGMODEL_H
#define LOGMODEL_H

#include <QAbstractListModel>
#include <QList>

/*
 * LogModel — a QAbstractListModel that feeds formatted log entries to QML.
 *
 * The consumer thread emits logReady(); this model's addEntry() slot
 * appends the entry and notifies QML's ListView to update.
 *
 * Roles exposed to QML:
 *   formattedRole  — full formatted line "[HH:mm:ss.zzz] [SEV] [Src] msg"
 *   sourceRole     — "Sensor", "Network", or "System"
 *   severityRole   — "DEBUG", "INFO", "WARNING", "ERROR"
 *   timestampRole  — "HH:mm:ss.zzz"
 *   messageRole    — raw message text
 */
class LogModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        FormattedRole = Qt::UserRole + 1,
        SourceRole,
        SeverityRole,
        TimestampRole,
        MessageRole
    };

    explicit LogModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

public slots:
    void addEntry(const QString& formatted,
                  const QString& source,
                  const QString& severity,
                  const QString& timestamp,
                  const QString& message);
    void clear();

signals:
    void countChanged();

private:
    struct Entry {
        QString formatted;
        QString source;
        QString severity;
        QString timestamp;
        QString message;
    };

    QList<Entry> m_entries;
    static constexpr int MaxEntries = 500;  // Cap to avoid unbounded growth
};

#endif // LOGMODEL_H
