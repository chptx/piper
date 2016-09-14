
set(SOURCE_FILES
    test.cpp
)

add_executable(test_units ${SOURCE_FILES})
target_link_libraries(test_units units gtest_main)

add_test(NAME test_units COMMAND test_units --gtest_output=${GTEST_OUTPUT})

# if(MSVC)
# foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
#     add_test(NAME test_anatomyDB_${CONFIGURATION} WORKING_DIRECTORY ${piper-app_BINARY_DIR} COMMAND test_anatomyDB --gtest_output=${GTEST_OUTPUT} CONFIGURATIONS ${CONFIGURATION})
# endforeach()
# else()
#     add_test(NAME test_anatomyDB WORKING_DIRECTORY ${piper-app_BINARY_DIR} COMMAND test_anatomyDB --gtest_output=${GTEST_OUTPUT})
# endif()
# 
# #setting MSVC project properties for Environment variable (to ease setting project debugging environment)
# IF(MSVC_IDE)
#         SET(USERFILE_ENVIRONMENT "PATH=%PATH%;${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_ROOT}/bin/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${anatomyDB_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};
# QML_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
# QML2_IMPORT_PATH=${_qt5Core_install_prefix}/qml/
# QT_QPA_PLATFORM_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/platforms 
# QT_PLUGIN_PATH=${_qt5Core_install_prefix}/plugins/")
# 
# 	SET(USERFILE_WORKINGDIR "${piper-app_BINARY_DIR}")
#     # Configure the template file
#     SET(USER_FILE test_anatomyDB.vcxproj.user)
#     SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
#     CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
# ENDIF(MSVC_IDE)
# 
# IF(WIN32)
# 	  set (NEWPATH $ENV{PATH})
# 	  STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
#       foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
#         set (NEWPATH "${SOFA_ROOT}/bin/\;${tinyxml2_BINARY_DIR}/${CONFIGURATION}/\;${anatomyDB_BINARY_DIR}/${CONFIGURATION}/\;${piper-common_BINARY_DIR}/${CONFIGURATION}/\;${Boost_LIBRARY_DIRS}\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
#         set_tests_properties(test_anatomyDB_${CONFIGURATION} PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
#       endforeach()
# ENDIF(WIN32)
