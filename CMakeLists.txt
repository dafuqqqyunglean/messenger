cmake_minimum_required(VERSION 3.16)

project(QtMessenger)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    WebSockets
)

add_executable(messenger
    main.cpp
    server/ChatServer.cpp
    client/ChatClient.cpp
    client/MessageModel.cpp
    client/UserModel.cpp
    server/ChatServer.h
    client/ChatClient.h
    client/MessageModel.h
    client/UserModel.h
    resources.qrc
)

target_link_libraries(messenger
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::WebSockets
)