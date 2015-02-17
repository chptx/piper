#include "hbm/FEModel.h"

#include <vector>

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"


TEST(read,FEModel_test) {
	// TEST with dedicated LSDyna Parser
	std::string modelfile="data/model_01.dyn";
	piper::hbm::FEModel m;
	m.readMesh( piper::hbm::FE_FORMAT::LS_DYNA, modelfile, true);


	ASSERT_TRUE(m.getNbNode() == 21);
	ASSERT_TRUE(m.getNbElement3D() == 2);
	ASSERT_TRUE(m.getNbElement2D() == 4);
	ASSERT_TRUE(m.getNbElement1D() == 1);
	ASSERT_TRUE(m.getNbGroupElements3D() == 1);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements3D>( m.getGroupElements3D()->getListId()[0])->getSize() == 1);
	ASSERT_TRUE(m.getNbGroupElements2D() == 1);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements2D>( m.getGroupElements2D()->getListId()[0])->getSize() == 3);
	ASSERT_TRUE(m.getNbGroupElements1D() == 1);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements1D>( m.getGroupElements1D()->getListId()[0])->getSize() == 1);
	ASSERT_TRUE(m.getNbGroupNode() == 1);
	ASSERT_TRUE(m.get<piper::hbm::GroupNode>( m.getGroupNodes()->getListId()[0])->getSize() == 10);


	// 1 way to get nodes in a group
	piper::hbm::Nodes nodes = m.getNodes( m.get<piper::hbm::GroupNode>( m.getGroupNodes()->getListId()[0])) ;
	std::vector<unsigned int> vnid = nodes.getListId();
	std::vector<std::vector<double>> vnode;
	for(piper::hbm::Nodes::const_iterator ite=nodes.begin(); ite!=nodes.end(); ++ite) {
		std::vector<double> curcoord;
		curcoord.push_back(  ite->second->getCoordX());
		curcoord.push_back(  ite->second->getCoordY());
		curcoord.push_back(  ite->second->getCoordY());
		vnode.push_back( curcoord);
	}

	// way to get elements in a group
	piper::hbm::Elements3D elem3D = m.getElements3D( m.get<piper::hbm::GroupElements3D>( m.getGroupElements3D()->getListId()[0])) ;
	std::vector<unsigned int> vid = elem3D.getListId();
	std::vector<std::vector<unsigned int>> velem;
	for(piper::hbm::Elements3D::const_iterator ite=elem3D.begin(); ite!=elem3D.end(); ++ite) {
		velem.push_back( *(ite->second->getElement()));
	}

	boost::filesystem::path tmp01 = boost::filesystem::temp_directory_path();
	tmp01 /= "model_01.vtu";
	m.writeModel(tmp01.string());
	m.readModel(tmp01.string());

	ASSERT_TRUE(m.getNbNode() == 21);
	ASSERT_TRUE(m.getNbElement3D() == 2);
	ASSERT_TRUE(m.getNbElement2D() == 4);
	ASSERT_TRUE(m.getNbElement1D() == 1);


	boost::filesystem::path tmp02 = boost::filesystem::temp_directory_path();
	tmp02 /= "model_01_check.vtu";
	piper::hbm::FEModel mm;
	mm.readModel(tmp01.string());
	mm.writeModel(tmp02.string()); //thomasL: not sure about what is tested here

	ASSERT_TRUE(m.getNbNode() == 21);
	ASSERT_TRUE(m.getNbElement3D() == 2);
	ASSERT_TRUE(m.getNbElement2D() == 4);
	ASSERT_TRUE(m.getNbElement1D() == 1);




}


TEST(parse,FEModel_test) {
	// TEST with "universal parser"
	std::string modelfile="data/model_01.dyn";
	std::string  rulefile = "data/Parsingrules_LSDyna_Fixed.xml";
	piper::hbm::FEModel m;
	piper::hbm::Parser p( rulefile);

	m.parse( p, modelfile, true);

	ASSERT_TRUE(m.getNbNode() == 21);
	ASSERT_TRUE(m.getNbElement3D() == 2);
	ASSERT_TRUE(m.getNbElement2D() == 4);
	ASSERT_TRUE(m.getNbElement1D() == 1);
	ASSERT_TRUE(m.getNbGroupElements3D() == 2);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements3D>( m.getGroupElements3D()->getListId()[0])->getSize() == 2);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements3D>( m.getGroupElements3D()->getListId()[1])->getSize() == 1);
	ASSERT_TRUE(m.getNbGroupElements2D() == 2);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements2D>( m.getGroupElements2D()->getListId()[0])->getSize() == 4);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements2D>( m.getGroupElements2D()->getListId()[1])->getSize() == 3);
	ASSERT_TRUE(m.getNbGroupElements1D() == 2);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements1D>( m.getGroupElements1D()->getListId()[0])->getSize() == 1);
	ASSERT_TRUE(m.get<piper::hbm::GroupElements1D>( m.getGroupElements1D()->getListId()[1])->getSize() == 1);
	ASSERT_TRUE(m.getNbGroupNode() == 1);
	ASSERT_TRUE(m.get<piper::hbm::GroupNode>( m.getGroupNodes()->getListId()[0])->getSize() == 10);

	// 1 way to get nodes in a group
	piper::hbm::Nodes nodes = m.getNodes( m.get<piper::hbm::GroupNode>( m.getGroupNodes()->getListId()[0])) ;
	std::vector<unsigned int> vnid = nodes.getListId();
	std::vector<std::vector<double>> vnode;
	for(piper::hbm::Nodes::const_iterator ite=nodes.begin(); ite!=nodes.end(); ++ite) {
		std::vector<double> curcoord;
		curcoord.push_back(  ite->second->getCoordX());
		curcoord.push_back(  ite->second->getCoordY());
		curcoord.push_back(  ite->second->getCoordY());
		vnode.push_back( curcoord);
	}

	// way to get elements in a group
	piper::hbm::Elements3D elem3D = m.getElements3D( m.get<piper::hbm::GroupElements3D>( m.getGroupElements3D()->getListId()[0])) ;
	std::vector<unsigned int> vid = elem3D.getListId();
	std::vector<std::vector<unsigned int>> velem;
	for(piper::hbm::Elements3D::const_iterator ite=elem3D.begin(); ite!=elem3D.end(); ++ite) {
		velem.push_back( *(ite->second->getElement()));
	}

	boost::filesystem::path tmp01 = boost::filesystem::temp_directory_path();
	tmp01 /= "model_01.vtu";
	m.writeModel(tmp01.string());
	m.readModel(tmp01.string());

	ASSERT_TRUE(m.getNbNode() == 21);
	ASSERT_TRUE(m.getNbElement3D() == 2);
	ASSERT_TRUE(m.getNbElement2D() == 4);
	ASSERT_TRUE(m.getNbElement1D() == 1);


	boost::filesystem::path tmp02 = boost::filesystem::temp_directory_path();
	tmp02 /= "model_01_check.vtu";
	piper::hbm::FEModel mm;
	mm.readModel(tmp01.string());
	mm.writeModel(tmp02.string()); //thomasL: not sure about what is tested here

	ASSERT_TRUE(m.getNbNode() == 21);
	ASSERT_TRUE(m.getNbElement3D() == 2);
	ASSERT_TRUE(m.getNbElement2D() == 4);
	ASSERT_TRUE(m.getNbElement1D() == 1);

}