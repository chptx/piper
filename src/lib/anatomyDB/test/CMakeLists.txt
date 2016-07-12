project(test_anatomyDB)

set(SOURCE_FILES
    test_db.cpp
    test_FrameFactory.cpp
    test_computeFrameISB.cpp
)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME} anatomyDB gtest_main)

if(MSVC_IDE)
    foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
        add_test(NAME test_anatomyDB_${CONFIGURATION} WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CONFIGURATION} COMMAND test_anatomyDB --gtest_output=${GTEST_OUTPUT} CONFIGURATIONS ${CONFIGURATION})
    endforeach()
else()
    add_test(NAME test_anatomyDB WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} COMMAND test_anatomyDB --gtest_output=${GTEST_OUTPUT})
endif()

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC_IDE)
    SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_ROOT}/bin/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${anatomyDB_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${VTK_INSTALL_PREFIX}/bin;
	QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
	QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
	QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms 
	QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
	PYTHONPATH=${PYTHON_DIR}/
	PYTHONHOME=${PYTHON_DIR}/
	PYTHONUSERBASE=${PYTHON_DIR}/")
	SET(USERFILE_WORKINGDIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CONFIGURATION}")
	# Configure the template file
	SET(USER_FILE ${PROJECT_NAME}.vcxproj.user)
	SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${PIPER_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
    foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
      	set (NEWPATH $ENV{PATH})
	    STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
        set (NEWPATH "${PYTHON_DIR}\;${PYTHON_DIR}/DLLs/\;${SOFA_ROOT}/bin/\;${tinyxml2_BINARY_DIR}/${CONFIGURATION}/\;${anatomyDB_BINARY_DIR}/${CONFIGURATION}/\;${XMLLINT_DIR}\;${QT_LIBRARY_DIRS}\;${QT_LIBRARY_DIR}\;${QT_BINARY_DIR}\;${_qt5Core_install_prefix}/bin\;${Boost_LIBRARY_DIRS}\;${Boost_LIBRARY_DIR}\;${VTK_INSTALL_PREFIX}/bin\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
        set_tests_properties(${PROJECT_NAME}_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${NEWPATH} QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/")
    endforeach()
ENDIF()
