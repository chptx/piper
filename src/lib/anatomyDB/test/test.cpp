#include "gtest/gtest.h"

#include "anatomyDB/query.h"

using namespace piper;

TEST(AnatomyDB_test, init) {
    anatomydb::init("anatomyDB.sqlite");
}

TEST(AnatomyDB_test, isBone) {
    EXPECT_TRUE( anatomydb::isBone("Left_femur"));
}
