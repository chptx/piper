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
        add_test(NAME ${PROJECT_NAME}_${CONFIGURATION} WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CONFIGURATION} COMMAND ${PROJECT_NAME} --gtest_output=${GTEST_OUTPUT} CONFIGURATIONS ${CONFIGURATION})
    endforeach()
else()
    add_test(NAME ${PROJECT_NAME} WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} COMMAND ${PROJECT_NAME} --gtest_output=${GTEST_OUTPUT})
    if (WIN32)
        set_tests_properties(${PROJECT_NAME} PROPERTIES ENVIRONMENT "PATH=${PIPER_QT_INSTALL_PREFIX}/bin\;$ENV{PATH}")
    endif()
endif()

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(WIN32)    
    foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
        set (PATH_WINDOWS $ENV{PATH})
        STRING(REPLACE ";" "\\;" PATH_WINDOWS "${PATH_WINDOWS}")
        set (PATH_WINDOWS "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CONFIGURATION}\;${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$${PROJECT_NAME}/\;${XMLLINT_DIR}\;${Mesquite_BINARY_DIR}\;${Boost_LIBRARY_DIRS}\;${VTK_INSTALL_PREFIX}/bin\;${_qt5Core_install_prefix}/bin\;${PATH_WINDOWS}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
        set_tests_properties(${PROJECT_NAME}_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${PATH_WINDOWS}")
    endforeach()
    
    IF(MSVC_IDE)
        SET(USERFILE_ENVIRONMENT "PATH=${PATH_WINDOWS}/;
		QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
		QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
		QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms
		QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
		SOFA_ROOT=${SOFA_ROOT}
		PYTHONPATH=${PIPER_PACKAGE_DIR}/Python27/
		PYTHONHOME=${PIPER_PACKAGE_DIR}/Python27/
		PYTHONUSERBASE=${PIPER_PACKAGE_DIR}/Python27/")
        
        SET(USERFILE_WORKINGDIR " ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} ")

        # Configure the template file
        SET(USER_FILE ${PROJECT_NAME}.vcxproj.user)
        SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
        CONFIGURE_FILE(${PIPER_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
    ENDIF(MSVC_IDE)
    
ENDIF(WIN32)


