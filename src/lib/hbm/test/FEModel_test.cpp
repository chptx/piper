#include "hbm/FEModel.h"
#include "hbm/ParserRules.h"

#include <vector>

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;

TEST(doubleRead, FEModel_test)
{
	FEModel model;
	model.readModel("data/model_01.vtu");
	EXPECT_EQ(21, model.getNbNode());
	model.clear();
	model.readModel("data/model_01.vtu");
	EXPECT_EQ(21, model.getNbNode());
}

TEST(readWritePreserveModelIntegrity,FEModel_test)
{
	piper::hbm::FEModel modelRead;
	std::string modelReadPath = "data/model_01b.vtu";

	modelRead.readModel(modelReadPath);
	EXPECT_EQ(21,modelRead.getNbNode());
	EXPECT_EQ(2,modelRead.getNbElement3D());
	EXPECT_EQ(4,modelRead.getNbElement2D());
	EXPECT_EQ(1,modelRead.getNbElement1D());

	piper::hbm::FEModel modelWrote;
	boost::filesystem::path modelWrotePath = boost::filesystem::temp_directory_path();
	modelWrotePath /= "model_01b_check.vtu";

	modelRead.writeModel(modelWrotePath.string()); 

	modelWrote.readModel(modelWrotePath.string());

	EXPECT_EQ(21,modelWrote.getNbNode());
	EXPECT_EQ(2,modelWrote.getNbElement3D());
	EXPECT_EQ(4,modelWrote.getNbElement2D());
	EXPECT_EQ(1,modelWrote.getNbElement1D());

	double referenceNodeCoord[] = {4.101410e+02, -1.556230e+02, -1.151200e+02, 4.134390e+02, -1.552800e+02, -1.152620e+02, 4.108330e+02, -1.550700e+02, -1.136720e+02, 4.137080e+02, -1.547510e+02, -1.138630e+02, 4.123230e+02, -1.544230e+02, -1.130940e+02, 4.079580e+02, -1.536110e+02, -1.156160e+02, 4.105960e+02, -1.533350e+02, -1.158280e+02, 4.094850e+02, -1.527440e+02, -1.141590e+02, 4.118570e+02, -1.524400e+02, -1.140220e+02, 4.113460e+02, -1.521330e+02, -1.135080e+02, 4.101190e+02, -1.291080e+02, -1.184450e+02, 4.109890e+02, -1.284570e+02, -1.163530e+02, 4.120520e+02, -1.273770e+02, -1.191910e+02, 4.104800e+02, -1.300260e+02, -1.202670e+02, 4.122360e+02, -1.281130e+02, -1.207960e+02, 4.113390e+02, -1.307490e+02, -1.217670e+02, 4.128320e+02, -1.287370e+02, -1.221690e+02, 4.128050e+02, -1.269710e+02, -1.176660e+02, 3.698415e+02, -1.509127e+02, -1.143146e+02, 2.427890e+01, -1.320570e+02, -2.412040e+01, 3.759534e+02, -1.503724e+02, -1.196512e+02};
	int referenceNodeId[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};

	double referenceCoordMaxRelError=0;
	double rwModelCoordMaxRelError=0;
	int indexMaxError=0;
	int indexProofMaxError=0;
	auto itWrote = modelWrote.getNodes().begin();
	int itProof = 0;
	if(modelRead.getNbNode()==21){
		for(auto itRead =  modelRead.getNodes().begin(); itRead!=modelRead.getNodes().end(); ++itRead, ++itWrote,++itProof){
			rwModelCoordMaxRelError = std::max(rwModelCoordMaxRelError, sqrt(pow((*itRead).second->getCoordX() - (*itWrote).second->getCoordX(),2)
				+ pow((*itRead).second->getCoordY() - (*itWrote).second->getCoordY(),2)
				+ pow((*itRead).second->getCoordZ() - (*itWrote).second->getCoordZ(),2))
				/sqrt(pow((*itRead).second->getCoordX() ,2)
				+ pow((*itRead).second->getCoordY() ,2)
				+ pow((*itRead).second->getCoordZ() ,2))
				);
			referenceCoordMaxRelError = std::max(referenceCoordMaxRelError,sqrt(pow(referenceNodeCoord[itProof*3+0] - (*itWrote).second->getCoordX(),2)
				+ pow(referenceNodeCoord[itProof*3+1] - (*itWrote).second->getCoordY(),2)
				+ pow(referenceNodeCoord[itProof*3+2] - (*itWrote).second->getCoordZ(),2))
				/sqrt(pow(referenceNodeCoord[itProof*3+0] ,2)
				+ pow(referenceNodeCoord[itProof*3+1] ,2)
				+ pow(referenceNodeCoord[itProof*3+2] ,2))
				);
			indexMaxError = std::max(indexMaxError, std::abs((int)((*itRead).first - (*itWrote).first)));
			indexProofMaxError = std::max(indexMaxError, std::abs((int)(referenceNodeId[itProof] - (*itWrote).first)));
		}
		EXPECT_GE(1e-6,rwModelCoordMaxRelError);
		EXPECT_GE(1e-6,indexMaxError);
		EXPECT_GE(1e-6,referenceCoordMaxRelError);
		EXPECT_GE(1e-6,indexProofMaxError);
	}
}

