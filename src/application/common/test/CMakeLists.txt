
find_package(Qt5 COMPONENTS Core Widgets Qml Quick Concurrent REQUIRED)
set(CMAKE_AUTOMOC ON)

set(SOURCE_FILES
    Project_test.cpp
    ModuleParameter_test.cpp
    VtkDisplay_test.cpp
    VtkDisplay_test_window.qml
)

set(QML_FILES
    VtkDisplay_test_window.qml
)

set(QRC_FILES
    resource.qrc
)


qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

add_executable(test_common ${SOURCE_FILES})
target_link_libraries(test_common Qt5::Core pipercommon gtest)

if(MSVC_IDE)
foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
    add_test(NAME test_common_${CONFIGURATION} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_common CONFIGURATIONS ${CONFIGURATION})
endforeach()
else()
    add_test(NAME test_common WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_common --gtest_output=${GTEST_OUTPUT})
endif()

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC_IDE)
    SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${Mesquite_BINARY_DIR}/;${meshoptimizer_BINARY_DIR}/$(CONFIGURATION)/;${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_ROOT}/bin/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${sofaTools_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${anatomyDB_BINARY_DIR}/$(CONFIGURATION)/;${piper-common_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${VTK_INSTALL_PREFIX}/bin;${TETGEN_DIR};
		QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
		QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
		QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms 
		QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
		SOFA_ROOT=${SOFA_ROOT}
		PYTHONPATH=${PYTHON_DIR}/
		PYTHONHOME=${PYTHON_DIR}/
		PYTHONUSERBASE=${PYTHON_DIR}/")

	SET(USERFILE_WORKINGDIR "${PIPER_DATA_PATH}")
    # Configure the template file
    SET(USER_FILE test_common.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC_IDE)

IF(WIN32)
      foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
	    set (NEWPATH $ENV{PATH})
	    STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
        set (NEWPATH "${piper-common_BINARY_DIR}/${CONFIGURATION}/\;${SOFA_ROOT}/bin/\;${PYTHON_DIR}\;${PYTHON_DIR}/DLLs/\;${tinyxml2_BINARY_DIR}/${CONFIGURATION}/\;${hbm_BINARY_DIR}/${CONFIGURATION}/\;${Boost_LIBRARY_DIR}\;${QT_LIBRARY_DIRS}\;${QT_LIBRARY_DIR}\;${QT_BINARY_DIR}\;${_qt5Core_install_prefix}/bin\;${VTK_INSTALL_PREFIX}/bin/\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
		set_tests_properties(test_common_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
      endforeach()
ENDIF(WIN32)
