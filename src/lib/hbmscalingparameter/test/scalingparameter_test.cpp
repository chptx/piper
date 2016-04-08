#include "hbm/HumanBodyModel.h"
#include "hbm/target.h"
#include "hbmscalingparameter/HbmScalingParameter.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"
#include "TestHelper.h"


using namespace piper::hbm;

class ScalingParameter_test : public ::testing::Test {

protected:

    virtual void SetUp() {
    }
};


TEST(ScalingParameter_test, applyScalingValue) {
    HumanBodyModel hbm, hbmexport;
    double scale1, scale2;
    Id idparam1, idparam2;
    std::string source1, source2;
    std::vector<double> valuesbefore1, valuesbefore2, valuesafter1, valuesafter2, valuesupdated1, valuesupdated2;
    hbm.setSource("../formatrules/Formatrules_LSDyna_Fixed.pfr", "HbmScalingParameter_model_01_description_LSDyna.pmr", "HbmScalingParameter_model_01.dyn", piper::units::Length::mm);
    //get parameter before scaling
    idparam1 = hbm.metadata().hbmParameter("density_1").FEparameters[0];
    source1 = hbm.metadata().hbmParameter("density_1").source();
    valuesbefore1 = hbm.fem().get<FEModelParameter>(idparam1)->get(source1);
    idparam2 = hbm.metadata().hbmParameter("thickness_1").FEparameters[0];
    source2 = hbm.metadata().hbmParameter("thickness_1").source();
    valuesbefore2 = hbm.fem().get<FEModelParameter>(idparam2)->get(source2);
    //appply scaling
    scale1 = 2;
    TargetList target;
    piper::hbmscalingparameter::defineScalingParameterTarget(target, "density_1", scale1);
    piper::hbmscalingparameter::applyScalingParameterTarget(hbm.metadata(), target);
    std::vector<double> valuescheck1(valuesbefore1);
    for (double &v : valuescheck1) { v *= scale1; }
    scale2 = 10;
    piper::hbmscalingparameter::defineScalingParameterTarget(target, "thickness_1", scale2);
    piper::hbmscalingparameter::applyScalingParameterTarget(hbm.metadata(), target);
    std::vector<double> valuescheck2(valuesbefore2);
    for (double &v : valuescheck2) { v *= scale2; }
    // check new values
    valuesafter1 = hbm.fem().get<FEModelParameter>(idparam1)->get(source1);
    valuesafter2 = hbm.fem().get<FEModelParameter>(idparam2)->get(source2);
    // value after is not changed as scaling values are apply during export only
    EXPECT_EQ(valuesafter1, valuesbefore1);
    EXPECT_EQ(valuesafter2, valuesafter2);
    //export
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    hbm.exportModel(tmp.string());
    hbm.clear();
    //re import and check updated value
    tmp /= "HbmScalingParameter_model_01.dyn";
    hbmexport.setSource("../formatrules/Formatrules_LSDyna_Fixed.pfr", "HbmScalingParameter_model_01_description_LSDyna.pmr", tmp.string(), piper::units::Length::mm);
    //re import and check updated value
    valuesupdated1 = hbmexport.fem().get<FEModelParameter>(idparam1)->get(source1);
    EXPECT_TRUE(VectorMatch(valuesupdated1, valuescheck1));
    valuesupdated2 = hbmexport.fem().get<FEModelParameter>(idparam2)->get(source2);
    EXPECT_TRUE(VectorMatchNear(valuesupdated2, valuescheck2,1e-5));

}
