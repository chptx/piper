//
//#include <string>
//#include <iostream>     // std::cout, std::skipws, std::noskipws
//#include <vld.h>
//
//#include "hbm/humanbodymodel.h"
//#include "hbm/environmentmodels.h"
//#include "hbm/meshloadervtk.h"
//#include "meshoptimizer/meshquality.h"
//
//using namespace piper;
//void main() {
//
//    std::string filerule = "f:/users/wan/devcpp/01-piper/piper/piper/share/formatrules/formatrules_lsdyna_fixed.pfr";
//    std::string filemodeldescr = "f:/users/wan/devcpp/01-piper/piper/piper/src/lib/hbm/test/data/model_01_description_lsdyna.pmr";
//    std::string filemodel = "f:/users/wan/devcpp/01-piper/piper/piper/src/lib/hbm/test/data/model_01.dyn";
//    std::string vtktestfile = "f:/users/wan/devcpp/01-piper/piper/piper/src/lib/hbm/test/data/model_01_vtk_test.vtu";
//    hbm::HumanBodyModel hbm;
//    hbm.setSource(filerule, filemodeldescr, filemodel, "mm");
//    hbm.fem().writeModel(vtktestfile);
//
//    hbm::FEModel fem2;
//    fem2.readModel(vtktestfile);
//
//
//    meshoptimizer::meshQuality myquality;
//    myquality.setMesh(hbm.fem());
//    myquality.computeQuality();
//    myquality.writeQualityResults("f:/users/wan/devcpp/01-piper/piper/piper/src/lib/hbm/test/data/qualityresults.csv");
//    int aa = 1;
//}


#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

#include "meshoptimizer/meshQuality.h"
#include "hbm/HumanBodyModel.h"

using namespace piper;

class meshquality_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        model.readModel("data/model_quality.vtu");
        myQuality.setMesh(model);
        myQuality.computeQuality();
    }

    void checkScaledJacobian2D() {
        hbm::VId vid = model.getElements2D().listId();
        double value;
        std::vector<double> value_check;
        value_check.push_back(0.829662);
        value_check.push_back(0.99558);
        value_check.push_back(0.981637);
        value_check.push_back(0.627562);
        for (size_t i = 0; i < vid.size(); i++) {
            EXPECT_TRUE(myQuality.getQualityMetrics_2D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, vid[i], value));
            EXPECT_NEAR(value, value_check[i],1e-5);
        }
    }

    void checkShapeSize2D() {
        hbm::VId vid = model.getElements2D().listId();
        double value;
        std::vector<double> value_check;
        value_check.push_back(0.716267);
        value_check.push_back(0.915382);
        value_check.push_back(0.880698);
        value_check.push_back(0.582712);
        for (size_t i = 0; i < vid.size(); i++) {
            EXPECT_TRUE(myQuality.getQualityMetrics_2D(meshoptimizer::QualityMetrics::SIZE_SHAPE, vid[i], value));
            EXPECT_NEAR(value, value_check[i], 1e-5);
        }
    }

    void checkScaledJacobian3D() {
        hbm::VId vid = model.getElements3D().listId();
        double value;
        std::vector<double> value_check;
        value_check.push_back(0.904865);
        value_check.push_back(0.579457);
        for (size_t i = 0; i < vid.size(); i++) {
            if (i==3)
                EXPECT_FALSE(myQuality.getQualityMetrics_3D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, vid[i], value));
            else {
                EXPECT_TRUE(myQuality.getQualityMetrics_3D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, vid[i], value));
                EXPECT_NEAR(value, value_check[i], 1e-5);
            }
        }
    }
    
    void checkShapeSize3D() {
        hbm::VId vid = model.getElements3D().listId();
        double value;
        std::vector<double> value_check;
        value_check.push_back(0.904865);
        value_check.push_back(0.579457);
        for (size_t i = 0; i < vid.size(); i++) {
            if (i == 3)
                EXPECT_FALSE(myQuality.getQualityMetrics_3D(meshoptimizer::QualityMetrics::SIZE_SHAPE, vid[i], value));
            else {
                EXPECT_TRUE(myQuality.getQualityMetrics_3D(meshoptimizer::QualityMetrics::SIZE_SHAPE, vid[i], value));
                EXPECT_NEAR(value, value_check[i], 1e-5);
            }
        }
    }

    hbm::FEModel model;
    meshoptimizer::meshQuality myQuality;

};


TEST_F(meshquality_test, checkScaledJacobian2D) {
    checkScaledJacobian2D();
}

TEST_F(meshquality_test, checkShapeSize2D) {
    checkShapeSize2D();
}

TEST_F(meshquality_test, checkScaledJacobian3D) {
    checkScaledJacobian2D();
}

TEST_F(meshquality_test, checkShapeSize3D) {
    checkShapeSize2D();
}