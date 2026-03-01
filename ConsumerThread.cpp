#include "ConsumerThread.h"

ConsumerThread::ConsumerThread(SharedBuffer* buffer, QObject* parent)
    : QThread(parent)
    , m_buffer(buffer)
{}

void ConsumerThread::run()
{
    LogEntry entry;

    // consume() blocks via QWaitCondition when the buffer is empty.
    // It returns false only after SharedBuffer::stop() is called and
    // all remaining entries have been drained.
    while (m_buffer->consume(entry)) {
        emit logReady(
            entry.formatted(),
            entry.source,
            LogEntry::severityToString(entry.severity),
            entry.timestamp.toString("hh:mm:ss.zzz"),
            entry.message
        );
    }
}
