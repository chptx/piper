set(SOURCE_FILES
    FEModel_test.cpp
    Metadata_test.cpp
)

add_executable(test_hbm ${SOURCE_FILES})
target_link_libraries(test_hbm hbm gtest_main)

add_test(NAME test_hbm WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMAND test_hbm)
