#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

#include "meshoptimizer/meshQualityVTK.h"
#include "hbm/HumanBodyModel.h"

using namespace piper;

class meshquality_test : public ::testing::TestWithParam<const char*> {

protected:

    virtual void SetUp()
    {
        model.readModel("data/model_quality.vtu");
        if (strncmp(TestWithParam<const char*>::GetParam(), "VTK", 3) == 0) {
            myQuality = new meshoptimizer::meshQualityVTK();
            myQuality->setMesh(model);

            valueCheck_SizeShape2D.push_back(0.716267);
            valueCheck_SizeShape2D.push_back(0.915382);
            valueCheck_SizeShape2D.push_back(0.880698);
            valueCheck_SizeShape2D.push_back(0.582712);

            valueCheck_Jacobian2D.push_back(0.829662);
            valueCheck_Jacobian2D.push_back(0.99558);
            valueCheck_Jacobian2D.push_back(0.981637);
            valueCheck_Jacobian2D.push_back(0.627562);

            valueCheck_Jacobian3D.push_back(0.904865);
            valueCheck_Jacobian3D.push_back(0.579457);

            valueCheck_SizeShape3D.push_back(0.291221);
            valueCheck_SizeShape3D.push_back(0.0732833);
        }

        else if (strncmp(TestWithParam<const char*>::GetParam(), "MES", 3) == 0) {
            //myQuality->setLib(meshoptimizer::QualityMetricsLib::MESQUITE);
            //myQuality->setMesh(model);
        }      
        myQuality->computeQuality();
    }

    void checkScaledJacobian2D() {
        hbm::VId& vid = model.getElements2D().listId();
        double value;
        for (size_t i = 0; i < vid.size(); i++) {
            EXPECT_TRUE(myQuality->getQualityMetrics_2D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, vid[i], value));
            EXPECT_NEAR(value, valueCheck_Jacobian2D[i], 1e-5);
        }
    }

    void checkShapeSize2D() {
        hbm::VId& vid = model.getElements2D().listId();
        double value;
        for (size_t i = 0; i < vid.size(); i++) {
            EXPECT_TRUE(myQuality->getQualityMetrics_2D(meshoptimizer::QualityMetrics::SIZE_SHAPE, vid[i], value));
            EXPECT_NEAR(value, valueCheck_SizeShape2D[i], 1e-5);
        }
    }

    void checkScaledJacobian3D() {
        hbm::VId& vid = model.getElements3D().listId();
        double value;
        for (size_t i = 0; i < vid.size(); i++) {
            EXPECT_TRUE(myQuality->getQualityMetrics_3D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, vid[i], value));
            EXPECT_NEAR(value, valueCheck_Jacobian3D[i], 1e-5);
        }
    }

    void checkShapeSize3D() {
        hbm::VId& vid = model.getElements3D().listId();
        double value;
        for (size_t i = 0; i < vid.size(); i++) {
                EXPECT_TRUE(myQuality->getQualityMetrics_3D(meshoptimizer::QualityMetrics::SIZE_SHAPE, vid[i], value));
                EXPECT_NEAR(value, valueCheck_SizeShape3D[i], 1e-5);
        }
    }

    hbm::FEModel model;

    hbm::VId vid3D_chekc;
    meshoptimizer::meshQualityAbstract* myQuality;

    std::vector<double> valueCheck_Jacobian2D;
    std::vector<double> valueCheck_Jacobian3D;
    std::vector<double> valueCheck_SizeShape2D;
    std::vector<double> valueCheck_SizeShape3D;
    //
};


TEST_P(meshquality_test, checkScaledJacobian2D) {
    checkScaledJacobian2D();
}

TEST_P(meshquality_test, checkShapeSize2D) {
    checkShapeSize2D();
}

TEST_P(meshquality_test, checkScaledJacobian3D) {
    checkScaledJacobian2D();
}

TEST_P(meshquality_test, checkShapeSize3D) {
    checkShapeSize2D();
}

//INSTANTIATE_TEST_CASE_P(InstantiationName,
//    meshquality_test,
//    ::testing::Values("VTK", "MES"));

INSTANTIATE_TEST_CASE_P(InstantiationName,
    meshquality_test,
    ::testing::Values("VTK"));