TEST(parse,FEModel_test) {
	// TEST with "universal parser"
	std::string modelfile="data/model_01.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Fixed.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	delete p;

	EXPECT_EQ(37, m.getNbNode());
	EXPECT_TRUE(Node::isRegisteredIdFormat( IdFormat("*NODE",7020563)));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("*NODE",7020563)))->getCoordX() - 3.84251));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("*NODE",7020563)))->getCoordY() + 94.412003));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("*NODE",7020563)))->getCoordZ() - 13.2169));
	EXPECT_EQ(3, m.getNbElement1D());
	EXPECT_EQ(4, m.getNbElement2D());
	EXPECT_EQ(3, m.getNbElement3D());
	EXPECT_EQ(4, m.getNbGroupNode());
	EXPECT_EQ(8, m.get<GroupNode>( GroupNode::getIdfromIdFormat( IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size());
	EXPECT_EQ(10, m.get<GroupNode>( GroupNode::getIdfromIdFormat( IdFormat("*SET_NODE_LIST_TITLE",1)))->size());
	EXPECT_EQ(4, m.getNbGroupElements1D());
	EXPECT_EQ(1, m.get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( IdFormat("*SET_BEAM_TITLE",10)))->size());
	EXPECT_EQ(3, m.getNbGroupElements2D());
	EXPECT_EQ(2, m.get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( IdFormat("*SET_SHELL_LIST_TITLE",11)))->size());
	EXPECT_EQ(3, m.getNbGroupElements3D());
	EXPECT_EQ(1, m.get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( IdFormat("*SET_SOLID_TITLE",1)))->size());
	EXPECT_EQ(3, m.getNbGroupGroups());
	EXPECT_EQ(3, m.get<GroupGroups>( GroupGroups::getIdfromIdFormat( IdFormat("*SET_PART_LIST_TITLE",1)))->size());
	// check frame
	EXPECT_EQ(5, m.getNbFrames());
	Nodecoord org = m.getFrameOrigin( m.getFrames().listId()[0]);
	EXPECT_GE(1e-6,std::abs(org.getX() - 410.59601));
	EXPECT_GE(1e-6,std::abs(org.getY() + 153.33501));
	EXPECT_GE(1e-6,std::abs(org.getZ() + 115.828));
	// check joint
    EXPECT_EQ(JointType::SPHERICAL, m.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_SPHERICAL_ID",5200001)))->getJointType());
	std::array<bool,6> dof1=m.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_SPHERICAL_ID",5200001)))->getDoF();
	std::array<bool,6> dof1_check={false,false,false,true,true,true};
	for (int n=0; n<6; n++) {
		EXPECT_TRUE(dof1.at(n)==dof1_check.at(n));
	}
	EXPECT_EQ(JointType::SPHERICAL, m.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_REVOLUTE_ID",1512030)))->getJointType());
	std::array<bool,6> dof2=m.get<FEJoint>(  FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_REVOLUTE_ID",1512030)))->getDoF();
	std::array<bool,6> dof2_check={false,false,false,true,false,false};
	for (int n=0; n<6; n++) {
		EXPECT_TRUE(dof2.at(n)==dof2_check.at(n));
	}
	// check parameters
	EXPECT_EQ(6, m.getNbParameters());
	std::vector<double> values=m.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)))->get("Density");
	EXPECT_EQ(1.1e-006, values[0] );
	std::vector<double> valuesThick=m.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("*ELEMENT_SHELL_THICKNESS",7000410)))->get("Thickness");
	EXPECT_EQ(0.674551, valuesThick[0] );
	EXPECT_EQ(0.801332, valuesThick[1] );
	EXPECT_EQ(0.716657, valuesThick[2] );
	EXPECT_EQ(0.701641, valuesThick[3] );                       

	// 1 way to get nodes in a group
	piper::hbm::SId sid;
	std::vector<std::vector<double>> vnode;
	piper::hbm::GroupNode* gnodes = m.get<piper::hbm::GroupNode>( m.getGroupNodes().listId()[0]) ;
	if (gnodes!= NULL) {// = NULL is return for an non valid Id group of node
		sid=gnodes->get();
		for(piper::hbm::SId::const_iterator ite=sid.begin(); ite!=sid.end(); ++ite) {
			std::vector<double> curcoord;
			curcoord.push_back(  m.get<Node>( *ite)->getCoordX());
			curcoord.push_back(  m.get<Node>( *ite)->getCoordY());
			curcoord.push_back(  m.get<Node>( *ite)->getCoordZ());
			vnode.push_back( curcoord);
		}
	}


	// 1 way to get elements in a group
	piper::hbm::GroupElements3D* gelem3D = m.get<piper::hbm::GroupElements3D>( m.getGroupElements3D().listId()[0]) ;
	std::vector<VId> velem;
	if (gelem3D!= NULL) {// = NULL is return for an non valid Id group of Elements3D
		sid=gelem3D->get();
		for(piper::hbm::SId::const_iterator ite=sid.begin(); ite!=sid.end(); ++ite) {
			velem.push_back( m.get<Element3D>( *ite)->get());
		}
	}

	boost::filesystem::path tmp01 = boost::filesystem::temp_directory_path();
	tmp01 /= "model_01.vtu";
	m.writeModel(tmp01.string());
	m.readModel(tmp01.string());

	EXPECT_EQ(37, m.getNbNode());
	EXPECT_EQ(3, m.getNbElement3D());
	EXPECT_EQ(4, m.getNbElement2D());
	EXPECT_EQ(3, m.getNbElement1D());
}

