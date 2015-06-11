#include <iostream>

#include <boost/filesystem.hpp>

#include "version.h"
#include "hbm/Metadata.h"

#include "gtest/gtest.h"

using namespace piper::hbm;

//class Metadata_test : public ::testing::Test {
//
//protected:
//
//    virtual void SetUp() {
//        metadata.read("data/model_01.xml");
//    }
//
//    void checkSource() {
//        EXPECT_TRUE(boost::filesystem::equivalent("data/model_01.dyn", metadata.sourcePath()));
//        EXPECT_TRUE(boost::filesystem::equivalent("data/Parsingrules_LSDyna_Fixed.xml", metadata.rulePath()));
//        EXPECT_EQ(piper::hbm::FE_FORMAT::LS_DYNA, metadata.sourceFormat());
//    }
//
//    void checkEntity() {
//        EXPECT_EQ(4, metadata.entities().size());
//        EXPECT_EQ(metadata.entities().end(), metadata.entities().find("Test_entity_does_not_exist"));
//        EXPECT_NE(metadata.entities().end(), metadata.entities().find("Entity_4_Auto"));
//        Entity const& Entity_4_Auto = metadata.entities().find("Entity_4_Auto")->second;
//		EXPECT_TRUE(Entity_4_Auto.groupNode.empty());
//        EXPECT_EQ(1, Entity_4_Auto.groupElement1D.size());
//        EXPECT_NE(Entity_4_Auto.groupElement1D.end(), Entity_4_Auto.groupElement1D.find(3));
//        EXPECT_EQ(1, Entity_4_Auto.groupElement2D.size());
//        EXPECT_NE(Entity_4_Auto.groupElement2D.end(), Entity_4_Auto.groupElement2D.find(2));
//        EXPECT_EQ(1, Entity_4_Auto.groupElement3D.size());
//        EXPECT_NE(Entity_4_Auto.groupElement3D.end(), Entity_4_Auto.groupElement3D.find(1));
//        EXPECT_TRUE(Entity_4_Auto.groupGroup.empty());
//	}
//
//	void checkLandmark() {
//		EXPECT_EQ(2, metadata.landmarks().size());
//		EXPECT_NE(metadata.landmarks().end(), metadata.landmarks().find("Landmark_1"));
//		EXPECT_EQ(metadata.landmark("Landmark_1").getLandmarkType(),Landmark::LandmarkType::LANDMARK_POINT);
//		EXPECT_EQ(10,*metadata.landmark("Landmark_1").getGroupNodeId().begin());
//		EXPECT_NE(metadata.landmarks().end(), metadata.landmarks().find("Landmark_2"));
//		EXPECT_EQ(metadata.landmark("Landmark_2").getLandmarkType(),Landmark::LandmarkType::LANDMARK_SPHERE);
//		EXPECT_EQ(11,*metadata.landmark("Landmark_2").getGroupNodeId().begin());
//	}
//
//	void checkJoint() {
//		EXPECT_EQ(3, metadata.joints().size());
//		EXPECT_NE(metadata.joints().end(), metadata.joints().find("Joint_1"));
//		EXPECT_EQ("Entity_1", metadata.joint("Joint_1").getEntity1());
//		EXPECT_EQ("Entity_2", metadata.joint("Joint_1").getEntity2());
//		EXPECT_EQ(1, metadata.joint("Joint_1").getEntity1FrameId());
//		EXPECT_EQ(1, metadata.joint("Joint_1").getEntity2FrameId());
//		EXPECT_NE(metadata.joints().end(), metadata.joints().find("Joint_2"));
//		EXPECT_EQ("Entity_1", metadata.joint("Joint_2").getEntity1());
//		EXPECT_EQ("Entity_5_Auto", metadata.joint("Joint_2").getEntity2());
//		EXPECT_EQ(0, metadata.joint("Joint_2").getEntity1FrameId());
//		EXPECT_EQ(0, metadata.joint("Joint_2").getEntity2FrameId());
//		EXPECT_NE(metadata.joints().end(), metadata.joints().find("Joint_3_generalized_spring"));
//		EXPECT_EQ("Entity_1", metadata.joint("Joint_3_generalized_spring").getEntity1());
//		EXPECT_EQ("Entity_5_Auto", metadata.joint("Joint_3_generalized_spring").getEntity2());
//		EXPECT_EQ(3, metadata.joint("Joint_3_generalized_spring").getEntity1FrameId());
//		EXPECT_EQ(3, metadata.joint("Joint_3_generalized_spring").getEntity2FrameId());
//	}
//
//	Metadata metadata;
//
//};
//
//TEST_F(Metadata_test, version) {
//    EXPECT_EQ(0, metadata.versionMajor());
//    EXPECT_EQ(1, metadata.versionMinor());
//    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
//    tmp /= "piper_hbm_test_metadata_version.xml";
//    metadata.write(tmp.string());
//
//    Metadata mRead;
//    mRead.read(tmp.string());
//    EXPECT_EQ(PIPER_VERSION_MAJOR, mRead.versionMajor());
//    EXPECT_EQ(PIPER_VERSION_MINOR, mRead.versionMinor());
//}
//
//TEST_F(Metadata_test, source) {
//    checkSource();
//}
//
//TEST_F(Metadata_test, entity) {
//    checkEntity();
//    Entity newEntity("Test_entity_123");
//    newEntity.groupElement1D.insert(123);
//    EXPECT_TRUE(metadata.addEntity(newEntity));
//    Metadata::EntityCont::const_iterator it = metadata.entities().find("Test_entity_123");
//    ASSERT_TRUE(it!=metadata.entities().end());
//    EXPECT_EQ(1, it->second.groupElement1D.count(123));
//}
//
//TEST_F(Metadata_test, landmarks) {
//    checkLandmark();
//	SId sid;
//	sid.insert( 10);
//	Landmark newLandmark("added_landmark",Landmark::LandmarkType::LANDMARK_POINT,sid);
//	EXPECT_TRUE(metadata.addLandmark(newLandmark));
//    Metadata::LandmarkCont::const_iterator it = metadata.landmarks().find("added_landmark");
//    ASSERT_TRUE(it!=metadata.landmarks().end());
//	EXPECT_EQ(10,*metadata.landmark("added_landmark").getGroupNodeId().begin());
//}
//
//TEST_F(Metadata_test, joints) {
//	checkJoint();
//}
//
//
//TEST_F(Metadata_test, write) {
//    // write current model to tmp
//    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
//    tmp /= "piper_hbm_test_metadata.xml";
//    metadata.write(tmp.string());
//
//    // read it
//    metadata.clear();
//    metadata.read(tmp.string());
//    checkSource();
//    checkEntity();
//	checkLandmark();
//	checkJoint();
//}
