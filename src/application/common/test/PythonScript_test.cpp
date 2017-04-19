#include "gtest/gtest.h"

#include "common/PythonScript.h"

using namespace piper;

TEST(PythonScript_test, run_basic) {
    PythonScript script;
    script.run("PythonScript_01.py");
    EXPECT_TRUE(script.success());
}

TEST(PythonScript_test, run_hbm) {
    PythonScript script;
    script.run("PythonScript_02.py");
    EXPECT_TRUE(script.success());
}

TEST(PythonScript_test, run_scriptFileNotFound) {
    PythonScript script;
    EXPECT_THROW(script.run("file_not_found.py"), std::runtime_error);
    EXPECT_FALSE(script.success());
}

TEST(PythonScript_test, run_scriptInvalidSyntax) {
    PythonScript script;
    EXPECT_THROW(script.run("PythonScript_03.py"), std::runtime_error);
    EXPECT_FALSE(script.success());
}

TEST(PythonScript_test, run_scriptArguments) {
    PythonScript script;
    script.run("PythonScript_04.py", QStringList() << "1" << "2");
    EXPECT_TRUE(script.success());
}

TEST(PythonScript_test, description) {
    PythonScript script;
    script.setPath("PythonScript_01.py");
    EXPECT_EQ(" Trivial python test\n", script.description());
}