TEST(parse_dyna_separator,FEModel_test) {
	// TEST with "universal parser"
	std::string modelfile="data/model_01_separator.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Separator.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	delete p;

	EXPECT_EQ(33, m.getNbNode());
	EXPECT_TRUE(Node::isRegisteredIdFormat( IdFormat("*NODE",7020563)));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("*NODE",7020563)))->getCoordX() - 3.84251));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("*NODE",7020563)))->getCoordY() + 94.412003));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("*NODE",7020563)))->getCoordZ() - 13.2169));
	EXPECT_EQ(2, m.getNbElement1D());
	EXPECT_EQ(4, m.getNbElement2D());
	EXPECT_EQ(3, m.getNbElement3D());
	EXPECT_EQ(4, m.getNbGroupNode());
	EXPECT_EQ(8, m.get<GroupNode>( GroupNode::getIdfromIdFormat( IdFormat("*SET_NODE_LIST_TITLE",1999990)))->size());
	EXPECT_EQ(10, m.get<GroupNode>( GroupNode::getIdfromIdFormat( IdFormat("*SET_NODE_LIST_TITLE",1)))->size());
	EXPECT_EQ(3, m.getNbGroupElements1D());
	EXPECT_EQ(1, m.get<GroupElements1D>( GroupElements1D::getIdfromIdFormat( IdFormat("*SET_BEAM_TITLE",10)))->size());
	EXPECT_EQ(2, m.getNbGroupElements2D());
	EXPECT_EQ(3, m.get<GroupElements2D>( GroupElements2D::getIdfromIdFormat( IdFormat("*SET_SHELL_LIST_TITLE",11)))->size());
	EXPECT_EQ(3, m.getNbGroupElements3D());
	EXPECT_EQ(1, m.get<GroupElements3D>( GroupElements3D::getIdfromIdFormat( IdFormat("*SET_SOLID_TITLE",1)))->size());
	EXPECT_EQ(3, m.getNbGroupGroups());
	EXPECT_EQ(3, m.get<GroupGroups>( GroupGroups::getIdfromIdFormat( IdFormat("*SET_PART_LIST_TITLE",1)))->size());
	// check frame
	EXPECT_EQ(4, m.getNbFrames());
	Nodecoord org = m.getFrameOrigin( m.getFrames().listId()[0]);
	EXPECT_GE(1e-6,std::abs(org.getX() - 410.5960));
	EXPECT_GE(1e-6,std::abs(org.getY() + 153.3350));
	EXPECT_GE(1e-6,std::abs(org.getZ() + 115.828));
	// check joint
    EXPECT_EQ(JointType::SPHERICAL, m.get<FEJoint>( FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_SPHERICAL_ID",5200001)))->getJointType());
    EXPECT_EQ(JointType::REVOLUTE, m.get<FEJoint>( FEJoint::getIdfromIdFormat( IdFormat("*CONSTRAINED_JOINT_REVOLUTE_ID",1512030)))->getJointType());
	// check parameters
	EXPECT_EQ(6, m.getNbParameters());
	std::vector<double> values=m.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)))->get("Density");
	EXPECT_EQ(1.1e-006, values[0] );
	std::vector<double> valuesThick=m.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("*ELEMENT_SHELL_THICKNESS",7000410)))->get("Thickness");
	EXPECT_EQ(0.674551, valuesThick[0] );
	EXPECT_EQ(0.801332, valuesThick[1] );
	EXPECT_EQ(0.716657, valuesThick[2] );
	EXPECT_EQ(0.701641, valuesThick[3] );  

	boost::filesystem::path tmp01 = boost::filesystem::temp_directory_path();
	tmp01 /= "model_01.vtu";
	m.writeModel(tmp01.string());
	m.readModel(tmp01.string());

	EXPECT_EQ(33, m.getNbNode());
	EXPECT_EQ(3, m.getNbElement3D());
	EXPECT_EQ(4, m.getNbElement2D());
	EXPECT_EQ(2, m.getNbElement1D());
}

