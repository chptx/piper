#include "gtest/gtest.h"
#include <boost/filesystem.hpp>

#include "common/ModuleParameter.h"

using namespace piper;

TEST(ModuleParameter_test, init) {
    ModuleParameter parameter;
    EXPECT_EQ(0, parameter.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_EQ(1000, parameter.getUInt("PhysPosiDefo","affineDensity"));
    EXPECT_FLOAT_EQ(8e-3f, (float)parameter.getFloat("PhysPosiInter", "voxelSize"));
    EXPECT_EQ(2,  parameter.getUInt("PhysPosiInter","voxelCoarsening"));
    EXPECT_FALSE(parameter.getBool("PhysPosi", "boneCollision"));
}

TEST(ModuleParameter_test, parseXml) {
    ModuleParameter parameter;
    tinyxml2::XMLDocument xmlProject;
    xmlProject.LoadFile("model_01.ppj");
    ASSERT_FALSE(xmlProject.Error());
    parameter.parseXml(xmlProject.RootElement());
    EXPECT_EQ(10,parameter.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_FLOAT_EQ(1e-3f, (float)parameter.getFloat("PhysPosiInter", "voxelSize"));
}

TEST(ModuleParameter_test, serializeXml) {
    // temporary file
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_common_test_ModuleParameter.xml";
    {
        // save an xml file with parameters
        ModuleParameter parameter;
        parameter.parameter().insert("test_valueInt", 4);
        parameter.parameter().insert("test_valueFloat", 15.6);

        tinyxml2::XMLDocument xmlDocument;
        tinyxml2::XMLElement* xmlProject = xmlDocument.NewElement("piper-project");
        xmlDocument.InsertEndChild(xmlProject);
        parameter.serializeXml(xmlProject);

        xmlDocument.SaveFile(tmp.string().c_str());
        ASSERT_FALSE(xmlDocument.Error());
    }
    {
        // read the xml file with parameters
        ModuleParameter paramete;
        tinyxml2::XMLDocument xmlDocument;
        xmlDocument.LoadFile(tmp.string().c_str());
        ASSERT_FALSE(xmlDocument.Error());

        paramete.parseXml(xmlDocument.RootElement());
        EXPECT_EQ(4,paramete.getUInt("test","valueInt"));
        EXPECT_FLOAT_EQ(15.6f, (float)paramete.getFloat("test", "valueFloat"));
    }


}
