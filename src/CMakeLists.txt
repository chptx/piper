cmake_minimum_required (VERSION 2.8)
project("piper")

# common cmake options

# Enable the organisation in folders for generators that support
# it. (E.g. some versions of Visual Studio have 'solution folders')
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
include_directories ("${PROJECT_SOURCE_DIR}")

# C++11 for unix
if(NOT MSVC)
    add_definitions(-std=gnu++11)
endif()

find_package(Qt5 COMPONENTS Core Qml Quick Widgets REQUIRED)
set(CMAKE_AUTOMOC ON)

add_subdirectory(common)
add_subdirectory(app)