TEST(parsePamCrash,FEModel_test) {
	// TEST with "universal parser"
	std::string modelfile="data/model_01.pc";
	std::string  rulefile = "data/Parsingrules_PamCrash.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	delete p;

	EXPECT_EQ(31, m.getNbNode()); //get all model nodes + nodes created for special uses 
	EXPECT_TRUE(Node::isRegisteredIdFormat( IdFormat("NODE",7020563)));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("NODE",7020563)))->getCoordX() - 3.84251));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("NODE",7020563)))->getCoordY() + 94.412003));
	EXPECT_GE(1e-5,std::abs(m.get<Node>( Node::getIdfromIdFormat( IdFormat("NODE",7020563)))->getCoordZ() - 13.2169));

	EXPECT_EQ(3, m.getNbElement3D());
	EXPECT_EQ(4, m.getNbElement2D());
	EXPECT_EQ(2, m.getNbElement1D());
	//
	EXPECT_EQ(3, m.getNbGroupElements3D());
	EXPECT_EQ(1, m.get<GroupElements3D>( m.getGroupElements3D().listId()[0])->size());
	EXPECT_EQ(2, m.get<GroupElements3D>( m.getGroupElements3D().listId()[1])->size());
	EXPECT_EQ(3, m.getNbGroupElements2D());
	EXPECT_EQ(4, m.get<GroupElements2D>( m.getGroupElements2D().listId()[0])->size());
	EXPECT_EQ(3, m.get<GroupElements2D>( m.getGroupElements2D().listId()[1])->size());
	EXPECT_EQ(3, m.getNbGroupElements1D());
	EXPECT_EQ(1, m.get<GroupElements1D>( m.getGroupElements1D().listId()[0])->size());
	EXPECT_EQ(1, m.get<GroupElements1D>( m.getGroupElements1D().listId()[1])->size());
	EXPECT_EQ(11, m.getNbGroupGroups());
	EXPECT_EQ(2, m.get<GroupGroups>( m.getGroupGroups().listId()[0])->size());
	EXPECT_EQ(3, m.get<GroupGroups>( m.getGroupGroups().listId()[1])->size());
	EXPECT_EQ(5, m.getNbGroupNode());
	EXPECT_EQ(9, m.get<GroupNode>( m.getGroupNodes().listId()[0])->size());
	EXPECT_EQ(8, m.get<GroupNode>( m.getGroupNodes().listId()[3])->size());
	// check frame
	EXPECT_EQ(2, m.getNbFrames());
	Id frameid = Frame::getIdfromIdFormat( IdFormat("FRAME",1992101)) ;
	Nodecoord org = m.getFrameOrigin( frameid);
	EXPECT_GE(1e-6,std::abs(org.getX() - 410.59601));
	EXPECT_GE(1e-6,std::abs(org.getY() + 153.33501));
	EXPECT_GE(1e-6,std::abs(org.getZ() + 115.828));
	//// check joint
	//TODO
	// check parameters
	EXPECT_EQ(2, m.getNbParameters());
	std::vector<double> values=m.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("MATER",101)))->get("Density");
	EXPECT_EQ(7.85e-006, values[0] );
	std::vector<double> valuesThick=m.get<FEModelParameter>( FEModelParameter::getIdfromIdFormat( IdFormat("PART",7000000)))->get("Thickness");
	EXPECT_EQ(0.83, valuesThick[0] );
}


