cmake_minimum_required(VERSION 2.8.12)
project(anatomyDB)

# in case anatomyDB is compiled standalone
if (NOT CMAKE_SWIG_OUTDIR)
    set(CMAKE_SWIG_FLAGS "-I${CMAKE_SOURCE_DIR}/../../swig")
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    if(MSVC_IDE)
        set(CMAKE_SWIG_OUTDIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/lib/python2.7/site-packages/piper)
    else()
        set(CMAKE_SWIG_OUTDIR ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/python2.7/site-packages/piper)
    endif()
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
    include_directories(..)
    add_subdirectory(../../extlibs/gtest gtest)
    include_directories(../../extlibs/gtest/include)
    include_directories(../../extlibs/eigen-3.2.3)
    include_directories(../../extlibs)
    enable_testing()
    if(NOT MSVC)
        add_definitions(-std=c++11)
    endif()
endif()

find_package(Qt5 COMPONENTS Core Sql)

set(HEADER_FILES
    types.h
    query.h
    check.h
    FrameFactory.h
)

set(SOURCE_FILES
    query.cpp
    check.cpp
    FrameFactory.cpp
    computeFrameISB.cpp
)

set(SWIG_FILE
     anatomyDB.i
)

set(DATA_CSV_FILES
    data/class.csv
    data/entity_mycf_doNotEdit.csv
    data/synonym.csv
    data/landmark.csv
    data/anatomical_frames.csv
    data/joint_extra_info.csv
)

set(ANATOMYDB_FILE "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/anatomyDB.sqlite")

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILE} ${ANATOMYDB_FILE} data/create.sql)
target_link_libraries(${PROJECT_NAME} Qt5::Core Qt5::Sql)

## generate the database sqlite file at compile time
if(WIN32)
    find_program(SQLITE3_PROGRAM sqlite3 PATHS "${Piper_SOURCE_DIR}/../extsoft/sqlite-shell-win32-x86-3081101/")
else()
    find_program(SQLITE3_PROGRAM sqlite3 PATHS ENV PATH)
endif()
if(SQLITE3_PROGRAM STREQUAL "SQLITE3_PROGRAM-NOTFOUND")
    message(FATAL_ERROR "sqlite3 program was not found")
endif()
message(STATUS "Found sqlite3 in ${SQLITE3_PROGRAM}")

add_custom_command(
    OUTPUT ${ANATOMYDB_FILE}
    DEPENDS ${DATA_CSV_FILES} "data/create.sql"
    COMMAND ${CMAKE_COMMAND} -E remove ${ANATOMYDB_FILE}
    COMMAND ${SQLITE3_PROGRAM} ${ANATOMYDB_FILE} < create.sql
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data"
    COMMENT "Building database to ${ANATOMYDB_FILE}"
)

if(MSVC_IDE)
    add_custom_target("copyAnatomyDb" 
                      COMMAND ${CMAKE_COMMAND} -E copy "${ANATOMYDB_FILE}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIGURATION>/"
					  DEPENDS ${ANATOMYDB_FILE}
					  COMMENT "Copy anatomyDB.sqlite"
	)
    ADD_CUSTOM_COMMAND(
        TARGET copyAnatomyDb
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${ANATOMYDB_FILE}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIGURATION>/"
    )
	#if test is executed individually for debuging inside Visual studio environment for instance, db is needed in this specific directory
    ADD_CUSTOM_COMMAND(
        TARGET copyAnatomyDb
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${ANATOMYDB_FILE}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/"
    )
endif()

if(WIN32)
    install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
    install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()
install(FILES ${HEADER_FILES} DESTINATION include/piper/anatomyDB)
install(FILES ${ANATOMYDB_FILE} DESTINATION bin)

find_package(SWIG)
IF(NOT PYTHONLIBS_FOUND)
    find_package(PythonLibs)
endif()
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.anatomyDB python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    if(WIN32)
        include_directories(${PYTHON_INCLUDE_PATH}/../Lib/site-packages/numpy/core/include)
    endif()
    include(${SWIG_USE_FILE})

    set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(${SWIG_FILE} PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(${PROJECT_NAME} python ${SWIG_FILE})
    swig_link_libraries(${PROJECT_NAME} ${PYTHON_LIBRARIES} ${PROJECT_NAME})
    set_target_properties(${SWIG_MODULE_anatomyDB_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_anatomyDB_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/anatomyDB.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_anatomyDB_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_anatomyDB_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

# find_package(Octave)
# if(SWIG_FOUND AND OCTAVE_FOUND)
#     message(STATUS "Add anatomyDB octave package generation using SWIG")
#     include_directories(${OCTAVE_INCLUDE_DIRS})
#     include(${SWIG_USE_FILE})
# 
# # TODO
# #    install(TARGETS ${SWIG_MODULE_anatomyDB_octave_REAL_NAME} DESTINATION lib/octave/package)
# #    install(FILES ${CMAKE_SWIG_OUTDIR}/anatomyDB.py DESTINATION lib/octave/package)
# 
# endif()

add_subdirectory(test)

if(MSVC_IDE)
    add_dependencies(test_anatomyDB copyAnatomyDb)
endif()

