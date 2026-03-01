#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "SharedBuffer.h"
#include "LogModel.h"
#include "ProducerThread.h"
#include "ConsumerThread.h"

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);

    // -- Shared buffer (bounded to 50 entries) --
    SharedBuffer buffer(50);

    // -- QML model --
    LogModel logModel;

    // -- Consumer thread --
    // The consumer reads from the buffer and emits logReady().
    // Qt::QueuedConnection ensures the slot runs on the main (GUI) thread,
    // making it safe to update the model from the consumer's signal.
    ConsumerThread consumer(&buffer);
    QObject::connect(&consumer, &ConsumerThread::logReady,
                     &logModel,  &LogModel::addEntry,
                     Qt::QueuedConnection);

    // -- Producer threads (3 different sources) --
    ProducerThread sensorProducer(&buffer,  ProducerThread::ProducerType::Sensor);
    ProducerThread networkProducer(&buffer, ProducerThread::ProducerType::Network);
    ProducerThread systemProducer(&buffer,  ProducerThread::ProducerType::System);

    // -- Start all threads --
    consumer.start();
    sensorProducer.start();
    networkProducer.start();
    systemProducer.start();

    // -- Set up QML engine --
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("logModel", &logModel);

    engine.loadFromModule("ProducerConsumerLogger", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;

    int result = app.exec();

    // -- Graceful shutdown --
    // 1. Stop producers so they stop generating events
    sensorProducer.stopProducing();
    networkProducer.stopProducing();
    systemProducer.stopProducing();

    // 2. Stop the buffer — wakes the consumer if it's blocked
    buffer.stop();

    // 3. Wait for all threads to finish
    sensorProducer.wait();
    networkProducer.wait();
    systemProducer.wait();
    consumer.wait();

    return result;
}
