if(MSVC)
    find_package(Boost COMPONENTS system filesystem REQUIRED)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS})
    endif()
endif()

set(SOURCE_FILES
    Metadata_test.cpp
    HumanBodyModel_test.cpp
)

if (MSVC AND MSVC_VERSION EQUAL 1700)
	add_definitions(/D _VARIADIC_MAX=10)
	option(gtest_force_shared_crt "Use shared (DLL) run-time lib even when Google Test is built as static lib." ON)
endif()



IF(MSVC)
	  set (NEWPATH $ENV{PATH})
	  STRING(REPLACE ";" "\\;" NEWPATH "${NEWPATH}")
	  set (NEWPATH "${Boost_LIBRARY_DIRS}\;${NEWPATH}") #escape semicolon in the string, otherwise only the first path from the semicolon separated list would be taken into account
	  set_tests_properties(test_hbm PROPERTIES ENVIRONMENT  "PATH=${NEWPATH}")
ENDIF(MSVC)
