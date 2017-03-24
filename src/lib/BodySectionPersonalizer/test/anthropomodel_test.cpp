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




TEST(anthropomodel_test, widthScaling) {
    HumanBodyModel hbm;
    AnthropoModel anthropomodel;
    hbm.setSource("model_Cylinder_description_LSDyna.pmr");
    hbm.fem().updateVTKRepresentation();
    hbm.fem().getFEModelVTK()->setMeshAsEntities(hbm.metadata().entities(), hbm.fem(), true);
    anthropomodel.read("anthropoModelCylinder_widthScaling.xml");
    anthropomodel.setModel(&hbm);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_lower_Width")->getValue(&hbm), 40, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->getValue(&hbm), 40, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_segment")->getValue(&hbm), 100, 1e-5);
    anthropomodel.getAnthropoBodyDimension("Dim_lower_Width")->setTargetValue(50);
    anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->setTargetValue(60);
    anthropomodel.getAnthropoBodyDimension("Dim_segment")->setTargetValue(133);
    double targetwidthuppervalue = anthropomodel.getAnthropoComponent("upperSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_lower_Width")->getType());
    double targetwidthmiddlevalue = anthropomodel.getAnthropoComponent("middleSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->getType());
    double targetwidthlowervalue = anthropomodel.getAnthropoComponent("lowerSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->getType());
    double targetlengthvalue = anthropomodel.getAnthropoComponent("compSegment")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_segment")->getType());
    EXPECT_NEAR(targetwidthlowervalue, 50, 1e-5);
    EXPECT_NEAR(targetwidthmiddlevalue, 53, 1e-5);
    EXPECT_NEAR(targetwidthuppervalue, 60, 1e-5);
    EXPECT_NEAR(targetlengthvalue, 133, 1e-5);
}

TEST(anthropomodel_test, circScaling) {
    HumanBodyModel hbm;
    AnthropoModel anthropomodel;
    hbm.setSource("model_Cylinder_description_LSDyna.pmr");
    hbm.fem().updateVTKRepresentation();
    hbm.fem().getFEModelVTK()->setMeshAsEntities(hbm.metadata().entities(), hbm.fem(), true);
    anthropomodel.read("anthropoModelCylinder_circScaling.xml");
    anthropomodel.setModel(&hbm);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_lower_Circ")->getValue(&hbm), 125.14756676, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->getValue(&hbm), 125.14756676, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_segment")->getValue(&hbm), 100, 1e-5);
    anthropomodel.getAnthropoBodyDimension("Dim_lower_Circ")->setTargetValue(140);
    anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->setTargetValue(180);
    anthropomodel.getAnthropoBodyDimension("Dim_segment")->setTargetValue(112);
    double targetwidthuppervalue = anthropomodel.getAnthropoComponent("upperSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_lower_Circ")->getType());
    double targetwidthmiddlevalue = anthropomodel.getAnthropoComponent("middleSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->getType());
    double targetwidthlowervalue = anthropomodel.getAnthropoComponent("lowerSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->getType());
    double targetlengthvalue = anthropomodel.getAnthropoComponent("compSegment")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_segment")->getType());
    EXPECT_NEAR(targetwidthlowervalue, 140, 1e-5);
    EXPECT_NEAR(targetwidthmiddlevalue, 152, 1e-5);
    EXPECT_NEAR(targetwidthuppervalue, 180, 1e-5);
    EXPECT_NEAR(targetlengthvalue, 112, 1e-5);
}

TEST(anthropomodel_test, circwidthScaling) {
    HumanBodyModel hbm;
    AnthropoModel anthropomodel;
    hbm.setSource("model_Cylinder_description_LSDyna.pmr");
    hbm.fem().updateVTKRepresentation();
    hbm.fem().getFEModelVTK()->setMeshAsEntities(hbm.metadata().entities(), hbm.fem(), true);
    anthropomodel.read("anthropoModelCylinder_circwidthScaling.xml");
    anthropomodel.setModel(&hbm);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_lower_Circ")->getValue(&hbm), 125.14756676, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->getValue(&hbm), 125.14756676, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_lower_Width")->getValue(&hbm), 40, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->getValue(&hbm), 40, 1e-5);
    EXPECT_NEAR(anthropomodel.getAnthropoBodyDimension("Dim_segment")->getValue(&hbm), 100, 1e-5);
    anthropomodel.getAnthropoBodyDimension("Dim_lower_Circ")->setTargetValue(140);
    anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->setTargetValue(180);
    anthropomodel.getAnthropoBodyDimension("Dim_lower_Width")->setTargetValue(50);
    anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->setTargetValue(60);
    anthropomodel.getAnthropoBodyDimension("Dim_segment")->setTargetValue(112);
    double targetwidthuppervalue = anthropomodel.getAnthropoComponent("upperSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_lower_Circ")->getType());
    double targetwidthmiddlevalue = anthropomodel.getAnthropoComponent("middleSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->getType());
    double targetwidthlowervalue = anthropomodel.getAnthropoComponent("lowerSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Circ")->getType());
    double targetlengthvalue = anthropomodel.getAnthropoComponent("compSegment")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_segment")->getType());
    EXPECT_NEAR(targetwidthlowervalue, 140, 1e-5);
    EXPECT_NEAR(targetwidthmiddlevalue, 152, 1e-5);
    EXPECT_NEAR(targetwidthuppervalue, 180, 1e-5);
    EXPECT_NEAR(targetlengthvalue, 112, 1e-5);
    targetwidthuppervalue = anthropomodel.getAnthropoComponent("upperSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_lower_Width")->getType());
    targetwidthmiddlevalue = anthropomodel.getAnthropoComponent("middleSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->getType());
    targetwidthlowervalue = anthropomodel.getAnthropoComponent("lowerSection")->getValueTarget(&hbm, anthropomodel.getAnthropoBodyDimension("Dim_upper_Width")->getType());
    EXPECT_NEAR(targetwidthlowervalue, 50, 1e-5);
    EXPECT_NEAR(targetwidthmiddlevalue, 53, 1e-5);
    EXPECT_NEAR(targetwidthuppervalue, 60, 1e-5);

}