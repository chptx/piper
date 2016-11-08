#include <QFileInfo>
#include <QFile>
#include <QDir>

#include "gtest/gtest.h"

#include "common/helper.h"
#include "common/OctaveProcess.h"
#include "common/KrigingTargetGenerator.h"

using namespace piper;

TEST(KrigingTarget_test, compute) {
    OctaveProcess op;
    EXPECT_TRUE(op.canBeStarted());

    KrigingTargetGenerator targetcreator;

    QString tmpDir = QString::fromStdString(piper::tempDirectoryPath("test_KrigingTarget", true));
    ASSERT_TRUE(QFile::copy("KrigingTarget_ControlPointData.txt", tmpDir + "/KrigingTarget_ControlPointData.txt"));
    //ASSERT_TRUE(QFile::copy("KrigingTarget_TestScript.m", tmpDir + "/KrigingTarget_TestScript.m"));


    QString nameSet = "KrigingTarget_ControlPointData";
    double Age = 6;
    double TargetAge = 3;
    QString ageUnit = "year";

    ASSERT_NO_THROW(targetcreator.compute(&op,
        "kriging/KrigingTarget_ExampleScript.m",
        nameSet,
        Age,
        TargetAge,
        ageUnit,
        tmpDir + "/KrigingTarget_ControlPointData.txt",
        tmpDir + "/KrigingTarget_ControlPointData_output.txt"));
    EXPECT_TRUE(QFileInfo::exists(tmpDir + "/KrigingTarget_ControlPointData_output.txt"));
}