TEST(updateNodecoord_LSDyna_Fixed,FEModel_test) {
	// parse
	std::string modelfile="data/model_01.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Fixed.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	Id id= Node::getIdfromIdFormat( IdFormat("*NODE",7020563)) ;
	// modify one coordinate
	double newx=10.0;
	double newy=20.0;
	double newz=30.0;
	m.get<Node>( id)->setCoord( newx, newy, newz);
	// update model
	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
	p->setTypeAction( parser::ActionType::UPDATE);
	m.update( p, modelfile, updatefiles.string());
	// reload to check
	m.clear();
	piper::hbm::FEModel mcheck;
	std::string modelfileupdated = updatefiles.string() + "/model_01.dyn";
	p->setTypeAction( parser::ActionType::PARSE);
	mcheck.parse( p, modelfileupdated, true);
	//
	Id idcheck= Node::getIdfromIdFormat( IdFormat("*NODE",7020563)) ;
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordX() - 10.0));
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordY() - 20.0));
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordZ() - 30.0));

}

TEST(updateNodecoord_PamCrash,FEModel_test) {
	// parse
	std::string modelfile="data/model_01.pc";
	std::string  rulefile = "data/Parsingrules_PamCrash.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	Id id= Node::getIdfromIdFormat( IdFormat("NODE",7020563)) ;
	// modify one coordinate
	double newx=10.0;
	double newy=20.0;
	double newz=30.0;
	m.get<Node>( id)->setCoord( newx, newy, newz);
	// update model
	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
	p->setTypeAction( parser::ActionType::UPDATE);
	m.update( p, modelfile, updatefiles.string());
	// reload to check
	m.clear();
	piper::hbm::FEModel mcheck;
	std::string modelfileupdated = updatefiles.string() + "/model_01.pc";
	p->setTypeAction( parser::ActionType::PARSE);
	mcheck.parse( p, modelfileupdated, true);
	//
	Id idcheck= Node::getIdfromIdFormat( IdFormat("NODE",7020563)) ;
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordX() - 10.0));
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordY() - 20.0));
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordZ() - 30.0));

}

