if(MSVC)
    find_package(Boost COMPONENTS system filesystem REQUIRED)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS})
    endif()
endif()

set(SOURCE_FILES
	kriging_test.cpp
)

if (MSVC AND MSVC_VERSION EQUAL 1700)
	add_definitions(/D _VARIADIC_MAX=10)
endif()

add_executable(test_kriging ${SOURCE_FILES})
target_link_libraries(test_kriging hbm KrigingDeformation gtest_main)

add_test(NAME test_kriging WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_kriging)

IF(MSVC)
	  set (NEWPATH $ENV{PATH})
	  STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
	  set (NEWPATH "${Boost_LIBRARY_DIRS}\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
	  set_tests_properties(test_kriging PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
ENDIF(MSVC)
