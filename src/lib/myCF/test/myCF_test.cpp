#include "gtest/gtest.h"

#include "myCF.h"

using namespace mycf;

TEST(myCF_test, init)
{
    EXPECT_TRUE(mycf::init());
}