TEST(updateNodecoord_LSDyna_Separator,FEModel_test) {
	// parse
	std::string modelfile="data/model_01_separator.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Separator.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	Id id= Node::getIdfromIdFormat( IdFormat("*NODE",7020563)) ;
	// modify one coordinate
	double newx=10.0;
	double newy=20.0;
	double newz=30.0;
	m.get<Node>( id)->setCoord( newx, newy, newz);
	// update model
	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
	p->setTypeAction( parser::ActionType::UPDATE);
	m.update( p, modelfile, updatefiles.string());
	// reload to check
	m.clear();
	piper::hbm::FEModel mcheck;
	std::string modelfileupdated = updatefiles.string() + "/model_01_separator.dyn";
	p->setTypeAction( parser::ActionType::PARSE);
	mcheck.parse( p, modelfileupdated, true);
	//
	Id idcheck= Node::getIdfromIdFormat( IdFormat("*NODE",7020563)) ;
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordX() - 10.0));
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordY() - 20.0));
	EXPECT_GE(1e-6,std::abs(mcheck.get<Node>( idcheck)->getCoordZ() - 30.0));

}

TEST(updateParameterValue_LSDyna_Fixed,FEModel_test) {
	// parse
	std::string modelfile="data/model_01.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Fixed.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	//modify parameter for material keyword
	Id id= FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)) ;
	std::vector<double> newValue1;
	newValue1.push_back( 10.0);
	std::vector<double> newValue2;
	newValue2.push_back( 20.0);
	m.get<FEModelParameter>( id)->setValue("Density",newValue1);
	m.get<FEModelParameter>( id)->setValue("YoungModulus",newValue2);
	//modify parameter for shell thickness
	Id idThick= FEModelParameter::getIdfromIdFormat( IdFormat(IdFormat("*ELEMENT_SHELL_THICKNESS",7000410))) ;
	std::vector<double> newValueThick;
	newValueThick.push_back( 10.0);
	newValueThick.push_back( 11.0);
	newValueThick.push_back( 12.0);
	newValueThick.push_back( 13.5);
	m.get<FEModelParameter>( idThick)->setValue("Thickness",newValueThick);
	// update model
	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
	p->setTypeAction( parser::ActionType::UPDATE);
	m.update( p, modelfile, updatefiles.string());
	// reload to check
	m.clear();
	piper::hbm::FEModel mcheck;
	std::string modelfileupdated = updatefiles.string() + "/model_01.dyn";
	p->setTypeAction( parser::ActionType::PARSE);
	mcheck.parse( p, modelfileupdated, true);
	//
	Id idcheck= FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)) ;
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("Density")[0] - newValue1[0]));
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("YoungModulus")[0] - newValue2[0]));
	Id idThickcheck= FEModelParameter::getIdfromIdFormat( IdFormat(IdFormat("*ELEMENT_SHELL_THICKNESS",7000410))) ;
	std::vector<double> vv=mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness");
	for (int n=0;n<3; n++) {
		EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness")[n] - newValueThick[n]));
	}
}

