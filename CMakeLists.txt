cmake_minimum_required(VERSION 4.0)
project(Assignment_2___Notification_System)

set(CMAKE_CXX_STANDARD 20)

add_executable(Assignment_2___Notification_System main.cpp
        src/User.cpp
        include/User.h
        src/Policy.cpp
        include/Policy.h
        src/Deduper.cpp
        include/Deduper.h
        src/Delivery.cpp
        include/Delivery.h
        src/Logger.cpp
        include/Logger.h
        src/NotificationEngine.cpp
        include/NotificationEngine.h
)
