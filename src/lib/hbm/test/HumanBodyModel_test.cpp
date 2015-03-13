//#include "hbm/HumanBodyModel.h"
//
//#include <boost/filesystem.hpp>
//
//#include "gtest/gtest.h"
//
//using namespace piper::hbm;
//
//class HumanBodyModel_test : public ::testing::Test {
//
//protected:
//
//    virtual void SetUp() {
//    }
//};
//
//TEST(read, HumanBodyModel_test) {
//    HumanBodyModel hbm;
//    hbm.read("data/model_01.xml");
//    EXPECT_EQ(21, hbm.fem().getNbNode());
//    EXPECT_EQ(1, hbm.metadata().entities().size());
//}
//TEST(doubleread, HumanBodyModel_test) {
//    HumanBodyModel hbm;
//    hbm.read("data/model_01.xml");
//    EXPECT_EQ(21, hbm.fem().getNbNode());
//    EXPECT_EQ(1, hbm.metadata().entities().size());
//    hbm.read("data/model_01.xml");
//    EXPECT_EQ(21, hbm.fem().getNbNode());
//    EXPECT_EQ(1, hbm.metadata().entities().size());
//}
//
//TEST(setSource, HumanBodyModel_test) {
//    HumanBodyModel hbm;
//    hbm.setSource(FE_FORMAT::LS_DYNA, "data/model_01.dyn");
//    EXPECT_EQ(29, hbm.fem().getNbNode());
//    EXPECT_EQ(0, hbm.metadata().entities().size());
//}
//
//TEST(new_model_parse, HumanBodyModel_test) {
//    std::string sourceModelFile="data/model_01.dyn";
//	std::string ruleFile="data/Parsingrules_LSDyna_Fixed.xml";
//    HumanBodyModel hbm(ruleFile, sourceModelFile);
//	EXPECT_EQ(32, hbm.fem().getNbNode());
//	// entities
//	EXPECT_EQ(5, hbm.metadata().entities().size());
//	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement1D.size());
//	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement2D.size());
//	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement3D.size());
//	EXPECT_EQ(0, hbm.metadata().entity("Entity_4_Auto").groupNode.size());
//	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupElement1D.size());
//	EXPECT_EQ(1, hbm.metadata().entity("Entity_2").groupElement2D.size());
//	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupElement3D.size());
//	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupNode.size());
//	//landmarks
//	EXPECT_EQ(2, hbm.metadata().landmarks().size());
//	EXPECT_TRUE( hbm.metadata().hasLandmark("Landmark_1"));
//	EXPECT_TRUE( hbm.metadata().landmark("Landmark_1").getLandmarkType()==Landmark::LandmarkType::LANDMARK_POINT);
//	EXPECT_TRUE( hbm.metadata().hasLandmark("Landmark_2"));
//	EXPECT_TRUE( hbm.metadata().landmark("Landmark_2").getLandmarkType()==Landmark::LandmarkType::LANDMARK_SPHERE);
//}
//
//
//TEST(write, HumanBodyModel_test) {
//    HumanBodyModel hbm01("data/model_01.xml");
//    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
//    tmp /= "piper_hbm_test_HumanBodyModel.xml";
//    hbm01.write(tmp.string());
//
//    HumanBodyModel hbm02(tmp.string());
//    EXPECT_EQ(21, hbm02.fem().getNbNode());
//    EXPECT_EQ(1, hbm02.metadata().entities().size());
//}
//
//// test to check that a newly created model from a vendor file is equivalent to its saved version in the piper format
//TEST(new_write_read, HumanBodyModel_test)
//{
//    HumanBodyModel hbm;
//    hbm.setSource(FE_FORMAT::LS_DYNA, "data/model_01.dyn");
//    // read ls-dyna
//    unsigned int nbNode = hbm.fem().getNbNode();
//    unsigned int nbElement1D = hbm.fem().getNbElement1D();
//    unsigned int nbElement2D = hbm.fem().getNbElement2D();
//    unsigned int nbElement3D = hbm.fem().getNbElement3D();
//    unsigned int nbGroupNode = hbm.fem().getNbGroupNode();
//    unsigned int nbGroupElement1D = hbm.fem().getNbGroupElements1D();
//    unsigned int nbGroupElement2D = hbm.fem().getNbGroupElements2D();
//    unsigned int nbGroupElement3D = hbm.fem().getNbGroupElements3D();
//    unsigned int nbGroupGroup = hbm.fem().getNbGroupGroups();
//
//    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
//    tmp /= "model_new_write_read.xml";
//    hbm.write(tmp.string());
//
//    HumanBodyModel hbm2;
//    hbm2.read(tmp.string());
//    EXPECT_EQ(nbNode, hbm2.fem().getNbNode());
//    EXPECT_EQ(nbElement1D, hbm2.fem().getNbElement1D());
//    EXPECT_EQ(nbElement2D, hbm2.fem().getNbElement2D());
//    EXPECT_EQ(nbElement3D, hbm2.fem().getNbElement3D());
//    EXPECT_EQ(nbGroupNode, hbm2.fem().getNbGroupNode());
//    EXPECT_EQ(nbGroupElement1D, hbm2.fem().getNbGroupElements1D());
//    EXPECT_EQ(nbGroupElement2D, hbm2.fem().getNbGroupElements2D());
//    EXPECT_EQ(nbGroupElement3D, hbm2.fem().getNbGroupElements3D());
//    EXPECT_EQ(nbGroupGroup, hbm2.fem().getNbGroupGroups());
//}
