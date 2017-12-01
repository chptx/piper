/*******************************************************************************
* Copyright (C) 2017 UCBL-Ifsttar                                              *
* This file is part of the PIPER Framework.                                    *
* Version: 1.0.0                                                               *
*                                                                              *
* The PIPER Framework is free software: you can redistribute it and/or modify  *
* it under the terms of the GNU General Public License as published by the     *
* Free Software Foundation, either version 2 of the License, or (at your       *
* option) any later version.                                                   *
*                                                                              *
* The PIPER Framework is distributed in the hope that it will be useful, but   *
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
* or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License     *
* for more details. You should have received a copy of the GNU General Public  *
* License along with the PIPER Framework.                                      *
* If not, see <http://www.gnu.org/licenses/>.                                  *
*                                                                              *
* Contributors include Tomas Janak, Thomas Dupeux (UCBL-Ifsttar)               *
*                                                                              *
* This work has received funding from the European Union Seventh Framework     *
* Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).     *
*                                                                              *
*******************************************************************************/
#include "hbm/HumanBodyModel.h"
#include "kriging/KrigingPiperInterface.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;

using namespace piper;

std::unique_ptr<HumanBodyModel> hbm_ptr;

TEST(Kriging_test, testMove3DPointsToFEModel){
    std::string modelFile = "model_01.pmd";
    HumanBodyModel hbmCOPY(modelFile);
	size_t initialnbnode = hbmCOPY.fem().getNbNode();
	int lastid = Node::getLastId();
    size_t nbnodeSrc = hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getControlPt3dCont().size();
    size_t nbnodeTarget = hbmCOPY.metadata().interactionControlPoint("controlpoint_1")->getControlPt3dCont().size();
    hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->move3DPointsToFEModel(hbmCOPY.fem());
    hbmCOPY.metadata().interactionControlPoint("controlpoint_1")->move3DPointsToFEModel(hbmCOPY.fem());
    EXPECT_EQ(nbnodeSrc, hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getGroupNodeId().size());
    EXPECT_EQ(nbnodeTarget, hbmCOPY.metadata().interactionControlPoint("controlpoint_1")->getGroupNodeId().size());
    EXPECT_EQ(hbmCOPY.fem().getNbNode(), initialnbnode + nbnodeSrc + nbnodeTarget);

    EXPECT_EQ(lastid + 1, *hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getGroupNodeId().begin());
	EXPECT_EQ(lastid + nbnodeSrc,
        *hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getGroupNodeId().rbegin());

    EXPECT_EQ(lastid + 1 + nbnodeSrc, *hbmCOPY.metadata().interactionControlPoint("controlpoint_1")->getGroupNodeId().begin());
	EXPECT_EQ(lastid + nbnodeSrc + nbnodeTarget,
        *hbmCOPY.metadata().interactionControlPoint("controlpoint_1")->getGroupNodeId().rbegin());

    EXPECT_EQ(0.3, hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getAssociationSkinGlobal());
    EXPECT_EQ(0.7, hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getAssociationBonesGlobal());
    EXPECT_EQ(5, hbmCOPY.metadata().interactionControlPoint("controlpoint_0")->getAssociationSkin()[4]);
}



TEST(Kriging_test, testModelDataForKriging){
    EXPECT_EQ(10160,hbm_ptr->fem().getNbNode());
    EXPECT_EQ(2,hbm_ptr->metadata().interactionControlPoints().size());
    Metadata::InteractionControlPointCont ctrlPtCont = hbm_ptr->metadata().interactionControlPoints();
    int nbTarget=0, nbSrc=0;
    for (auto i = begin(ctrlPtCont); i != end(ctrlPtCont); ++i) { 
        EXPECT_EQ(202,(*i).second.getControlPt3dCont().size());
        nbSrc+=(*i).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE?1:0;
        nbTarget+=(*i).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET?1:0;
    }
    EXPECT_EQ(1,nbSrc); 
    EXPECT_EQ(1,nbTarget);
    EXPECT_EQ(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE, hbm_ptr->metadata().interactionControlPoints().at("controlpoint_0").getControlPointRole());
    EXPECT_EQ(InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET, hbm_ptr->metadata().interactionControlPoints().at("controlpoint_1").getControlPointRole());
}

TEST(Kriging_test, testKrigingRandomData) {
        KrigingPiperInterface kriging;
        kriging.testWithRandomValues(10,3);
        EXPECT_GE(4e-14,kriging.getReprojectionRelativeError());
 }

TEST(Kriging_test, solveKrigingSystem){
    KrigingPiperInterface kriging;
    kriging.setControlPoints(hbm_ptr->metadata().interactionControlPoint("controlpoint_0")->getControlPt3dCont(),
        hbm_ptr->metadata().interactionControlPoint("controlpoint_1")->getControlPt3dCont(), 0);
    kriging.compute();
    EXPECT_GE(4e-14,kriging.getReprojectionRelativeError());
}

TEST(Kriging_test, applyDeformationKrigingSystem){
    KrigingPiperInterface kriging;
    kriging.setControlPoints(hbm_ptr->metadata().interactionControlPoint("controlpoint_0")->getControlPt3dCont(),
        hbm_ptr->metadata().interactionControlPoint("controlpoint_1")->getControlPt3dCont(), 0);
    kriging.compute();
    kriging.clearSystemMatrix();
    kriging.applyDeformation(hbm_ptr->fem().getNodes(),&hbm_ptr->fem().getNodes());
    boost::filesystem::path tmp02 = boost::filesystem::temp_directory_path();
    tmp02 /= "piper_kriging_test_applyDeformationKrigingSystem.vtu";

    piper::hbm::FEModel m;
    hbm_ptr->fem().writeModel(tmp02.string());
    m.readModel(tmp02.string());
    EXPECT_GE(1e-6,kriging.getRelativeError(m.getNodes()));
    piper::hbm::FEModel m2;
    std::string cmprModel = "Kriging_model_01_transformed_linear.vtu";
    m2.readModel(cmprModel);
    EXPECT_GE(3e-3,kriging.getRelativeError(m2.getNodes()));
    m.clear();
    m2.clear();
}

TEST(Kriging_test, applyDeformationKrigingSystemWithDuplicatedCtrlPt){
    std::string modelFile="Kriging_model_01-withCtrlPtDuplication.pmd";
    HumanBodyModel hbm(modelFile);
 
    KrigingPiperInterface kriging;
    kriging.setControlPoints(hbm.metadata().interactionControlPoint("controlpoint_0")->getControlPt3dCont(),
        hbm.metadata().interactionControlPoint("controlpoint_1")->getControlPt3dCont(), 0);
    kriging.compute(true,1e-04);
    kriging.clearSystemMatrix();
    kriging.applyDeformation(hbm.fem().getNodes(),&hbm.fem().getNodes());
    piper::hbm::FEModel m2;
    std::string cmprModel = "Kriging_model_01_transformed_linear.vtu";
    m2.readModel(cmprModel);
    EXPECT_GE(3e-3,kriging.getRelativeError(m2.getNodes()));
    m2.clear();
}



int main(int argc, char **argv) {
  std::string modelFile="Kriging_model_01.pmd";
  hbm_ptr = std::unique_ptr<HumanBodyModel>(new HumanBodyModel(modelFile));
  
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
  hbm_ptr.release();
}


//test 
// test random matrices supp a taille memoire et exception correctement catchees ?

//test matrice mal conditionnee avec ctrl point identiques 

