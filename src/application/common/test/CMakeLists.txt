
set(SOURCE_FILES
#    Context_test.cpp
    ModuleParameter_test.cpp
)

add_executable(test_common ${SOURCE_FILES})
target_link_libraries(test_common Qt5::Core pipercommon gtest_main)

if(MSVC_IDE)
foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
    add_test(NAME test_common_${CONFIGURATION} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_common CONFIGURATIONS ${CONFIGURATION})
endforeach()
else()
    add_test(NAME test_common WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_common --gtest_output=${GTEST_OUTPUT})
endif()

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC_IDE)
        SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${piper-common_BINARY_DIR}/$(CONFIGURATION)/;${SOFA_ROOT}/bin/;${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${Boost_LIBRARY_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${VTK_INSTALL_PREFIX}/bin/;${TETGEN_DIR};
QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
PYTHONPATH=${PYTHON_DIR}/
PYTHONHOME=${PYTHON_DIR}/
PYTHONUSERBASE=${PYTHON_DIR}/")

	SET(USERFILE_WORKINGDIR "${CMAKE_CURRENT_SOURCE_DIR}")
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