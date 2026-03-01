#ifndef PRODUCERTHREAD_H
#define PRODUCERTHREAD_H

#include "SharedBuffer.h"
#include <QThread>

/*
 * ProducerThread — a QThread subclass that generates simulated log events
 * and pushes them into the SharedBuffer.
 *
 * Three producer types are supported:
 *   Sensor  — temperature, pressure, humidity readings
 *   Network — HTTP requests, connection events, timeouts
 *   System  — CPU load, memory usage, disk I/O warnings
 *
 * Each producer sleeps for a random interval between events to simulate
 * real-world asynchronous data arrival.
 */
class ProducerThread : public QThread
{
    Q_OBJECT
public:
    enum class ProducerType { Sensor, Network, System };

    ProducerThread(SharedBuffer* buffer, ProducerType type, QObject* parent = nullptr);

    void stopProducing();

protected:
    void run() override;

private:
    LogEntry generateEvent() const;

    SharedBuffer*  m_buffer;
    ProducerType   m_type;
    bool           m_running = true;
};

#endif // PRODUCERTHREAD_H
