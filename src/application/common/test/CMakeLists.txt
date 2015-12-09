
set(SOURCE_FILES
#    Context_test.cpp
    ModuleParameter_test.cpp
)

add_executable(test_common ${SOURCE_FILES})
target_link_libraries(test_common Qt5::Core pipercommon gtest_main)

add_test(NAME test_common WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_common --gtest_output=${GTEST_OUTPUT})
