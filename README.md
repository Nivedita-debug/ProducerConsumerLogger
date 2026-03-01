# Producer-Consumer Logger

A Qt 6 / QML application demonstrating the **Producer-Consumer pattern** with threads. Background producer threads generate simulated log events (sensor data, network events, system metrics), a consumer thread processes and formats them, and a QML front-end displays a live scrolling log feed.

## Threading Concepts Covered

| Concept | Where Used |
|---|---|
| **QMutex** | `SharedBuffer` — guards the internal queue so only one thread accesses it at a time |
| **QWaitCondition** | `SharedBuffer` — `bufferNotFull` (producers wait) and `bufferNotEmpty` (consumer waits) |
| **QThread** | `ProducerThread` and `ConsumerThread` subclass QThread and override `run()` |
| **Qt::QueuedConnection** | `main.cpp` — safely bridges the consumer thread's signal to the GUI-thread model |

## Architecture

```
 ┌──────────────┐
 │ SensorProducer│──┐
 └──────────────┘  │
 ┌──────────────┐  │   ┌──────────────┐   signal    ┌──────────┐   model   ┌──────┐
 │NetworkProducer│──┼──>│ SharedBuffer  │──────────>│ Consumer  │────────>│LogModel│──> QML
 └──────────────┘  │   │ (QMutex +     │           │  Thread   │         │        │   ListView
 ┌──────────────┐  │   │ QWaitCond)    │           └──────────┘         └──────────┘
 │SystemProducer │──┘   └──────────────┘
 └──────────────┘
```

**SharedBuffer** is a bounded queue (capacity 50). Producers block when full; the consumer blocks when empty. Both use `QWaitCondition::wait()` to sleep efficiently instead of busy-waiting.

## Project Structure

```
ProducerConsumerLogger/
├── CMakeLists.txt        # Qt 6 CMake build configuration
├── main.cpp              # App entry — creates threads, wires signals, runs engine
├── SharedBuffer.h        # Thread-safe bounded buffer (QMutex + QWaitCondition)
├── LogEntry.h            # Log event struct with severity and formatting
├── ProducerThread.h/cpp  # 3 producer types: Sensor, Network, System
├── ConsumerThread.h/cpp  # Reads buffer, emits formatted entries
├── LogModel.h/cpp        # QAbstractListModel for QML binding
├── Main.qml              # Live scrolling log feed UI
├── .gitignore
└── README.md
```

## Build & Run

### Prerequisites
- Qt 6.5+ with Qt Quick module
- CMake 3.16+
- C++17 compiler

### Build
```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64
cmake --build .
```

### Run
```bash
./ProducerConsumerLogger
```

## QML UI Features

- **Color-coded severity badges** — ERROR (red), WARNING (orange), INFO (blue), DEBUG (gray)
- **Source badges** — Sensor (green), Network (cyan), System (purple)
- **Auto-scroll** — list follows new entries in real time
- **Clear button** — reset the log feed
- **Entry count** — displayed in the header
- **Dark theme** — Catppuccin Mocha color scheme

## How It Works

1. Three **ProducerThreads** run in parallel, each generating random log events with varying severity and sleeping for 200–1500 ms between events.
2. Producers call `SharedBuffer::produce()` which locks the mutex, waits if the buffer is full, enqueues the entry, and wakes the consumer.
3. The **ConsumerThread** calls `SharedBuffer::consume()` in a loop, blocking until data is available, then emits `logReady()`.
4. The signal crosses the thread boundary via `Qt::QueuedConnection` to **LogModel::addEntry()**, which inserts the entry and notifies the QML ListView.
5. On shutdown, producers are stopped first, then the buffer is signaled, and all threads are joined cleanly.
