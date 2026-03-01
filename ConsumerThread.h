#ifndef CONSUMERTHREAD_H
#define CONSUMERTHREAD_H

#include "SharedBuffer.h"
#include <QThread>

/*
 * ConsumerThread — reads log entries from the SharedBuffer, formats them,
 * and emits a signal so the UI (LogModel) can display them.
 *
 * This is the single consumer in the pattern.  It blocks on
 * SharedBuffer::consume() when the buffer is empty, waking up as soon
 * as a producer inserts a new entry.
 */
class ConsumerThread : public QThread
{
    Q_OBJECT
public:
    explicit ConsumerThread(SharedBuffer* buffer, QObject* parent = nullptr);

signals:
    // Emitted for every processed log entry.
    // Connected to LogModel::addEntry() via a queued connection (cross-thread).
    void logReady(const QString& formatted,
                  const QString& source,
                  const QString& severity,
                  const QString& timestamp,
                  const QString& message);

protected:
    void run() override;

private:
    SharedBuffer* m_buffer;
};

#endif // CONSUMERTHREAD_H
