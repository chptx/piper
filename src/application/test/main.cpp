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

static std::string piperShareDir;

static std::list<std::string> selfTestFileList = {"selfTest_01.py"};
static std::list<std::string> integrationTestFileList = {"test_phys-defo.py"};

class BatchTest : public ::testing::TestWithParam<std::string> {
};

TEST_P(BatchTest, run) {
    QString scriptFile = QString::fromStdString(piperShareDir+"/test/"+GetParam());
    ASSERT_TRUE(QFileInfo::exists(scriptFile));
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
    piperShareDir = argv[1];

    ::testing::InitGoogleTest(&argc, argv);

    QCoreApplication app(argc, argv);
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    if (!env.contains("PIPER_MODEL_PATH")) {
        std::cerr << "ERROR: Missing PIPER_MODEL_PATH environment variable" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    // to access model files
    QDir::setCurrent(env.value("PIPER_MODEL_PATH"));
    pDebug() << "Current directory: " << QDir::currentPath();

    Py_SetProgramName(argv[0]);
    piper::LoggingParameter::instance().setVerboseLevel(piper::LoggingParameter::VerboseLevel::VERBOSE);
    piper::init();


    return RUN_ALL_TESTS();
}
