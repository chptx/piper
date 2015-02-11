if(MSVC)
    find_package(Boost COMPONENTS system filesystem REQUIRED)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS})
    endif()
endif()

set(SOURCE_FILES
    Metadata_test.cpp
)

if (MSVC AND MSVC_VERSION EQUAL 1700)
	add_definitions(/D _VARIADIC_MAX=10)
	option(gtest_force_shared_crt "Use shared (DLL) run-time lib even when Google Test is built as static lib." ON)
endif()

add_executable(test_hbm_metadata ${SOURCE_FILES})
target_link_libraries(test_hbm_metadata hbm gtest_main)


add_executable(test_hbm_fem FEModel_test.cpp)
target_link_libraries(test_hbm_fem hbm gtest_main)

add_test(NAME test_hbm_fem WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_hbm_fem)
add_test(NAME test_hbm_metadata WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_hbm_metadata)

IF(MSVC)
    set_tests_properties(test_hbm_fem PROPERTIES ENVIRONMENT  "PATH=$ENV{PATH};${Boost_LIBRARY_DIRS}")
	set_tests_properties(test_hbm_metadata PROPERTIES ENVIRONMENT  "PATH=$ENV{PATH};${Boost_LIBRARY_DIRS}")

ENDIF(MSVC)
