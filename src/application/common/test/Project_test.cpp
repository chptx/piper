#include "gtest/gtest.h"
#include "common/Project.h"
#include "common/logging.h"

#include <boost/filesystem.hpp>

#include <QCoreApplication>

using namespace piper;

class Project_test : public ::testing::Test {

protected:

    virtual void SetUp() {
        project.read("model_01.ppj");
    }

    void checkProject() {
        EXPECT_TRUE(project.model().metadata().hasEntity("Entity_1"));
        EXPECT_EQ(36, project.model().fem().getNbNode());
        EXPECT_EQ(0, project.target().anthropometricLength.size());
        EXPECT_EQ(1, project.target().frameToFrame.size());
        EXPECT_EQ(2, project.bodysectionpersonalizer().getListBodySection().size());
        EXPECT_EQ(2, project.bodysectionpersonalizer().getListBodySectionDimension().size());
    }

    Project project;

};

TEST_F(Project_test, read) {
   checkProject();
}

TEST_F(Project_test, write) {
    // write current model to tmp
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_common_test_project.ppj";
    project.write(tmp.string());

    // read it
    project.clear();
    project.read(tmp.string());
    checkProject();
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
