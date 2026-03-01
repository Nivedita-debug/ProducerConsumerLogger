#include "ProducerThread.h"
#include <QRandomGenerator>

ProducerThread::ProducerThread(SharedBuffer* buffer, ProducerType type, QObject* parent)
    : QThread(parent)
    , m_buffer(buffer)
    , m_type(type)
{}

void ProducerThread::stopProducing()
{
    m_running = false;
}

void ProducerThread::run()
{
    while (m_running) {
        LogEntry entry = generateEvent();
        m_buffer->produce(entry);

        // Sleep for a random interval (200–1500 ms) to simulate
        // asynchronous real-world event timing.
        int sleepMs = QRandomGenerator::global()->bounded(200, 1500);
        QThread::msleep(sleepMs);
    }
}

LogEntry ProducerThread::generateEvent() const
{
    auto* rng = QRandomGenerator::global();

    switch (m_type) {

    case ProducerType::Sensor: {
        // Simulate temperature, pressure, and humidity sensor readings
        static const QStringList messages = {
            "Temperature reading: %1°C",
            "Pressure reading: %1 hPa",
            "Humidity reading: %1%",
            "Vibration level: %1 mm/s",
            "Light intensity: %1 lux"
        };
        QString msg = messages[rng->bounded(messages.size())]
                          .arg(rng->bounded(150, 4500) / 10.0, 0, 'f', 1);

        // Occasionally produce warnings/errors for high readings
        Severity sev = Severity::Info;
        if (rng->bounded(100) < 10)      sev = Severity::Warning;
        else if (rng->bounded(100) < 3)   sev = Severity::Error;

        return LogEntry("Sensor", sev, msg);
    }

    case ProducerType::Network: {
        static const QStringList okMessages = {
            "GET /api/status 200 OK (23ms)",
            "POST /api/data 201 Created (45ms)",
            "GET /api/health 200 OK (12ms)",
            "WebSocket connection established",
            "DNS resolved api.example.com -> 10.0.1.5"
        };
        static const QStringList warnMessages = {
            "GET /api/report 408 Request Timeout",
            "Connection pool nearing capacity (85%)",
            "Retry attempt 2/3 for POST /api/upload",
            "SSL certificate expires in 7 days"
        };
        static const QStringList errMessages = {
            "GET /api/users 503 Service Unavailable",
            "Connection refused to 10.0.1.99:5432",
            "TLS handshake failed: certificate expired"
        };

        int roll = rng->bounded(100);
        if (roll < 60)
            return LogEntry("Network", Severity::Info,
                            okMessages[rng->bounded(okMessages.size())]);
        if (roll < 85)
            return LogEntry("Network", Severity::Warning,
                            warnMessages[rng->bounded(warnMessages.size())]);
        return LogEntry("Network", Severity::Error,
                        errMessages[rng->bounded(errMessages.size())]);
    }

    case ProducerType::System: {
        static const QStringList debugMessages = {
            "GC cycle completed in 8ms, freed 12MB",
            "Thread pool: 3/8 active workers",
            "Cache hit ratio: 94.2%"
        };
        static const QStringList infoMessages = {
            QString("CPU usage: %1%").arg(rng->bounded(10, 70)),
            QString("Memory usage: %1 MB / 2048 MB").arg(rng->bounded(400, 1400)),
            "Disk I/O: 12 MB/s read, 4 MB/s write",
            "Process uptime: 4h 23m"
        };
        static const QStringList warnMessages = {
            QString("CPU spike detected: %1%").arg(rng->bounded(85, 100)),
            QString("Memory usage high: %1 MB / 2048 MB").arg(rng->bounded(1800, 2040)),
            "Disk usage at 89% — consider cleanup"
        };

        int roll = rng->bounded(100);
        if (roll < 20)
            return LogEntry("System", Severity::Debug,
                            debugMessages[rng->bounded(debugMessages.size())]);
        if (roll < 70)
            return LogEntry("System", Severity::Info,
                            infoMessages[rng->bounded(infoMessages.size())]);
        if (roll < 90)
            return LogEntry("System", Severity::Warning,
                            warnMessages[rng->bounded(warnMessages.size())]);
        return LogEntry("System", Severity::Error,
                        "Watchdog: main loop stalled for 5s");
    }
    }

    return LogEntry("Unknown", Severity::Debug, "Fallback event");
}
