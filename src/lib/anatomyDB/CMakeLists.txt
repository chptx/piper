cmake_minimum_required(VERSION 2.8.12)
project(anatomyDB)

find_package(SQLite REQUIRED)

set(HEADER_FILES

)

set(SOURCE_FILES

)

set(SWIG_FILES
#     anatomyDB.i
)

# RPATH for unix, used at install time to set rpath of executable
if(UNIX)
    set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN")
endif(UNIX)

# add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
# target_link_libraries(${PROJECT_NAME} )

install(FILES ${HEADER_FILES} DESTINATION include/piper/anatomyDB)

# add_subdirectory(test)

