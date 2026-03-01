#ifndef SHAREDBUFFER_H
#define SHAREDBUFFER_H

#include "LogEntry.h"
#include <QMutex>
#include <QWaitCondition>
#include <QQueue>

/*
 * SharedBuffer — a thread-safe bounded buffer (producer-consumer pattern).
 *
 * THREADING CONCEPTS DEMONSTRATED:
 *
 *  QMutex          — mutual exclusion lock. Only one thread can hold the
 *                    mutex at a time, protecting the internal queue from
 *                    concurrent reads/writes.
 *
 *  QWaitCondition  — allows a thread to sleep until another thread signals
 *                    that a condition has changed.
 *
 *      bufferNotFull   — producers wait on this when the queue is full.
 *                        The consumer signals it after removing an item.
 *
 *      bufferNotEmpty  — the consumer waits on this when the queue is empty.
 *                        A producer signals it after inserting an item.
 *
 *  Flow:
 *      Producer                          Consumer
 *      --------                          --------
 *      lock mutex                        lock mutex
 *      while (queue full)                while (queue empty)
 *          wait(bufferNotFull)               wait(bufferNotEmpty)
 *      enqueue item                      dequeue item
 *      signal bufferNotEmpty             signal bufferNotFull
 *      unlock mutex                      unlock mutex
 */
class SharedBuffer
{
public:
    explicit SharedBuffer(int capacity = 50)
        : m_capacity(capacity)
    {}

    // Called by producer threads to add a log entry.
    // Blocks if the buffer is full until the consumer removes an item.
    void produce(const LogEntry& entry)
    {
        QMutexLocker locker(&m_mutex);  // RAII lock — automatically unlocks on scope exit

        // --- Wait while buffer is full ---
        // QWaitCondition::wait() atomically releases the mutex and puts the
        // thread to sleep.  When woken, it re-acquires the mutex before
        // returning.  The while-loop guards against spurious wake-ups.
        while (m_queue.size() >= m_capacity) {
            m_bufferNotFull.wait(&m_mutex);
        }

        m_queue.enqueue(entry);

        // Wake one waiting consumer (if any) so it knows data is available.
        m_bufferNotEmpty.wakeOne();
    }

    // Called by the consumer thread to retrieve the next log entry.
    // Blocks if the buffer is empty until a producer adds an item.
    // Returns false if the buffer has been shut down and is empty.
    bool consume(LogEntry& entry)
    {
        QMutexLocker locker(&m_mutex);

        // --- Wait while buffer is empty ---
        while (m_queue.isEmpty() && !m_stopped) {
            m_bufferNotEmpty.wait(&m_mutex);
        }

        // If stopped and nothing left, signal completion.
        if (m_queue.isEmpty() && m_stopped)
            return false;

        entry = m_queue.dequeue();

        // Wake one waiting producer (if any) so it knows space is available.
        m_bufferNotFull.wakeOne();
        return true;
    }

    // Called during shutdown — wakes all waiting threads so they can exit.
    void stop()
    {
        QMutexLocker locker(&m_mutex);
        m_stopped = true;
        m_bufferNotEmpty.wakeAll();  // Wake consumer so it can see m_stopped
        m_bufferNotFull.wakeAll();   // Wake producers so they can exit
    }

    int size()
    {
        QMutexLocker locker(&m_mutex);
        return m_queue.size();
    }

private:
    QQueue<LogEntry> m_queue;
    int              m_capacity;
    bool             m_stopped = false;

    QMutex          m_mutex;            // Protects m_queue and m_stopped
    QWaitCondition  m_bufferNotFull;    // Producers wait here when queue is full
    QWaitCondition  m_bufferNotEmpty;   // Consumer waits here when queue is empty
};

#endif // SHAREDBUFFER_H
