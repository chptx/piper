cmake_minimum_required(VERSION 2.8.12)
project(anatomyDB)

find_package(Qt5 COMPONENTS Core Sql)

set(HEADER_FILES
    query.h
)

set(SOURCE_FILES
    query.cpp
)

set(SWIG_FILES
#     anatomyDB.i
)

set(DATA_CSV_FILES
    data/entity.csv
    data/class.csv
)

# RPATH for unix, used at install time to set rpath of executable
if(UNIX)
    set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN")
endif(UNIX)

set(ANATOMYDB_FILE "${piper-app_BINARY_DIR}/anatomyDB.sqlite")

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES} ${ANATOMYDB_FILE})
target_link_libraries(${PROJECT_NAME} Qt5::Core Qt5::Sql)

## generate the database sqlite file at compile time
# TARGET ${PROJECT_NAME} PRE_BUILD
add_custom_command(
    OUTPUT ${ANATOMYDB_FILE}
    DEPENDS ${DATA_CSV_FILES} "data/create.sql"
    COMMAND ${CMAKE_COMMAND} -E remove ${ANATOMYDB_FILE}
    COMMAND sqlite3 ${ANATOMYDB_FILE} < create.sql
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data"
    COMMENT "Building database from csv files"
)

install(FILES ${HEADER_FILES} DESTINATION include/piper/anatomyDB)
install(FILES ${ANATOMYDB_FILE} DESTINATION bin)

add_subdirectory(test)

