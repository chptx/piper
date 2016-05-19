#include <Python.h>

#include <cstdlib>
#include <iostream>
#include <string>
#include <list>

#include "gtest/gtest.h"

#include <QCoreApplication>
#include <QProcessEnvironment>
#include <QString>
#include <QFileInfo>
#include <QDir>

#include <common/init.h>
#include <common/logging.h>

using namespace piper;

static std::string piperTestDir = std::string(PIPER_SHARE_DIR)+"/test";

static std::list<std::string> selfTestFileList = {"selfTest_01.py"};
static std::list<std::string> integrationTestFileList = {"child_import_save_export.py"};

class BatchTest : public ::testing::TestWithParam<std::string> {
};

TEST_P(BatchTest, run) {
    pInfo() << piper::INFO << "Start batch test: " << GetParam();
    QString scriptFile = QString::fromStdString(piperTestDir+"/"+GetParam());
    ASSERT_TRUE(QFileInfo::exists(scriptFile)) << "scriptFile: " << scriptFile.toStdString();
    FILE *fp = fopen(scriptFile.toUtf8(), "r");
    EXPECT_EQ(0, PyRun_SimpleFileExFlags(fp, scriptFile.toUtf8(), true, nullptr));
}

INSTANTIATE_TEST_CASE_P( SelfTest,
                         BatchTest,
                         ::testing::ValuesIn(selfTestFileList) );

INSTANTIATE_TEST_CASE_P( IntegrationTest,
                         BatchTest,
                         ::testing::ValuesIn(integrationTestFileList) );

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    piper::LoggingParameter::instance().setVerboseLevel(piper::LoggingParameter::VerboseLevel::VERBOSE);
    Py_SetProgramName(argv[0]);
    piper::init();
    std::atexit(piper::cleanup);
    piper::sofaInit();

    QDir piperTestQDir(QString::fromStdString(piperTestDir));
    pDebug() << "Test script directory: " << piperTestQDir.canonicalPath();
    ::testing::InitGoogleTest(&argc, argv);

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    if (!env.contains("PIPER_MODEL_PATH")) {
        std::cerr << "ERROR: Missing PIPER_MODEL_PATH environment variable" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    // to access model files
    if (!QDir::setCurrent(env.value("PIPER_MODEL_PATH"))) {
        std::cerr << "ERROR: PIPER_MODEL_PATH: " << env.value("PIPER_MODEL_PATH").toStdString() << " does not exists" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    pDebug() << "Current directory: " << QDir::currentPath();

    return RUN_ALL_TESTS();
}

