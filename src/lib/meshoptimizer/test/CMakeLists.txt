if(MSVC)
    find_package(Boost COMPONENTS system filesystem REQUIRED)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS})
    endif()
endif()

set(HEADER_FILES
	TestHelper.h
)

set(SOURCE_FILES
	meshQuality_test.cpp
	meshOptimizer_test.cpp
	meshOptimizerInterface_test
)

if (MSVC AND MSVC_VERSION EQUAL 1700)
	add_definitions(/D _VARIADIC_MAX=10)
	option(gtest_force_shared_crt "Use shared (DLL) run-time lib even when Google Test is built as static lib." ON)
endif()

add_executable(test_meshoptimizer ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(test_meshoptimizer meshoptimizer gtest_main anatomyDB KrigingDeformation)

if(MSVC_IDE)
foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
    add_test(NAME test_meshoptimizer_${CONFIGURATION} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_meshoptimizer CONFIGURATIONS ${CONFIGURATION})
endforeach()
else()
    add_test(NAME test_meshoptimizer WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_meshoptimizer --gtest_output=${GTEST_OUTPUT})
    file(COPY ${PIPER_DATA_PATH} DESTINATION .)
endif()

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC_IDE)
    SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${meshoptimizer_BINARY_DIR}/$(CONFIGURATION)/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${VTK_INSTALL_PREFIX}/bin;${Mesquite_BINARY_DIR}/;${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${SOFA_ROOT}/bin/;
	QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
	PYTHONPATH=${PYTHON_DIR}/
	PYTHONHOME=${PYTHON_DIR}/
	PYTHONUSERBASE=${PYTHON_DIR}/")

	SET(USERFILE_WORKINGDIR "${PIPER_DATA_PATH}")
    # Configure the template file
    SET(USER_FILE test_meshoptimizer.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC_IDE)

IF(WIN32)
      foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
	    set (NEWPATH $ENV{PATH})
	    STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
        set (NEWPATH "${meshoptimizer_BINARY_DIR}/${CONFIGURATION}/\;${tinyxml2_BINARY_DIR}/${CONFIGURATION}/\;${hbm_BINARY_DIR}/${CONFIGURATION}/\;${Boost_LIBRARY_DIR}\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
		set_tests_properties(test_meshoptimizer_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
      endforeach()
ENDIF(WIN32)
