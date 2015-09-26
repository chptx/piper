#include "hbm/HumanBodyModel.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;

class HumanBodyModel_test : public ::testing::Test {

protected:

	virtual void SetUp() {
	}
};

TEST(HumanBodyModel_test, read) {
	HumanBodyModel hbm;
	hbm.read("data/model_01.xml");
	EXPECT_EQ(36, hbm.fem().getNbNode());
	EXPECT_EQ(4, hbm.metadata().entities().size());
}
TEST(HumanBodyModel_test, doubleread) {
	HumanBodyModel hbm;
	hbm.read("data/model_01.xml");
	EXPECT_EQ(36, hbm.fem().getNbNode());
	EXPECT_EQ(4, hbm.metadata().entities().size());
	EXPECT_EQ(2, hbm.metadata().landmarks().size());
	EXPECT_EQ(3, hbm.metadata().joints().size());
	hbm.read("data/model_01.xml");
	EXPECT_EQ(36, hbm.fem().getNbNode());
	EXPECT_EQ(4, hbm.metadata().entities().size());
	EXPECT_EQ(2, hbm.metadata().landmarks().size());
	EXPECT_EQ(3, hbm.metadata().joints().size());
}

TEST(HumanBodyModel_test, setSource) {
	HumanBodyModel hbm;
    hbm.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml", "data/model_01_description_LSDyna.xml", "data/model_01.dyn", "mm");
	EXPECT_EQ(36, hbm.fem().getNbNode());
	EXPECT_EQ(4, hbm.metadata().entities().size());
	EXPECT_EQ(3, hbm.metadata().landmarks().size());
	EXPECT_EQ(3, hbm.metadata().joints().size());
}

