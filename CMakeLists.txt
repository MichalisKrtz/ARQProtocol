cmake_minimum_required(VERSION 3.30)
project(ARQProtocol)

set(CMAKE_CXX_STANDARD 20)

add_executable(ARQProtocol main.cpp
        src/ARQConnection.cpp
        src/ARQConnection.h
        src/Sender.cpp
        src/Sender.h
        src/Receiver.cpp
        src/Receiver.h
        src/Message.cpp
        src/Message.h
        src/Acknowledgement.cpp
        src/Acknowledgement.h
        src/Contants.h)