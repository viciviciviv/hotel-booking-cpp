cmake_minimum_required(VERSION 3.16)
project(hotel-booking-cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(hotel_core STATIC
    src/Date.cpp
    src/Booking.cpp
    src/hotel.cpp
    src/storage.cpp
)
target_include_directories(hotel_core PUBLIC include)

add_executable(hotel_console src/main.cpp)
target_link_libraries(hotel_console PRIVATE hotel_core)

set(HOTEL_QT_SOURCES
    src/qt/main.cpp
    src/qt/MainWindow.cpp
    src/qt/MainWindow.h
    src/qt/LoginPage.cpp
    src/qt/LoginPage.h
    src/qt/HomePage.cpp
    src/qt/HomePage.h
    src/qt/RoomCardWidget.cpp
    src/qt/RoomCardWidget.h
    src/qt/BookingDialog.cpp
    src/qt/BookingDialog.h
    src/qt/AppStyle.h
)

qt_add_executable(hotel_qt ${HOTEL_QT_SOURCES})
target_link_libraries(hotel_qt PRIVATE hotel_core Qt6::Widgets)

foreach(target hotel_console hotel_qt)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${target}>/data
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/data/rooms.json
            $<TARGET_FILE_DIR:${target}>/data/rooms.json
    )
endforeach()
