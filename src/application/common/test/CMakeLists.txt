set(HEADER_FILES
)

set(SOURCE_FILES
    target_test.cpp
)

if (MSVC AND MSVC_VERSION EQUAL 1700)
    add_definitions(/D _VARIADIC_MAX=10)
    option(gtest_force_shared_crt "Use shared (DLL) run-time lib even when Google Test is built as static lib." ON)
endif()

add_executable(test_common ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(test_common pipercommon gtest_main)

if(MSVC_IDE)
    foreach(CONFIGURATION ${CMAKE_CONFIGURATION_TYPES})
        add_test(NAME test_hbm_${CONFIGURATION} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_hbm CONFIGURATIONS ${CONFIGURATION})
    endforeach()
else()
    add_test(NAME test_hbm WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_common --gtest_output=${GTEST_OUTPUT})
    file(COPY "data" DESTINATION .)
endif()
