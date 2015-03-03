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
	EXPECT_EQ(32, hbm.fem().getNbNode());
	// entities
	EXPECT_EQ(5, hbm.metadata().entities().size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement1D.size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement2D.size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement3D.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_4_Auto").groupNode.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupElement1D.size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_2").groupElement2D.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupElement3D.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupNode.size());
	//landmarks
	EXPECT_EQ(2, hbm.metadata().landmarks().size());
	EXPECT_TRUE( hbm.metadata().hasLandmark("Landmark_1"));
	EXPECT_TRUE( hbm.metadata().landmark("Landmark_1").getLandmarkType()==Landmark::LandmarkType::LANDMARK_POINT);
	EXPECT_TRUE( hbm.metadata().hasLandmark("Landmark_2"));
	EXPECT_TRUE( hbm.metadata().landmark("Landmark_2").getLandmarkType()==Landmark::LandmarkType::LANDMARK_SPHERE);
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
