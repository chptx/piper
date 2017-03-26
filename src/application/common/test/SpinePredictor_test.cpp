#include <QFileInfo>
#include <QFile>

#include "gtest/gtest.h"

#include "common/helper.h"
#include "common/OctaveProcess.h"
#include "common/SpinePredictor.h"

using namespace piper;

TEST(SpinePredictor_test, compute) {
    OctaveProcess op;
    SpinePredictor predictor;

    QString tmpDir = QString::fromStdString(piper::tempDirectoryPath("test_SpinePredictor", true));
    ASSERT_TRUE( QFile::copy("CS.dat", tmpDir+"/input_CS.dat") );
    ASSERT_TRUE( QFile::copy("dummy_gravity.dat", tmpDir+"/gravity.dat") );

    ASSERT_NO_THROW( predictor.compute(&op,
                                       tmpDir+"/input_CS.dat",
                                       tmpDir+"/gravity.dat",
                                       3, // seated erect
                                       5, // forward flexed
                                       0.5,
                                       15.,
                                       -6.,
                                       tmpDir+"/",
                                       false) );
    EXPECT_TRUE( QFileInfo::exists(tmpDir+"/CS.dat") );
    EXPECT_TRUE( QFileInfo::exists(tmpDir+"/splinePoints.dat") );
}
