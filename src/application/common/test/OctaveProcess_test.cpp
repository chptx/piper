#include "gtest/gtest.h"

#include "common/helper.h"
#include "common/OctaveProcess.h"

#include <QFile>
#include <QTextStream>

using namespace piper;

TEST(OctaveProcess_test, canBeStarted) {
    OctaveProcess op;
    EXPECT_TRUE(op.canBeStarted());
}

TEST(OctaveProcess_test, helloWorld) {
    OctaveProcess op;
    EXPECT_THROW(op.setScriptPath("script_does_not_exists.m"), std::runtime_error);

    EXPECT_NO_THROW(op.setScriptPath("test/test_octave_script_01.m"));
    op.setScriptArguments(QStringList() << "dummy arg1" << "dummy arg2");
    EXPECT_NO_THROW(op.executeScript());

    std::cerr << op.readAllStandardOutput().toStdString() << std::endl;
    std::cerr << op.readAllStandardError().toStdString() << std::endl;
}

TEST(OctaveProcess_test, sum) {
    OctaveProcess op;
    QString outputFilePath = QString::fromStdString(piper::tempDirectoryPath("test_OctaveProcess", true)) + "/res.txt";
    EXPECT_NO_THROW(op.setScriptPath("test/test_octave_script_02.m"));
    op.setScriptArguments(QStringList() << outputFilePath << "2" << "3");
    EXPECT_NO_THROW(op.executeScript());

    std::cerr << op.readAllStandardOutput().toStdString() << std::endl;
    std::cerr << op.readAllStandardError().toStdString() << std::endl;

    QFile outputFile(outputFilePath);
    ASSERT_TRUE(outputFile.exists());
    ASSERT_TRUE(outputFile.open(QIODevice::ReadOnly | QIODevice::Text));
    int res;
    QTextStream(&outputFile) >> res;
    EXPECT_EQ(5, res);
}
