cmake_minimum_required(VERSION 2.8.12)
project(anatomyDB)

find_package(SWIG 3)
find_package(PythonLibs)

if (NOT PIPER_SOURCE_DIR)
    set(PIPER_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    include(${PIPER_SOURCE_DIR}/cmake/common.cmake)
    include_directories(${PIPER_SOURCE_DIR}/extlibs/eigen-3.2.3)
    enable_testing()
endif()

find_package(Qt5 COMPONENTS Core Qml Sql)
set(CMAKE_AUTOMOC ON)

set(HEADER_FILES
    types.h
    query.h
    check.h
    FrameFactory.h
    treeitem.h
    treemodel.h
    anatomictreemodel.h
)

set(SOURCE_FILES
    query.cpp
    check.cpp
    FrameFactory.cpp
    computeFrameISB.cpp
    treeitem.cpp
    treemodel.cpp
    anatomictreemodel.cpp
)

set(QML_FILES
    qml/AnatomyDB/SearchComponent.qml
    qml/AnatomyDB/SearchTree.qml
    qml/AnatomyDB/qmldir
)

set(DATA_CSV_FILES
    data/class.csv
    data/entity_mycf_doNotEdit.csv
    data/entity_user.csv
    data/synonym.csv
    data/landmark.csv
    data/regions.csv
    data/entity_partOf_region.csv
    data/frames.csv
    data/joint_extra_info.csv
    data/skin.csv
)

set(QRC_FILES
    resource_anatomyDB.qrc
)

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

set(ANATOMYDB_FILE "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/anatomyDB.sqlite")

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES} ${ANATOMYDB_FILE} data/create.sql)
target_link_libraries(${PROJECT_NAME} Qt5::Core Qt5::Qml Qt5::Sql)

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

if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.anatomyDB python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    find_path(PYTHON_NUMPY_INCLUDE_PATH "numpy/numpyconfig.h" "${PYTHON_INCLUDE_PATH}" "${PYTHON_INCLUDE_PATH}/../Lib/site-packages/numpy/core/include" "/opt/local/Library/Frameworks/Python.framework/Versions/2.7/lib/python2.7/site-packages/numpy/core/include")
    if (DEFINED PYTHON_NUMPY_INCLUDE_PATH)
        message(STATUS "Found numpy headers in ${PYTHON_NUMPY_INCLUDE_PATH}")
        include_directories(${PYTHON_NUMPY_INCLUDE_PATH})
    else()
        message(FATAL_ERROR "python numpy includes were not found, set the PYTHON_NUMPY_INCLUDE_PATH variable")
    endif()

    include(${SWIG_USE_FILE})

    set(SWIG_FILE anatomyDB.i)
    set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(${SWIG_FILE} PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(${PROJECT_NAME} python ${SWIG_FILE})
    swig_link_libraries(${PROJECT_NAME} ${PYTHON_LIBRARIES} ${PROJECT_NAME})
    set_target_properties(${SWIG_MODULE_anatomyDB_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})

    if(MSVC_IDE)
	    add_custom_command(TARGET ${SWIG_MODULE_anatomyDB_REAL_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SWIG_OUTDIR}/$<CONFIGURATION>/" "${CMAKE_SWIG_OUTDIR}/" )
		#make a copy for generating anatomyDB documentation appendix - more simple this way than making a path setting for all the configuration types in the documentation project
		add_custom_command(TARGET anatomyDB POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIGURATION>/anatomyDB.dll" "${CMAKE_SWIG_OUTDIR}/")
    endif()

    install(TARGETS ${SWIG_MODULE_anatomyDB_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/anatomyDB.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_anatomyDB_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_anatomyDB_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

find_package(Octave)
if(FALSE AND SWIG_FOUND AND OCTAVE_FOUND)
    message(STATUS "Add anatomyDB octave package generation using SWIG")
    include_directories(${OCTAVE_INCLUDE_DIRS})
    include_directories("${OCTAVE_INCLUDE_DIRS}/../")
    include(${SWIG_USE_FILE})

    set(SWIG_FILE anatomyDB_octave.i)
    set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)

    swig_add_module("${PROJECT_NAME}_octave" octave ${SWIG_FILE})
    set_target_properties("${PROJECT_NAME}_octave" PROPERTIES OUTPUT_NAME ${PROJECT_NAME}) # output file is anatomyDB.oct
    swig_link_libraries("${PROJECT_NAME}_octave" ${OCTAVE_LIBRARIES} ${PROJECT_NAME})

    install(TARGETS "${PROJECT_NAME}_octave" DESTINATION "lib/octave/${OCTAVE_MAJOR_VERSION}.${OCTAVE_MINOR_VERSION}.${OCTAVE_PATCH_VERSION}/oct")
    if(UNIX)
        set_target_properties("${PROJECT_NAME}_octave" PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties("${PROJECT_NAME}_octave" PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

add_subdirectory(test)
add_subdirectory(demo)

if(MSVC_IDE)
  add_dependencies(test_anatomyDB copyAnatomyDb)
endif()
