if(MSVC)
    find_package(Boost COMPONENTS system filesystem REQUIRED)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS})
    endif()
endif()

set(HEADER_FILES
)

set(SOURCE_FILES
	meshQuality_test.cpp
)

if (MSVC AND MSVC_VERSION EQUAL 1700)
	add_definitions(/D _VARIADIC_MAX=10)
	option(gtest_force_shared_crt "Use shared (DLL) run-time lib even when Google Test is built as static lib." ON)
endif()

add_executable(test_meshoptimizer ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(test_meshoptimizer meshOptimizer gtest_main)

if(MSVC_IDE)
foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
    add_test(NAME test_meshoptimizer${CONFIGURATION} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_meshoptimizer CONFIGURATIONS ${CONFIGURATION})
endforeach()
else()
    add_test(NAME test_meshoptimizer WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_meshoptimizer --gtest_output=${GTEST_OUTPUT})
    file(COPY "data" DESTINATION .)
endif()
    
#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC_IDE)
        SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_EXTLIBS_LIB_DIR};${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${piper-common_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};
QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms 
QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/
PYTHONPATH=${PYTHON_DIR}/
PYTHONHOME=${PYTHON_DIR}/
PYTHONUSERBASE=${PYTHON_DIR}/")

	SET(USERFILE_WORKINGDIR "${CMAKE_CURRENT_SOURCE_DIR}")
    # Configure the template file
    SET(USER_FILE test_meshoptimizer.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC_IDE)

IF(WIN32)
	  set (NEWPATH $ENV{PATH})
	  STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
      foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
        set (NEWPATH "${tinyxml2_BINARY_DIR}/${CONFIGURATION}/\;${hbm_BINARY_DIR}/${CONFIGURATION}/\;${piper-common_BINARY_DIR}/${CONFIGURATION}/\;${Boost_LIBRARY_DIRS}\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
        set_tests_properties(test_meshoptimizer${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
      endforeach()
ENDIF(WIN32)