TEST(updateParameterValue_PamCrash,FEModel_test) {
	// parse
	std::string modelfile="data/model_01.pc";
	std::string  rulefile = "data/Parsingrules_PamCrash.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	//modify parameter for material keyword
	Id id= FEModelParameter::getIdfromIdFormat( IdFormat("MATER",101)) ;
	std::vector<double> tmpp=m.get<FEModelParameter>( id)->get("ModuleG");
	std::vector<double> newValue1;
	newValue1.push_back( 10.0);
	std::vector<double> newValue2;
	newValue2.push_back( 20.0);
	m.get<FEModelParameter>( id)->setValue("Density",newValue1);
	m.get<FEModelParameter>( id)->setValue("ModuleG",newValue2);
	//modify parameter for shell thickness
	Id idThick= FEModelParameter::getIdfromIdFormat( IdFormat("PART",7000000)) ;
	std::vector<double> newValueThick;
	newValueThick.push_back( 13.5);
	m.get<FEModelParameter>( idThick)->setValue("Thickness",newValueThick);
	// update model
	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
	p->setTypeAction( parser::ActionType::UPDATE);
	m.update( p, modelfile, updatefiles.string());
	// reload to check
	m.clear();
	piper::hbm::FEModel mcheck;
	std::string modelfileupdated = updatefiles.string() + "/model_01.pc";
	p->setTypeAction( parser::ActionType::PARSE);
	mcheck.parse( p, modelfileupdated, true);
	//
	Id idcheck= FEModelParameter::getIdfromIdFormat( IdFormat("MATER",101)) ;
	std::vector<double> tmp=mcheck.get<FEModelParameter>( idcheck)->get("ModuleG");
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("Density")[0] - newValue1[0]));
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("ModuleG")[0] - newValue2[0]));
	Id idThickcheck= FEModelParameter::getIdfromIdFormat( IdFormat("PART",7000000)) ;
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness")[0] - newValueThick[0]));
}

TEST(updateParameterValue_LSDyna_Separator,FEModel_test) {
	// parse
	std::string modelfile="data/model_01_separator.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Separator.xml";
	piper::hbm::FEModel m;
	piper::hbm::parser::Parser* p = new piper::hbm::parser::Parser( rulefile);
	m.parse( p, modelfile, true);
	//modify parameter for material keyword
	Id id= FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)) ;
	std::vector<double> newValue1;
	newValue1.push_back( 10.0);
	std::vector<double> newValue2;
	newValue2.push_back( 20.0);
	m.get<FEModelParameter>( id)->setValue("Density",newValue1);
	m.get<FEModelParameter>( id)->setValue("YoungModulus",newValue2);
	//modify parameter for shell thickness
	Id idThick= FEModelParameter::getIdfromIdFormat( IdFormat(IdFormat("*ELEMENT_SHELL_THICKNESS",7000410))) ;
	std::vector<double> newValueThick;
	newValueThick.push_back( 10.0);
	newValueThick.push_back( 11.0);
	newValueThick.push_back( 12.0);
	newValueThick.push_back( 13.5);
	m.get<FEModelParameter>( idThick)->setValue("Thickness",newValueThick);
	// update model
	boost::filesystem::path updatefiles = boost::filesystem::temp_directory_path();
	p->setTypeAction( parser::ActionType::UPDATE);
	m.update( p, modelfile, updatefiles.string());
	// reload to check
	m.clear();
	piper::hbm::FEModel mcheck;
	std::string modelfileupdated = updatefiles.string() + "/model_01_separator.dyn";
	p->setTypeAction( parser::ActionType::PARSE);
	mcheck.parse( p, modelfileupdated, true);
	//
	Id idcheck= FEModelParameter::getIdfromIdFormat( IdFormat("*MAT_PLASTIC_KINEMATIC_TITLE",7000015)) ;
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("Density")[0] - newValue1[0]));
	EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idcheck)->get("YoungModulus")[0] - newValue2[0]));
	Id idThickcheck= FEModelParameter::getIdfromIdFormat( IdFormat(IdFormat("*ELEMENT_SHELL_THICKNESS",7000410))) ;
	std::vector<double> vv=mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness");
	for (int n=0;n<3; n++) {
		EXPECT_GE(1e-6,std::abs(mcheck.get<FEModelParameter>( idThickcheck)->get("Thickness")[n] - newValueThick[n]));
	}
}
