cmake_minimum_required(VERSION 2.8)
project(mycf)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/modules/")

# testing
add_subdirectory(../../extlibs/gtest extlibs/gtest)
include_directories(../../extlibs/gtest/include)
enable_testing()

# librdf
find_package(Redland REQUIRED)
include_directories(${REDLAND_INCLUDE_DIR})

find_package(Raptor REQUIRED)
include_directories(${RAPTOR_INCLUDE_DIR})

find_package(Rasqal REQUIRED)
include_directories(${RASQAL_INCLUDE_DIR})


set(HEADER_FILES
    myCF.h
)

set(SOURCE_FILES
    myCF.cpp
)

add_library(mycf SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(mycf ${REDLAND_LIBRARIES})

add_subdirectory(test)
