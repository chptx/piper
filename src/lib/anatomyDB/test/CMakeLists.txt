
set(SOURCE_FILES
    test.cpp
)

add_executable(test_anatomyDB ${SOURCE_FILES})
target_link_libraries(test_anatomyDB anatomyDB gtest_main)

add_test(NAME test_anatomyDB WORKING_DIRECTORY ${piper-app_BINARY_DIR} COMMAND test_hbm --gtest_output=${GTEST_OUTPUT})
