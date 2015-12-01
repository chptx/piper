#include "gtest/gtest.h"
#include "common/Context.h"

#include <QCoreApplication>

namespace piper {

TEST(common_test, read) {
    Context::instance().readProject("data/project_01.ppj");
    EXPECT_TRUE(Context::instance().model().metadata().hasEntity("Entity_1"));
    EXPECT_EQ(36, Context::instance().model().fem().getNbNode());
    EXPECT_EQ(0, Context::instance().target().anthropometricLength.size());
    EXPECT_EQ(1, Context::instance().target().frameToFrame.size());
}

}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
