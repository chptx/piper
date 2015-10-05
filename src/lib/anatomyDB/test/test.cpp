#include "gtest/gtest.h"

#include "anatomyDB/query.h"

using namespace piper;

TEST(AnatomyDB_test, init) {
    anatomydb::init("anatomyDB.sqlite");
}

TEST(AnatomyDB_test, isBone) {
    EXPECT_TRUE( anatomydb::isBone("Left_femur") );
    EXPECT_TRUE( anatomydb::isBone("Skull") );
    EXPECT_TRUE( anatomydb::isBone("Skeleton_of_rib_cage") );
    EXPECT_TRUE( anatomydb::isBone("Left_third_rib") );
    EXPECT_TRUE( anatomydb::isBone("Fifth_cervical_vertebra") );
    EXPECT_TRUE( anatomydb::isBone("C5") );
    EXPECT_FALSE( anatomydb::isBone("Skin") );
}

TEST(AnatomyDB_test, isLAndmark) {
    EXPECT_FALSE( anatomydb::isLandmark("Left_femur") );
    EXPECT_TRUE( anatomydb::isLandmark("Right_anterior_superior_iliac_spine") );
}

TEST(AnatomyDB_test, getLandmarkEntityList) {
    std::vector<std::string> entityList = anatomydb::getLandmarkEntityList("LMK_RASIS");
    EXPECT_EQ(2, entityList.size());
    EXPECT_EQ("Right_hip_bone", entityList[0]);
    EXPECT_EQ("Pelvic_skeleton", entityList[1]);
}