TEST(HumanBodyModel_test, new_model_parse) {
	std::string sourceModelFile="data/model_01.dyn";
	std::string sourceModelDescrFile="data/model_01_description_LSDyna.xml";
	std::string ruleFile="../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml";
    HumanBodyModel hbm;
    hbm.setSource(ruleFile, sourceModelDescrFile, sourceModelFile, "mm");
	EXPECT_EQ(36, hbm.fem().getNbNode());
	// entities
	EXPECT_EQ(4, hbm.metadata().entities().size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement1D.size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement2D.size());
	EXPECT_EQ(1, hbm.metadata().entity("Entity_4_Auto").groupElement3D.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_4_Auto").groupNode.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupElement1D.size());
	EXPECT_EQ(2, hbm.metadata().entity("Entity_2").groupElement2D.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupElement3D.size());
	EXPECT_EQ(0, hbm.metadata().entity("Entity_2").groupNode.size());
	//landmarks
	EXPECT_EQ(3, hbm.metadata().landmarks().size());
	EXPECT_TRUE( hbm.metadata().hasLandmark("LandMark_1_point"));
	EXPECT_TRUE( hbm.metadata().landmark("LandMark_1_point").type()==Landmark::Type::POINT);
	EXPECT_TRUE( hbm.metadata().hasLandmark("LandMark_11_point"));
	EXPECT_TRUE( hbm.metadata().landmark("LandMark_11_point").type()==Landmark::Type::POINT);
	EXPECT_TRUE( hbm.metadata().hasLandmark("Landmark_2"));
	EXPECT_TRUE( hbm.metadata().landmark("Landmark_2").type()==Landmark::Type::SPHERE);
	//joint
	EXPECT_EQ(3, hbm.metadata().joints().size());
	EXPECT_TRUE( hbm.metadata().hasJoint("Joint_1"));
	std::array<bool,6> dof1=hbm.metadata().joint("Joint_1").getDof();
	std::array<bool,6> dof1_check={false,false,false,true,true,true};
	for (int n=0; n<6; n++) {
		EXPECT_TRUE(dof1.at(n)==dof1_check.at(n));
	}
	EXPECT_TRUE( hbm.metadata().hasJoint("Joint_2"));
	EXPECT_TRUE( hbm.metadata().hasJoint("Joint_3_generalized_spring"));
	Eigen::Quaternion<double> q = hbm.fem().getFrameOrientation( hbm.metadata().joint("Joint_3_generalized_spring").getEntity1FrameId());
    EXPECT_FLOAT_EQ(1.0, q.w());
    EXPECT_FLOAT_EQ(0.0, q.x());
    EXPECT_FLOAT_EQ(0.0, q.y());
    EXPECT_FLOAT_EQ(0.0, q.z());
	//contact
	EXPECT_EQ(2, hbm.metadata().contacts().size());
	EXPECT_TRUE( hbm.metadata().hasContact("contact_1"));
    EXPECT_EQ(EntityContact::Type::SLIDING, hbm.metadata().contact("contact_1").type());
    EXPECT_EQ("Entity_1", hbm.metadata().contact("contact_1").entity1());
    EXPECT_EQ("Entity_2", hbm.metadata().contact("contact_1").entity2());
    EXPECT_EQ(6, hbm.metadata().contact("contact_1").group1());
    EXPECT_EQ(14, hbm.metadata().contact("contact_1").group2());
	EXPECT_TRUE( hbm.metadata().contact("contact_1").keepThickness());
	EXPECT_TRUE( hbm.metadata().hasContact("contact_2"));
    EXPECT_EQ(EntityContact::Type::SLIDING, hbm.metadata().contact("contact_2").type());
    EXPECT_EQ("Entity_1", hbm.metadata().contact("contact_2").entity1());
    EXPECT_EQ("Entity_4_Auto", hbm.metadata().contact("contact_2").entity2());
    EXPECT_EQ(6, hbm.metadata().contact("contact_2").group1());
    EXPECT_EQ(7, hbm.metadata().contact("contact_2").group2());
	EXPECT_FALSE( hbm.metadata().contact("contact_2").keepThickness());
    EXPECT_FLOAT_EQ(0.5, hbm.metadata().contact("contact_2").thickness());

}


TEST(HumanBodyModel_test, write) {
	HumanBodyModel hbm01("data/model_01.xml");
	boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
	tmp /= "piper_hbm_test_HumanBodyModel.xml";
	hbm01.write(tmp.string());
	hbm01.clear();

	HumanBodyModel hbm02(tmp.string());
	EXPECT_EQ(36, hbm02.fem().getNbNode());
	EXPECT_EQ(4, hbm02.metadata().entities().size());
	EXPECT_EQ(2, hbm02.metadata().landmarks().size());
	EXPECT_EQ(3, hbm02.metadata().joints().size());
}

// test to check that a newly created model from a vendor file is equivalent to its saved version in the piper format
TEST(HumanBodyModel_test, new_write_read)
{
	HumanBodyModel hbm;
    hbm.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml", "data/model_01_description_LSDyna.xml", "data/model_01.dyn", "mm");

	//read ls-dyna
	unsigned int nbNode = hbm.fem().getNbNode();
	double coordX = hbm.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordX();
	double coordY = hbm.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordY();
	double coordZ = hbm.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordZ();
	unsigned int nbElement1D = hbm.fem().getNbElement1D();
	unsigned int nbElement2D = hbm.fem().getNbElement2D();
	unsigned int nbElement3D = hbm.fem().getNbElement3D();
	unsigned int nbGroupNode = hbm.fem().getNbGroupNode();
	unsigned int SizecontentGroupNode1 = hbm.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size();
	unsigned int SizecontentGroupNode2 = hbm.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1)))->size();
	unsigned int nbGroupElement1D = hbm.fem().getNbGroupElements1D();
	unsigned int SizecontentGroupE1d = hbm.fem().get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( detail::IdFormat("*SET_BEAM_TITLE",10)))->size();
	unsigned int nbGroupElement2D = hbm.fem().getNbGroupElements2D();
	unsigned int SizecontentGroupE2d = hbm.fem().get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( detail::IdFormat("*SET_SHELL_LIST_TITLE",11)))->size();
	unsigned int nbGroupElement3D = hbm.fem().getNbGroupElements3D();
	unsigned int SizecontentGroupE3d = hbm.fem().get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( detail::IdFormat("*SET_SOLID_TITLE",1)))->size();
	unsigned int nbGroupGroup = hbm.fem().getNbGroupGroups();
	unsigned int SizecontentGroupG = hbm.fem().get<GroupGroups>( GroupGroups::getIdfromIdFormat( detail::IdFormat("*SET_PART_LIST_TITLE",1)))->size();
	unsigned int SizeFrame = hbm.fem().getNbFrames();

	boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
	tmp /= "model_new_write_read.xml";
	hbm.write(tmp.string());
	hbm.clear();

	HumanBodyModel hbm2;
	hbm2.read(tmp.string());



	EXPECT_EQ(nbNode, hbm2.fem().getNbNode());
	EXPECT_TRUE(Node::isRegisteredIdFormat( detail::IdFormat("*NODE",7020563)));
	EXPECT_GE(1e-5,std::abs(hbm2.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordX() - coordX));
	EXPECT_GE(1e-5,std::abs(hbm2.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordY() - coordY));
	EXPECT_GE(1e-5,std::abs(hbm2.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordZ() - coordZ));
	EXPECT_EQ(nbElement1D, hbm2.fem().getNbElement1D());
	EXPECT_EQ(nbElement2D, hbm2.fem().getNbElement2D());
	EXPECT_EQ(nbElement3D, hbm2.fem().getNbElement3D());
	EXPECT_EQ(nbGroupNode, hbm2.fem().getNbGroupNode());
	EXPECT_EQ(SizecontentGroupNode1, hbm2.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size());
	EXPECT_EQ(SizecontentGroupNode2, hbm2.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1)))->size());
	EXPECT_EQ(nbGroupElement1D, hbm2.fem().getNbGroupElements1D());
	EXPECT_EQ(SizecontentGroupE1d, hbm2.fem().get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( detail::IdFormat("*SET_BEAM_TITLE",10)))->size());
	EXPECT_EQ(nbGroupElement2D, hbm2.fem().getNbGroupElements2D());
	EXPECT_EQ(SizecontentGroupE2d, hbm2.fem().get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( detail::IdFormat("*SET_SHELL_LIST_TITLE",11)))->size());
	EXPECT_EQ(nbGroupElement3D, hbm2.fem().getNbGroupElements3D());
	EXPECT_EQ(SizecontentGroupE3d, hbm2.fem().get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( detail::IdFormat("*SET_SOLID_TITLE",1)))->size());
	EXPECT_EQ(nbGroupGroup, hbm2.fem().getNbGroupGroups());
	EXPECT_EQ(SizecontentGroupG, hbm2.fem().get<GroupGroups>( GroupGroups::getIdfromIdFormat( detail::IdFormat("*SET_PART_LIST_TITLE",1)))->size());
	EXPECT_EQ(SizeFrame, hbm2.fem().getNbFrames());
}

