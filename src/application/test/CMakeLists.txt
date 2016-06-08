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

set(PYTHON_FILES
    test.py
)

set(SWIG_FILE test.i)

add_executable(test_piper ${HEADER_FILES} ${SOURCE_FILES} ${PYTHON_FILES})
target_link_libraries(test_piper ${PYTHON_LIBRARIES} gtest Qt5::Core pipercommon)
add_definitions(-DPIPER_SHARE_DIR="${PIPER_SHARE_DIR}")

find_package(SWIG)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.test python package generation using SWIG")
    include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})
    set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
    swig_add_module(test python ${SWIG_FILE})
    # TODO add dependency on ${SWIG_MODULE_test_REAL_NAME} to ${PYTHON_FILES}
    swig_link_libraries(test ${PYTHON_LIBRARIES} gtest)
    set_target_properties(${SWIG_MODULE_test_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_test_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/test.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_test_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_test_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC_IDE)
    SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${Mesquite_BINARY_DIR}/;${meshoptimizer_BINARY_DIR}/$(CONFIGURATION)/;${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_ROOT}/bin/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${sofaTools_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${anatomyDB_BINARY_DIR}/$(CONFIGURATION)/;${piper-common_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${VTK_INSTALL_PREFIX}/bin;${TETGEN_DIR};
        QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
        QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
        QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms 
        QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
        SOFA_ROOT=${SOFA_ROOT}
        PYTHONPATH=${PYTHON_DIR}
        PYTHONHOME=${PYTHON_DIR}
        PYTHONUSERBASE=${PYTHON_DIR}")

	SET(USERFILE_WORKINGDIR "${PIPER_DATA_PATH}")
    # Configure the template file
    SET(USER_FILE test_piper.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC_IDE)

add_test(NAME test_piper WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_piper --gtest_output=${GTEST_OUTPUT})
