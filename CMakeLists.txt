cmake_minimum_required(VERSION 3.16)
project(PlatformDemo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt6 6.3 REQUIRED COMPONENTS Core Gui Widgets)

set(DBUS_AVAILABLE OFF)
if(UNIX AND NOT APPLE)
    find_package(Qt6 REQUIRED COMPONENTS DBus)
    set(DBUS_AVAILABLE ON)
endif()

qt_standard_project_setup()

qt_add_executable(PlatformDemo
    main.cpp
    mainwindow.cpp
    mainwindow.h
    platformservices.cpp
    platformservices.h
)

target_link_libraries(PlatformDemo PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

if(DBUS_AVAILABLE)
    target_link_libraries(PlatformDemo PRIVATE Qt6::DBus)
    target_compile_definitions(PlatformDemo PRIVATE USE_DBUS_NOTIFICATIONS)
endif()

qt_add_resources(PlatformDemo "app_files"
    PREFIX "/"
    FILES
        icons/app.svg
        text/hotkeys.txt
)

set_target_properties(PlatformDemo PROPERTIES
    WIN32_EXECUTABLE OFF
    MACOSX_BUNDLE OFF
)

install(TARGETS PlatformDemo
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)