TEST(getEntityEnvelop, HumanBodyModel_test) {
	HumanBodyModel hbm;
	hbm.read("data/model_01.xml");
	Entity const& entity = hbm.metadata().entity("Entity_4_Auto");

	std::vector<ElemDef> v3d, v2d;
	for (auto it = entity.groupElement3D.begin(); it != entity.groupElement3D.end(); ++it) {
		SId sid = hbm.fem().getGroupElements3D(*it).get();
		for(auto it=sid.begin(); it!=sid.end(); ++it) {
			v3d.push_back( hbm.fem().getElement3D(*it).get());	
		}
	}
	v2d = Element3D::extractElement2DfromElement3Ddefinition( v3d);
    std::vector<ElemDef> const& env2d = entity.getEnvelopElements(hbm.fem());
	EXPECT_EQ( 9, v2d.size());
	EXPECT_EQ( 13, env2d.size());
    EXPECT_EQ( 18, entity.getEnvelopNodes(hbm.fem()).size());
    EXPECT_EQ( 18, entity.getEnvelopNodesToIndexMap(hbm.fem()).size());
    EXPECT_EQ( 7, entity.getEnvelopNodesToIndexMap(hbm.fem()).at(15));
}

TEST(HumanBodyModel_test, updated_model)
{
	HumanBodyModel hbm;
    hbm.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml", "data/model_01_description_LSDyna.xml", "data/model_01.dyn", "mm");

	//read ls-dyna
	unsigned int nbNode = hbm.fem().getNbNode();
	double coordX = hbm.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordX();
	double coordY = hbm.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordY();
	double coordZ = hbm.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordZ();
	// check freenode used in frame

	//
	unsigned int nbElement1D = hbm.fem().getNbElement1D();
	unsigned int nbElement2D = hbm.fem().getNbElement2D();
	unsigned int nbElement3D = hbm.fem().getNbElement3D();
	unsigned int nbGroupNode = hbm.fem().getNbGroupNode();
	unsigned int SizecontentGroupNode1 = hbm.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size();
	unsigned int SizecontentGroupNode2 = hbm.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1)))->size();
	unsigned int nbGroupElement1D = hbm.fem().getNbGroupElements1D();
	unsigned int SizecontentGroupE1d = hbm.fem().get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( detail::IdFormat("*SET_BEAM_TITLE",10)))->size();
	unsigned int nbGroupElement2D = hbm.fem().getNbGroupElements2D();
	unsigned int SizecontentGroupE2d = hbm.fem().get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( detail::IdFormat("*SET_SHELL_LIST_TITLE",11)))->size();
	unsigned int nbGroupElement3D = hbm.fem().getNbGroupElements3D();
	unsigned int SizecontentGroupE3d = hbm.fem().get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( detail::IdFormat("*SET_SOLID_TITLE",1)))->size();
	unsigned int nbGroupGroup = hbm.fem().getNbGroupGroups();
	unsigned int SizecontentGroupG = hbm.fem().get<GroupGroups>( GroupGroups::getIdfromIdFormat( detail::IdFormat("*SET_PART_LIST_TITLE",1)))->size();
	unsigned int SizeFrame = hbm.fem().getNbFrames();

	boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
	hbm.exportModel(tmp.string());
	hbm.clear();

	HumanBodyModel hbm2;
	tmp /= "model_01.dyn";
	hbm2.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml", "data/model_01_description_LSDyna.xml", tmp.string(), "mm");



	EXPECT_EQ(nbNode, hbm2.fem().getNbNode());
	EXPECT_TRUE(Node::isRegisteredIdFormat( detail::IdFormat("*NODE",7020563)));
	EXPECT_GE(1e-5,std::abs(hbm2.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordX() - coordX));
	EXPECT_GE(1e-5,std::abs(hbm2.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordY() - coordY));
	EXPECT_GE(1e-5,std::abs(hbm2.fem().getNode( Node::getIdfromIdFormat( detail::IdFormat("*NODE",7020563))).getCoordZ() - coordZ));
	EXPECT_EQ(nbElement1D, hbm2.fem().getNbElement1D());
	EXPECT_EQ(nbElement2D, hbm2.fem().getNbElement2D());
	EXPECT_EQ(nbElement3D, hbm2.fem().getNbElement3D());
	EXPECT_EQ(nbGroupNode, hbm2.fem().getNbGroupNode());
	EXPECT_EQ(SizecontentGroupNode1, hbm2.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size());
	EXPECT_EQ(SizecontentGroupNode2, hbm2.fem().get<GroupNode>( GroupNode::getIdfromIdFormat( detail::IdFormat("*SET_NODE_LIST_TITLE",1)))->size());
	EXPECT_EQ(nbGroupElement1D, hbm2.fem().getNbGroupElements1D());
	EXPECT_EQ(SizecontentGroupE1d, hbm2.fem().get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( detail::IdFormat("*SET_BEAM_TITLE",10)))->size());
	EXPECT_EQ(nbGroupElement2D, hbm2.fem().getNbGroupElements2D());
	EXPECT_EQ(SizecontentGroupE2d, hbm2.fem().get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( detail::IdFormat("*SET_SHELL_LIST_TITLE",11)))->size());
	EXPECT_EQ(nbGroupElement3D, hbm2.fem().getNbGroupElements3D());
	EXPECT_EQ(SizecontentGroupE3d, hbm2.fem().get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( detail::IdFormat("*SET_SOLID_TITLE",1)))->size());
	EXPECT_EQ(nbGroupGroup, hbm2.fem().getNbGroupGroups());
	EXPECT_EQ(SizecontentGroupG, hbm2.fem().get<GroupGroups>( GroupGroups::getIdfromIdFormat( detail::IdFormat("*SET_PART_LIST_TITLE",1)))->size());
	EXPECT_EQ(SizeFrame, hbm2.fem().getNbFrames());
}