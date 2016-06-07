cmake_minimum_required(VERSION 2.8.12)
project(units)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()


set(HEADER_FILES
    units.h
)

add_subdirectory(test)
#add_library(${PROJECT_NAME} ${HEADER_FILES})

install(FILES ${HEADER_FILES} DESTINATION include/piper/units)