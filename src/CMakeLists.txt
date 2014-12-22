cmake_minimum_required (VERSION 2.8)
project(Piper)

# common cmake options

# Enable the organisation in folders for generators that support
# it. (E.g. some versions of Visual Studio have 'solution folders')
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

# C++11 for unix
if(NOT MSVC)
    add_definitions(-std=gnu++11)
endif()

add_subdirectory(extlibs/sofa)
include_directories(extlibs/sofa/applications/plugins)

add_subdirectory(application)

