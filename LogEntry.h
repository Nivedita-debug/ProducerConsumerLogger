#ifndef LOGENTRY_H
#define LOGENTRY_H

#include <QString>
#include <QDateTime>

// Severity levels for log events
enum class Severity {
    Debug,
    Info,
    Warning,
    Error
};

// Represents a single log event produced by a background thread
struct LogEntry {
    QString   source;      // e.g. "Sensor", "Network", "System"
    Severity  severity;
    QString   message;
    QDateTime timestamp;   // set by the producer at creation time

    LogEntry() = default;

    LogEntry(const QString& source, Severity severity, const QString& message)
        : source(source)
        , severity(severity)
        , message(message)
        , timestamp(QDateTime::currentDateTime())
    {}

    // Human-readable severity string
    static QString severityToString(Severity s) {
        switch (s) {
        case Severity::Debug:   return QStringLiteral("DEBUG");
        case Severity::Info:    return QStringLiteral("INFO");
        case Severity::Warning: return QStringLiteral("WARNING");
        case Severity::Error:   return QStringLiteral("ERROR");
        }
        return QStringLiteral("UNKNOWN");
    }

    // Formatted single-line representation used by the consumer
    QString formatted() const {
        return QString("[%1] [%2] [%3] %4")
            .arg(timestamp.toString("hh:mm:ss.zzz"),
                 severityToString(severity),
                 source,
                 message);
    }
};

#endif // LOGENTRY_H
