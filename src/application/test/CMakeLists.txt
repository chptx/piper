project(piper-test)

IF(NOT PYTHONLIBS_FOUND)
    find_package(PythonLibs REQUIRED)
endif()
include_directories(${PYTHON_INCLUDE_PATH})

find_package(Qt5 COMPONENTS Core REQUIRED)

set(HEADER_FILES
)

set(SOURCE_FILES
    main.cpp
)

set(SWIG_FILE test.i)

add_executable(piper-test ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(piper-test ${PYTHON_LIBRARIES} gtest Qt5::Core pipercommon)

find_package(SWIG)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.test python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})
    set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
    swig_add_module(test python ${SWIG_FILE})
    swig_link_libraries(test ${PYTHON_LIBRARIES} gtest)
    set_target_properties(${SWIG_MODULE_test_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_test_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/test.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_test_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_test_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

add_test(NAME test_piper WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND piper-test ${PIPER_SHARE_DIR} --gtest_output=${GTEST_OUTPUT})
