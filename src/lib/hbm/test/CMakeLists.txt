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
	FEModel_test.cpp
    Metadata_test.cpp
    HumanBodyModel_test.cpp
	Environment_test.cpp
    target_test.cpp
    Environment_test.cpp
)
    
if(WIN32)
    ADD_DEFINITIONS(-DGTEST_LINKED_AS_SHARED_LIBRARY=1)
ENDIF(WIN32)
if (MSVC AND MSVC_VERSION EQUAL 1700)
	add_definitions(/D _VARIADIC_MAX=10)
	option(gtest_force_shared_crt "Use shared (DLL) run-time lib even when Google Test is built as static lib." ON)
endif()


add_executable(test_hbm ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(test_hbm ${Boost_LIBRARIES} hbm units gtest_main)

if(MSVC_IDE)
foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
    add_test(NAME test_hbm_${CONFIGURATION} WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_hbm CONFIGURATIONS ${CONFIGURATION})
endforeach()
else()
    add_test(NAME test_hbm WORKING_DIRECTORY ${PIPER_DATA_PATH} COMMAND test_hbm --gtest_output=${GTEST_OUTPUT})
    file(COPY ${PIPER_DATA_PATH} DESTINATION .)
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
    SET(USER_FILE test_hbm.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC_IDE)

IF(WIN32)
      foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
		set (NEWPATH $ENV{PATH})
	    STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
		set (NEWPATH "${anatomyDB_BINARY_DIR}/$(CONFIGURATION)/\;${tinyxml2_BINARY_DIR}/${CONFIGURATION}/\;${hbm_BINARY_DIR}/${CONFIGURATION}/\;${Boost_LIBRARY_DIR}\;${VTK_INSTALL_PREFIX}/bin\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
        set_tests_properties(test_hbm_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
      endforeach()
ENDIF(WIN32)
