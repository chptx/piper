#include <Python.h>

#include <cstdlib>
#include <string>
#include <list>

#include "gtest/gtest.h"

#include <QCoreApplication>
#include <QString>
#include <QDir>

#include <common/init.h>
#include <common/logging.h>

static std::string piperShareDir;

static std::list<std::string> selfTestFileList = {"selfTest_01.py"};
static std::list<std::string> integrationTestFileList = {};

class BatchTest : public ::testing::TestWithParam<std::string> {
};

TEST_P(BatchTest, run) {
    QString scriptFile = QString::fromStdString(piperShareDir+"/test/"+GetParam());
    QDir::setCurrent(QFileInfo(scriptFile).absoluteDir().absolutePath());
    FILE *fp = fopen(GetParam().c_str(), "r");
    EXPECT_EQ(0, PyRun_SimpleFileExFlags(fp, GetParam().c_str(), true, nullptr));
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
    QDir::setCurrent(QString::fromStdString(piperShareDir+"/data"));

    Py_SetProgramName(argv[0]);
    piper::init();

    return RUN_ALL_TESTS();
}
