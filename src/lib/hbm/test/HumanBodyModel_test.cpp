#include "hbm/HumanBodyModel.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;

class HumanBodyModel_test : public ::testing::Test {

protected:

    virtual void SetUp() {
    }
};

TEST(read, HumanBodyModel_test) {
    HumanBodyModel hbm;
    hbm.read("data/model_01.xml");
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(1, hbm.metadata().entities().size());
}
TEST(doubleread, HumanBodyModel_test) {
    HumanBodyModel hbm;
    hbm.read("data/model_01.xml");
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(1, hbm.metadata().entities().size());
    hbm.read("data/model_01.xml");
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(1, hbm.metadata().entities().size());
}

TEST(setSource, HumanBodyModel_test) {
    HumanBodyModel hbm;
    hbm.setSource(FE_FORMAT::LS_DYNA, "data/model_01.dyn");
    EXPECT_EQ(29, hbm.fem().getNbNode());
    EXPECT_EQ(0, hbm.metadata().entities().size());
}

TEST(new_model_parse, HumanBodyModel_test) {
    std::string sourceModelFile="data/model_01.dyn";
	std::string ruleFile="data/Parsingrules_LSDyna_Fixed.xml";
    HumanBodyModel hbm(ruleFile, sourceModelFile);
    EXPECT_EQ(29, hbm.fem().getNbNode());
    EXPECT_EQ(5, hbm.metadata().entities().size());
    GroupGroups gElem1D = hbm.fem().getGroups<GroupElements1D>(hbm.metadata().entity("Entity_4_Auto").groupElement1D);
    Elements1D elem1d = hbm.fem().getElements1D( &gElem1D);
    GroupGroups gElem2D = hbm.fem().getGroups<GroupElements2D>(hbm.metadata().entity("Entity_4_Auto").groupElement2D);
    Elements2D elem2d = hbm.fem().getElements2D( &gElem2D);
    GroupGroups gElem3D = hbm.fem().getGroups<GroupElements3D>(hbm.metadata().entity("Entity_4_Auto").groupElement3D);
    Elements3D elem3d = hbm.fem().getElements3D( &gElem3D);
	EXPECT_EQ(1, elem1d.getSize());
	EXPECT_EQ(4, elem2d.getSize());
	EXPECT_EQ(2, elem3d.getSize());
	gElem1D = hbm.fem().getGroups<GroupElements1D>(hbm.metadata().entity("Entity_2").groupElement1D);
    elem1d = hbm.fem().getElements1D( &gElem1D);
    gElem2D = hbm.fem().getGroups<GroupElements2D>(hbm.metadata().entity("Entity_2").groupElement2D);
    elem2d = hbm.fem().getElements2D( &gElem2D);
    gElem3D = hbm.fem().getGroups<GroupElements3D>(hbm.metadata().entity("Entity_2").groupElement3D);
    elem3d = hbm.fem().getElements3D( &gElem3D);
	EXPECT_EQ(0, elem1d.getSize());
	EXPECT_EQ(3, elem2d.getSize());
	EXPECT_EQ(0, elem3d.getSize());
}


TEST(write, HumanBodyModel_test) {
    HumanBodyModel hbm01("data/model_01.xml");
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_HumanBodyModel.xml";
    hbm01.write(tmp.string());

    HumanBodyModel hbm02(tmp.string());
    EXPECT_EQ(21, hbm02.fem().getNbNode());
    EXPECT_EQ(1, hbm02.metadata().entities().size());
}
