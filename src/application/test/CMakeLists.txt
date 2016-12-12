project(test_piper)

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

add_executable(${PROJECT_NAME} ${HEADER_FILES} ${SOURCE_FILES} ${PYTHON_FILES})
target_link_libraries(${PROJECT_NAME} ${PYTHON_LIBRARIES} gtest Qt5::Core pipercommon)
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

if(MSVC_IDE)
    foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
        add_test(NAME ${PROJECT_NAME}_${CONFIGURATION} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND ${PROJECT_NAME} CONFIGURATIONS ${CONFIGURATION})
    endforeach()
else()
    add_test(NAME ${PROJECT_NAME} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND ${PROJECT_NAME} --gtest_output=${GTEST_OUTPUT})
    if(WIN32)
        set_tests_properties(${PROJECT_NAME} PROPERTIES ENVIRONMENT "PATH=${SOFA_ROOT}/bin\;${PIPER_QT_INSTALL_PREFIX}/bin\;${VTK_INSTALL_PREFIX}/bin\;${Boost_LIBRARY_DIRS}\;$ENV{PATH}")
    endif()
endif()
# add_test(NAME ${PROJECT_NAME} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND ${PROJECT_NAME} --gtest_output=${GTEST_OUTPUT})


#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
if(MSVC_IDE)
    foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
        set (PATH_WINDOWS $ENV{PATH})
        STRING(REPLACE ";" "\\;" PATH_WINDOWS "${PATH_WINDOWS}")
        set (PATH_WINDOWS "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CONFIGURATION}/\;${PIPER_PACKAGE_DIR}/Python27/\;${PIPER_PACKAGE_DIR}/Python27/lib/\;${SOFA_ROOT}/bin/\;${XMLLINT_DIR}/\;${Mesquite_BINARY_DIR}/\;${Boost_LIBRARY_DIRS}\;${VTK_INSTALL_PREFIX}/bin\;${_qt5Core_install_prefix}/bin\;${PATH_WINDOWS}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
        set_tests_properties(${PROJECT_NAME}_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${PATH_WINDOWS};SOFA_ROOT=${SOFA_ROOT};PYTHONPATH=${PIPER_PACKAGE_DIR}/Python27/;PYTHONHOME=${PIPER_PACKAGE_DIR}/Python27/;PYTHONUSERBASE=${PIPER_PACKAGE_DIR}/Python27/")
    endforeach()
    
    SET(USERFILE_ENVIRONMENT "PATH=${PATH_WINDOWS}/;QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/;QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/;QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms;QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/;SOFA_ROOT=${SOFA_ROOT};PYTHONPATH=${PIPER_PACKAGE_DIR}/Python27/;PYTHONHOME=${PIPER_PACKAGE_DIR}/Python27/;PYTHONUSERBASE=${PIPER_PACKAGE_DIR}/Python27/")
        
    SET(USERFILE_WORKINGDIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CONFIGURATION}")

	# Configure the template file
	SET(USER_FILE ${PROJECT_NAME}.vcxproj.user)
	SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
	CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
    
endif()



# add_test(NAME ${PROJECT_NAME} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND ${PROJECT_NAME} --gtest_output=${GTEST_OUTPUT})
