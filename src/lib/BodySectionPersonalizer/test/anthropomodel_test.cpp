#include "BodySectionPersonalizer/AnthropoModel.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"


using namespace piper::hbm;
using namespace piper::anthropometricmodel;

class anthropomodel_test : public ::testing::Test {

protected:

    virtual void SetUp() {
    }
};




TEST(anthropomodel_test, otim_section_scaling) {
    HumanBodyModel hbm;
    AnthropoModel anthropomodel;
    hbm.setSource("model_Cylinder_description_LSDyna.pmr");
    hbm.fem().updateVTKRepresentation();
    hbm.fem().getFEModelVTK()->setMeshAsEntities(hbm.metadata().entities(), hbm.fem(), true);
    anthropomodel.read("anthropoModelCylinder.xml");
    anthropomodel.setModel(&hbm);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("CHEST_DEPTH")->getValue(&hbm), -1, 1e-6);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("CHEST_BREADTH")->getValue(&hbm), 40, 1e-6);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("CHEST_CIRC")->getValue(&hbm), 124.14756676, 1e-6);
    anthropomodel.getAnthropoBodyDimension("CHEST_BREADTH")->setTargetValue(50);
    //anthropomodel.getAnthropoBodyDimension("CHEST_CIRC")->setTargetValue(150);
    Eigen::Matrix3Xd target_comp = anthropomodel.getAnthropoComponent("Chest")->getComponentCoordTarget(&hbm);
    double targetcircvalue = anthropomodel.getAnthropoComponent("Chest")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("CHEST_CIRC")->getType());
    double targetwidthvalue = anthropomodel.getAnthropoComponent("Chest")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("CHEST_BREADTH")->getType());

    EXPECT_NEAR(targetwidthvalue, 50, 1e-6);
    EXPECT_NEAR(targetcircvalue, 150, 1e-6);
}