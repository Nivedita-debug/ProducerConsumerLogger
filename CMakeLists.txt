cmake_minimum_required(VERSION 3.16)
project(ProducerConsumerLogger VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick)

qt_add_executable(ProducerConsumerLogger
    main.cpp
    SharedBuffer.h
    LogEntry.h
    ProducerThread.h ProducerThread.cpp
    ConsumerThread.h ConsumerThread.cpp
    LogModel.h LogModel.cpp
)

qt_add_qml_module(ProducerConsumerLogger
    URI ProducerConsumerLogger
    VERSION 1.0
    QML_FILES Main.qml
)

target_link_libraries(ProducerConsumerLogger PRIVATE
    Qt6::Core
    Qt6::Quick
)
