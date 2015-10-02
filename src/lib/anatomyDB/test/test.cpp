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
