//#include "hbm/FEModel.h"
//#include "hbm/ParserModelFile.h"
//
//#include <vector>
//
//#include <boost/filesystem.hpp>
//
//#include "gtest/gtest.h"
//
//#include "TestHelper.h"
//
//using namespace piper::hbm;
//
//
//
//class FEModel_test : public ::testing::TestWithParam<const char*> {
//
//protected:
//
//	virtual void SetUp() {
//
//		if (strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_fixed", 12)==0) {
//			modelfile="data/model_01.dyn";
//			rulefile = "data/Formatrules_LSDyna_Fixed.xml";
//			modeldescrfile = "data/model_01_description_LSDyna.xml";
//			//Node
//			kwnode = "*NODE";
//			nbnode=36;
//			kwe3d.push_back("*ELEMENT_SOLID");
//			kwe2d.push_back("*ELEMENT_SHELL");
//			kwe2d.push_back("*ELEMENT_SHELL_THICKNESS");
//			kwe1d.push_back("*ELEMENT_BEAM");
//			kwe1d.push_back("*ELEMENT_DISCRETE");
//			kwgn.push_back("*SET_NODE_LIST_TITLE");
//			nbgn=4;
//			kwge1d.push_back("*SET_BEAM_TITLE");
//			nbg1d=4;
//			kwge2d.push_back("*SET_SHELL_LIST_TITLE");
//			nbg2d=3;
//			kwge3d.push_back("*SET_SOLID_TITLE");
//			nbg3d=3;
//			kwgg.push_back("*SET_PART_LIST_TITLE");
//			nbgg=3;
//			// nb frame
//			nbfr=3;
//			kwframe.push_back("*DEFINE_COORDINATE_NODES_TITLE");
//		}
//		else if (strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_separator", 16)==0) {
//			modelfile="data/model_01_separator.dyn";
//			rulefile = "data/Formatrules_LSDyna_Separator.xml";
//			modeldescrfile = "data/model_01_description_LSDyna.xml";
//			//Node
//			kwnode = "*NODE";
//			nbnode=36;
//			kwe3d.push_back("*ELEMENT_SOLID");
//			kwe2d.push_back("*ELEMENT_SHELL");
//			kwe2d.push_back("*ELEMENT_SHELL_THICKNESS");
//			kwe1d.push_back("*ELEMENT_BEAM");
//			kwe1d.push_back("*ELEMENT_DISCRETE");
//			kwgn.push_back("*SET_NODE_LIST_TITLE");
//			nbgn=4;
//			kwge1d.push_back("*SET_BEAM_TITLE");
//			nbg1d=4;
//			kwge2d.push_back("*SET_SHELL_LIST_TITLE");
//			nbg2d=3;
//			kwge3d.push_back("*SET_SOLID_TITLE");
//			nbg3d=3;
//			kwgg.push_back("*SET_PART_LIST_TITLE");
//			nbgg=3;
//			// nb frame
//			nbfr=3;
//			kwframe.push_back("*DEFINE_COORDINATE_NODES_TITLE");
//		}
//		else if (strncmp(TestWithParam<const char*>::GetParam(), "Pamcrash", 8)==0) {
//			modelfile="data/model_01.pc";
//			rulefile = "data/Formatrules_PamCrash.xml";
//			modeldescrfile = "data/model_01_description_PamCrash.xml";
//			//Node
//			kwnode = "NODE";
//			nbnode=35;
//			kwe3d.push_back("SOLID");
//			kwe2d.push_back("SHELL");
//			kwe1d.push_back("BEAM");
//			kwe1d.push_back("SPRING");
//			kwgn.push_back("GROUP");
//			nbgn=5;
//			kwge1d.push_back("GROUP");
//			nbg1d=4;
//			kwge2d.push_back("GROUP");
//			nbg2d=3;
//			kwge3d.push_back("GROUP");
//			nbg3d=3;
//			kwgg.push_back("GROUP");
//			nbgg=11;
//			// nb frame
//			nbfr=5;
//			kwframe.push_back("FRAME");
//		}	
//
//		//~FEModel_test() {
//		//	delete p;
//		//}
//
//		p = new parser::ParserModelFile( rulefile, modeldescrfile);
//		femodel.parse( p, modelfile, true);
//		// expected values
//		nodeid=7020563; //node FE id to test and cord
//		coordx= 3.84251;
//		coordy=-94.412003;
//		coordz=13.2169;
//		// nb element by type
//		nbe3d=3;
//		nbe2d=4;
//		nbe1d=3;
//		// e1d to test
//		e1did.push_back(7043463);
//		e1did.push_back(123);
//		Id tmp1[] = { 7513573, 17019074 };
//		elem1d.push_back( VId ( tmp1, tmp1+2 ));
//		Id tmp2[] = { 7048469, 17019074 };
//		elem1d.push_back( VId ( tmp2, tmp2+2 ));
//		//frame id to test
//		frameid.push_back(60010);
//	}
//
//
//	void checkNode() {
//		EXPECT_EQ(nbnode, femodel.getNbNode());
//		EXPECT_EQ(0, femodel.getNodes().listId()[0]);
//		EXPECT_TRUE( Node::checkMapSize());
//		EXPECT_EQ(femodel.getNbNode(), Node::getMapSize());
//		EXPECT_TRUE(Node::isRegisteredIdFormat( IdFormat(kwnode,nodeid)));
//		EXPECT_GE(1e-5,std::abs(femodel.get<Node>( Node::getIdfromIdFormat( IdFormat(kwnode,nodeid)))->getCoordX() - coordx));
//		EXPECT_GE(1e-5,std::abs(femodel.get<Node>( Node::getIdfromIdFormat( IdFormat(kwnode,nodeid)))->getCoordY() - coordy));
//		EXPECT_GE(1e-5,std::abs(femodel.get<Node>( Node::getIdfromIdFormat( IdFormat(kwnode,nodeid)))->getCoordZ() - coordz));
//	}
//
//	void checkElement() {
//		//e1d
//		EXPECT_EQ(nbe1d, femodel.getNbElement1D());
//		EXPECT_EQ(0, femodel.getElements1D().listId()[0]);
//		EXPECT_TRUE( Element1D::checkMapSize());
//		EXPECT_EQ(femodel.getNbElement1D(), Element1D::getMapSize());
//		for(size_t n=0; n<kwe1d.size(); n++) {
//			EXPECT_TRUE(Element1D::isRegisteredIdFormat( IdFormat(kwe1d[n],e1did[n])));
//			VId elem=femodel.get<Element1D>( Element1D::getIdfromIdFormat( IdFormat(kwe1d[n],e1did[n])))->get();
//			EXPECT_TRUE(elem1d[n].size() == elem.size());
//			VId elemcheck;
//			for(size_t nn=0; nn<elem1d[n].size(); nn++) {
//				elemcheck.push_back( Node::getIdfromIdFormat( IdFormat(kwnode,elem1d[n][nn])));
//			}
//			EXPECT_TRUE(VectorMatch(elemcheck, elem));
//		}
//		//e2d
//		EXPECT_EQ(nbe2d, femodel.getNbElement2D());
//		EXPECT_EQ(0, femodel.getElements2D().listId()[0]);
//		EXPECT_TRUE( Element2D::checkMapSize());
//		EXPECT_EQ(femodel.getNbElement2D(), Element2D::getMapSize());
//		// to complete
//		//e3d
//		EXPECT_EQ(nbe3d, femodel.getNbElement3D());
//		EXPECT_EQ(0, femodel.getElements3D().listId()[0]);
//		EXPECT_TRUE( Element3D::checkMapSize());
//		EXPECT_EQ(femodel.getNbElement3D(), Element3D::getMapSize());
//		//to complete
//	}
//
//	void checkGroup() {
//		EXPECT_EQ(nbgn, femodel.getNbGroupNode());
//		EXPECT_EQ(nbg1d, femodel.getNbGroupElements1D());
//		EXPECT_EQ(nbg2d, femodel.getNbGroupElements2D());
//		EXPECT_EQ(nbg3d, femodel.getNbGroupElements3D());
//		EXPECT_EQ(nbgg, femodel.getNbGroupGroups());
//		EXPECT_TRUE( GroupGroups::checkMapSize());
//		EXPECT_EQ(nbgn+nbg1d+nbg2d+nbg3d+nbgg, GroupGroups::getMapSize());
//		VId vid, vid_gn,vid_ge1d,vid_ge2d,vid_ge3d,vid_gg;
//		vid_gn=femodel.getGroupNodes().listId();
//		vid.insert(vid.end(), vid_gn.begin(), vid_gn.end());
//		vid_ge1d=femodel.getGroupElements1D().listId();
//		vid.insert(vid.end(), vid_ge1d.begin(), vid_ge1d.end());
//		vid_ge2d=femodel.getGroupElements2D().listId();
//		vid.insert(vid.end(), vid_ge2d.begin(), vid_ge2d.end());
//		vid_ge3d=femodel.getGroupElements3D().listId();
//		vid.insert(vid.end(), vid_ge3d.begin(), vid_ge3d.end());
//		vid_gg=femodel.getGroupGroups().listId();
//		vid.insert(vid.end(), vid_gg.begin(), vid_gg.end());
//		std::sort(vid.begin(), vid.end());  
//		EXPECT_EQ(nbgn+nbg1d+nbg2d+nbg3d+nbgg, vid.size());
//		EXPECT_EQ(0, vid[0]);
//		//
//		if ((strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_separator", 16)==0) || 
//			(strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_fixed", 12)==0)) {
//				EXPECT_EQ(8, femodel.get<GroupNode>( GroupNode::getIdfromIdFormat( IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size());
//				EXPECT_EQ(10, femodel.get<GroupNode>( GroupNode::getIdfromIdFormat( IdFormat("*SET_NODE_LIST_TITLE",1)))->size());
//				EXPECT_EQ(1, femodel.get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( IdFormat("*SET_BEAM_TITLE",10)))->size());
//				EXPECT_EQ(2, femodel.get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( IdFormat("*SET_SHELL_LIST_TITLE",11)))->size());
//				EXPECT_EQ(1, femodel.get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( IdFormat("*SET_SOLID_TITLE",1)))->size());
//				EXPECT_EQ(3, femodel.get<GroupGroups>( GroupGroups::getIdfromIdFormat( IdFormat("*SET_PART_LIST_TITLE",1)))->size());
//		}
//		else if (strncmp(TestWithParam<const char*>::GetParam(), "Pamcrash", 8)==0) {
//			EXPECT_EQ(1, femodel.get<GroupElements3D>( femodel.getGroupElements3D().listId()[0])->size());
//			EXPECT_EQ(2, femodel.get<GroupElements3D>( femodel.getGroupElements3D().listId()[1])->size());
//			EXPECT_EQ(4, femodel.get<GroupElements2D>( femodel.getGroupElements2D().listId()[0])->size());
//			EXPECT_EQ(3, femodel.get<GroupElements2D>( femodel.getGroupElements2D().listId()[1])->size());
//			EXPECT_EQ(1, femodel.get<GroupElements1D>( femodel.getGroupElements1D().listId()[0])->size());
//			EXPECT_EQ(1, femodel.get<GroupElements1D>( femodel.getGroupElements1D().listId()[1])->size());
//			EXPECT_EQ(2, femodel.get<GroupGroups>( femodel.getGroupGroups().listId()[0])->size());
//			EXPECT_EQ(3, femodel.get<GroupGroups>( femodel.getGroupGroups().listId()[1])->size());
//			EXPECT_EQ(9, femodel.get<GroupNode>( femodel.getGroupNodes().listId()[0])->size());
//			EXPECT_EQ(8, femodel.get<GroupNode>( femodel.getGroupNodes().listId()[3])->size());
//		}
//	}
//
//	void checkFrame()  {
//		EXPECT_EQ(nbfr, femodel.getNbFrames());
//		EXPECT_EQ(0, femodel.getFrames().listId()[0]);
//		EXPECT_TRUE( Frame::checkMapSize());
//		EXPECT_EQ(femodel.getNbFrames(), Frame::getMapSize());
//		EXPECT_TRUE(Frame::isRegisteredIdFormat( IdFormat(kwframe[0], frameid[0])));
//		Frame* fr=femodel.get<Frame>( Frame::getIdfromIdFormat( IdFormat(kwframe[0], frameid[0])));
//		EXPECT_EQ( Node::getIdfromIdFormat( IdFormat(kwnode, 6000011)), fr->getOriginId());
//		EXPECT_EQ(AxisName::X, fr->getFirstDirection());
//		EXPECT_EQ( Node::getIdfromIdFormat( IdFormat(kwnode, 6000013)), fr->getFirstDirectionId());
//		EXPECT_EQ( Node::getIdfromIdFormat( IdFormat(kwnode, 6000014)), fr->getPlaneId());
//		EXPECT_EQ(AxisName::Y, fr->getSecondDirection());
//	}
//
//	void checkParameter() {
//		EXPECT_EQ(0, femodel.getParameters().listId()[0]);
//		EXPECT_TRUE( FEModelParameter::checkMapSize());
//		EXPECT_EQ(femodel.getNbParameters(), FEModelParameter::getMapSize());
//		if ((TestWithParam<const char*>::GetParam()=="LSDyna_separator") | (TestWithParam<const char*>::GetParam()=="LSDyna_fixed")) {
//			EXPECT_EQ(6, femodel.getNbParameters());
//				EXPECT_EQ(0, femodel.getParameters().listId()[0]);
//				EXPECT_EQ(6, femodel.getNbParameters());
//			std::vector<double> values=femodel.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)))->get("Density");
//			EXPECT_EQ(1.1e-006, values[0] );
//				std::vector<double> valuesThick=femodel.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("*ELEMENT_SHELL_THICKNESS",7000410)))->get("Thickness");
//				EXPECT_EQ(0.674551, valuesThick[0] );
//				EXPECT_EQ(0.801332, valuesThick[1] );
//				EXPECT_EQ(0.716657, valuesThick[2] );
//				EXPECT_EQ(0.701641, valuesThick[3] );
//		}
//		else if (strncmp(TestWithParam<const char*>::GetParam(), "Pamcrash", 8)==0) {
//			EXPECT_EQ(0, femodel.getParameters().listId()[0]);
//			EXPECT_EQ(2, femodel.getNbParameters());
//			std::vector<double> values=femodel.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("MATER",101)))->get("Density");
//			EXPECT_EQ(7.85e-006, values[0] );
//			std::vector<double> valuesThick=femodel.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("PART",7000000)))->get("Thickness");
//			EXPECT_EQ(0.83, valuesThick[0] );
//		}
//	}
//
//	void checkJoint() {
//		EXPECT_EQ(0, femodel.getJoints().listId()[0]);
//		EXPECT_TRUE( FEModelParameter::checkMapSize());
//		EXPECT_EQ(femodel.getNbJoints(), FEModelParameter::getMapSize());
//		if ((strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_separator", 16)==0) || 
//			(strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_fixed", 12)==0)) {
//				EXPECT_EQ(3,femodel.getNbJoints());
//				EXPECT_EQ(JointType::SPHERICAL, femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_SPHERICAL_ID",5200001)))->getJointType());
//				std::array<bool,6> dof1=femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_SPHERICAL_ID",5200001)))->getDoF();
//				std::array<bool,6> dof1_check={false,false,false,true,true,true};
//				for (int n=0; n<6; n++) {
//					EXPECT_TRUE(dof1.at(n)==dof1_check.at(n));
//				}
//				EXPECT_EQ(JointType::REVOLUTE, femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_REVOLUTE_ID",1512030)))->getJointType());
//				std::array<bool,6> dof2=femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_REVOLUTE_ID",1512030)))->getDoF();
//				std::array<bool,6> dof2_check={false,false,false,true,false,false};
//				for (int n=0; n<6; n++) {
//					EXPECT_TRUE(dof2.at(n)==dof2_check.at(n));
//				}
//		}
//		else if (strncmp(TestWithParam<const char*>::GetParam(), "Pamcrash", 8)==0) {
//			EXPECT_EQ(2,femodel.getNbJoints());
//			EXPECT_EQ(JointType::SPHERICAL, femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("KJOIN",5200001)))->getJointType());
//			std::array<bool,6> dof1=femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("KJOIN",5200001)))->getDoF();
//			std::array<bool,6> dof1_check={false,false,false,true,true,true};
//			for (int n=0; n<6; n++) {
//				EXPECT_TRUE(dof1.at(n)==dof1_check.at(n));
//			}
//			EXPECT_EQ(JointType::REVOLUTE, femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("KJOIN",1512030)))->getJointType());
//			std::array<bool,6> dof2=femodel.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("KJOIN",1512030)))->getDoF();
//			std::array<bool,6> dof2_check={false,false,false,true,false,false};
//			for (int n=0; n<6; n++) {
//				EXPECT_TRUE(dof2.at(n)==dof2_check.at(n));
//			}
//		}
//	}
//
//	FEModel femodel;
//	parser::ParserModelFile* p;
//	std::string modelfile;
//	std::string rulefile;
//	std::string modeldescrfile;
//	std::string kwnode;
//	std::vector<std::string> kwe1d;
//	std::vector<std::string> kwe2d;
//	std::vector<std::string> kwe3d;
//	std::vector<std::string> kwgn, kwge3d, kwge2d, kwge1d, kwgg;
//	std::vector<std::string> kwframe;
//	unsigned int nbnode,nbe1d, nbe2d, nbe3d, nbgn, nbg1d, nbg2d, nbg3d, nbgg, nbfr;
//	Id nodeid;
//	VId e1did, e2did, e3did, frameid;
//	std::vector<VId> elem1d, elem2d, elem3d;
//	double coordx, coordy, coordz;
//};
//
//TEST_P(FEModel_test, parse)
//{
//	checkNode();
//	checkElement();
//	checkGroup();
//	checkFrame();
//	checkParameter();
//}
//
//TEST_P(FEModel_test, vtufile)
//{
//	boost::filesystem::path tmp01 = boost::filesystem::temp_directory_path();
//	tmp01 /= "model_01.vtu";
//	femodel.writeModel(tmp01.string());
//	femodel.readModel(tmp01.string());
//	EXPECT_EQ(nbnode, femodel.getNbNode());
//	EXPECT_EQ(nbe3d, femodel.getNbElement3D());
//	EXPECT_EQ(nbe2d, femodel.getNbElement2D());
//	EXPECT_EQ(nbe3d, femodel.getNbElement1D());
//}
//
//
//TEST_P(FEModel_test, updatemodel)
//{
//	Id id= Node::getIdfromIdFormat( IdFormat(kwnode,7020563)) ;
//	// modify one coordinate
//	double newx=10.0;
//	double newy=20.0;
//	double newz=30.0;
//	femodel.get<Node>( id)->setCoord( newx, newy, newz);
//
//	// modify parameter
//	std::vector<double> newValue1;
//	std::vector<double> newValue2;
//	std::vector<double> newValueThick;
//	if ((strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_separator", 16)==0) || 
//		(strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_fixed", 12)==0)) {
//			//modify parameter for material keyword
//			Id id= FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)) ;
//			newValue1.push_back( 10.0);
//			newValue2.push_back( 20.0);
//			femodel.get<FEModelParameter>( id)->setValue("Density",newValue1);
//			femodel.get<FEModelParameter>( id)->setValue("YoungModulus",newValue2);
//			//modify parameter for shell thickness
//			Id idThick= FEModelParameter::getIdfromIdFormat( IdFormat(IdFormat("*ELEMENT_SHELL_THICKNESS",7000410))) ;
//			newValueThick.push_back( 10.0);
//			newValueThick.push_back( 11.0);
//			newValueThick.push_back( 12.0);
//			newValueThick.push_back( 13.5);
//			femodel.get<FEModelParameter>( idThick)->setValue("Thickness",newValueThick);
//	}
//	else if (strncmp(TestWithParam<const char*>::GetParam(), "Pamcrash", 8)==0) {
//		//modify parameter for material keyword
//		Id id= FEModelParameter::getIdfromIdFormat( IdFormat("MATER",101)) ;
//		std::vector<double> tmpp=femodel.get<FEModelParameter>( id)->get("ModuleG");
//		newValue1.push_back( 10.0);
//		newValue2.push_back( 20.0);
//		femodel.get<FEModelParameter>( id)->setValue("Density",newValue1);
//		femodel.get<FEModelParameter>( id)->setValue("ModuleG",newValue2);
//		//modify parameter for shell thickness
//		Id idThick= FEModelParameter::getIdfromIdFormat( IdFormat("PART",7000000)) ;
//		newValueThick.push_back( 13.5);
//		femodel.get<FEModelParameter>( idThick)->setValue("Thickness",newValueThick);
//	}
//
//	// update model
//	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
//	boost::filesystem::path modelfilepath(modelfile);
//	//p->setTypeAction( parser::ActionType::UPDATE);
//	femodel.update( p, modelfile, updatefiles.string());
//
//	// reload to check
//	femodel.clear();
//	piper::hbm::FEModel mcheck;
//    std::string modelfileupdated = updatefiles.string() + "/" + modelfilepath.filename().string();
//	//p->setTypeAction( parser::ActionType::PARSE);
//	mcheck.parse( p, modelfileupdated, true);
//
//	//check new value for node coordinate
//	Id idcheck= Node::getIdfromIdFormat( IdFormat(kwnode,7020563)) ;
//	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordX() - 10.0));
//	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordY() - 20.0));
//	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordZ() - 30.0));
//
//	//check new value parameter
//	if ((strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_separator", 16)==0) || 
//		(strncmp(TestWithParam<const char*>::GetParam(), "LSDyna_fixed", 12)==0)) {
//			Id idcheck= FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)) ;
//			EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("Density")[0] - newValue1[0]));
//			EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("YoungModulus")[0] - newValue2[0]));
//			Id idThickcheck= FEModelParameter::getIdfromIdFormat( IdFormat(IdFormat("*ELEMENT_SHELL_THICKNESS",7000410))) ;
//			std::vector<double> checkvaluethick=mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness");
//			EXPECT_TRUE(VectorMatch(newValueThick, checkvaluethick));
//	}
//	else if (strncmp(TestWithParam<const char*>::GetParam(), "Pamcrash", 8)==0) {
//		Id idcheck= FEModelParameter::getIdfromIdFormat( IdFormat("MATER",101)) ;
//		std::vector<double> tmp=mcheck.get<FEModelParameter>( idcheck)->get("ModuleG");
//		EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("Density")[0] - newValue1[0]));
//		EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("ModuleG")[0] - newValue2[0]));
//		Id idThickcheck= FEModelParameter::getIdfromIdFormat( IdFormat("PART",7000000)) ;
//		std::vector<double> checkvaluethick=mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness");
//		EXPECT_TRUE(VectorMatch(newValueThick, checkvaluethick));
//	}
//
//
//}
//INSTANTIATE_TEST_CASE_P(InstantiationName,
//						FEModel_test,
//						::testing::Values("LSDyna_fixed", "LSDyna_separator","Pamcrash"));
//
//
//TEST(doubleRead, FEModel_test)
//{
//	FEModel model;
//	model.readModel("data/model_01.vtu");
//	EXPECT_EQ(36, model.getNbNode());
//	model.clear();
//	model.readModel("data/model_01.vtu");
//	EXPECT_EQ(36, model.getNbNode());
//}
//
//TEST(readWritePreserveModelIntegrity,FEModel_test)
//{
//	piper::hbm::FEModel modelRead;
//	std::string modelReadPath = "data/model_01b.vtu";
//
//	modelRead.readModel(modelReadPath);
//	EXPECT_EQ(21,modelRead.getNbNode());
//	EXPECT_EQ(2,modelRead.getNbElement3D());
//	EXPECT_EQ(4,modelRead.getNbElement2D());
//	EXPECT_EQ(1,modelRead.getNbElement1D());
//
//	piper::hbm::FEModel modelWrote;
//	boost::filesystem::path modelWrotePath = boost::filesystem::temp_directory_path();
//	modelWrotePath /= "model_01b_check.vtu";
//
//	modelRead.writeModel(modelWrotePath.string()); 
//
//	modelWrote.readModel(modelWrotePath.string());
//
//	EXPECT_EQ(21,modelWrote.getNbNode());
//	EXPECT_EQ(2,modelWrote.getNbElement3D());
//	EXPECT_EQ(4,modelWrote.getNbElement2D());
//	EXPECT_EQ(1,modelWrote.getNbElement1D());
//
//	double referenceNodeCoord[] = {4.101410e+02, -1.556230e+02, -1.151200e+02, 4.134390e+02, -1.552800e+02, -1.152620e+02, 4.108330e+02, -1.550700e+02, -1.136720e+02, 4.137080e+02, -1.547510e+02, -1.138630e+02, 4.123230e+02, -1.544230e+02, -1.130940e+02, 4.079580e+02, -1.536110e+02, -1.156160e+02, 4.105960e+02, -1.533350e+02, -1.158280e+02, 4.094850e+02, -1.527440e+02, -1.141590e+02, 4.118570e+02, -1.524400e+02, -1.140220e+02, 4.113460e+02, -1.521330e+02, -1.135080e+02, 4.101190e+02, -1.291080e+02, -1.184450e+02, 4.109890e+02, -1.284570e+02, -1.163530e+02, 4.120520e+02, -1.273770e+02, -1.191910e+02, 4.104800e+02, -1.300260e+02, -1.202670e+02, 4.122360e+02, -1.281130e+02, -1.207960e+02, 4.113390e+02, -1.307490e+02, -1.217670e+02, 4.128320e+02, -1.287370e+02, -1.221690e+02, 4.128050e+02, -1.269710e+02, -1.176660e+02, 3.698415e+02, -1.509127e+02, -1.143146e+02, 2.427890e+01, -1.320570e+02, -2.412040e+01, 3.759534e+02, -1.503724e+02, -1.196512e+02};
//	int referenceNodeId[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
//
//	double referenceCoordMaxRelError=0;
//	double rwModelCoordMaxRelError=0;
//	int indexMaxError=0;
//	int indexProofMaxError=0;
//	auto itWrote = modelWrote.getNodes().begin();
//	int itProof = 0;
//	if(modelRead.getNbNode()==21){
//		for(auto itRead =  modelRead.getNodes().begin(); itRead!=modelRead.getNodes().end(); ++itRead, ++itWrote,++itProof){
//			rwModelCoordMaxRelError = std::max(rwModelCoordMaxRelError, sqrt(pow((*itRead).second->getCoordX() - (*itWrote).second->getCoordX(),2)
//				+ pow((*itRead).second->getCoordY() - (*itWrote).second->getCoordY(),2)
//				+ pow((*itRead).second->getCoordZ() - (*itWrote).second->getCoordZ(),2))
//				/sqrt(pow((*itRead).second->getCoordX() ,2)
//				+ pow((*itRead).second->getCoordY() ,2)
//				+ pow((*itRead).second->getCoordZ() ,2))
//				);
//			referenceCoordMaxRelError = std::max(referenceCoordMaxRelError,sqrt(pow(referenceNodeCoord[itProof*3+0] - (*itWrote).second->getCoordX(),2)
//				+ pow(referenceNodeCoord[itProof*3+1] - (*itWrote).second->getCoordY(),2)
//				+ pow(referenceNodeCoord[itProof*3+2] - (*itWrote).second->getCoordZ(),2))
//				/sqrt(pow(referenceNodeCoord[itProof*3+0] ,2)
//				+ pow(referenceNodeCoord[itProof*3+1] ,2)
//				+ pow(referenceNodeCoord[itProof*3+2] ,2))
//				);
//			indexMaxError = std::max(indexMaxError, std::abs((int)((*itRead).first - (*itWrote).first)));
//			indexProofMaxError = std::max(indexMaxError, std::abs((int)(referenceNodeId[itProof] - (*itWrote).first)));
//		}
//		EXPECT_GE(1e-6,rwModelCoordMaxRelError);
//		EXPECT_GE(1e-6,indexMaxError);
//		EXPECT_GE(1e-6,referenceCoordMaxRelError);
//		EXPECT_GE(1e-6,indexProofMaxError);
//	}
//}
//
//
//
//class frame_test : public ::testing::Test {
//
//protected:
//
//	virtual void SetUp() {
//	}
//};
//
