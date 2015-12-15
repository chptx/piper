cmake_minimum_required(VERSION 2.8.12)
project(units)

set(HEADER_FILES
    units.h
)

add_subdirectory(test)
#add_library(${PROJECT_NAME} ${HEADER_FILES})

install(FILES ${HEADER_FILES} DESTINATION include/piper/units)