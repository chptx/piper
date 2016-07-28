#include "gtest/gtest.h"
#include "common/OctaveProcess.h"

using namespace piper;

TEST(OctaveProcess_test, canBeStarted) {
    OctaveProcess op;
    EXPECT_TRUE(op.canBeStarted());
}

TEST(OctaveProcess_test, helloWorld) {
    OctaveProcess op;
    EXPECT_FALSE(op.setInput("script_does_not_exists.m", QStringList()));
    ASSERT_TRUE(op.setInput("test_octave_script_01.m", QStringList()));
    EXPECT_NO_THROW(op.executeScript());
}

