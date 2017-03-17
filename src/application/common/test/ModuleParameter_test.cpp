#include "gtest/gtest.h"
#include <boost/filesystem.hpp>

#include "common/ModuleParameter.h"
#include "common/helper.h"

using namespace piper;

TEST(ModuleParameter_test, init) {
    ModuleParameter parameter;
    EXPECT_EQ(0, parameter.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_EQ(1000, parameter.getUInt("PhysPosiDefo","affineDensity"));
    EXPECT_DOUBLE_EQ(8e-3, parameter.getDouble("PhysPosiInter", "voxelSize"));
    EXPECT_EQ(2, parameter.getUInt("PhysPosiInter","voxelCoarsening"));
    EXPECT_FALSE(parameter.getBool("PhysPosiDefo", "boneCollisionEnabled"));
}

TEST(ModuleParameter_test, parseXml) {
    ModuleParameter parameter;
    tinyxml2::XMLDocument xmlProject;
    xmlProject.LoadFile("model_01.ppj");
    ASSERT_FALSE(xmlProject.Error());
    parameter.parseXml(xmlProject.RootElement());
    EXPECT_EQ(10,parameter.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_DOUBLE_EQ(1e-3, parameter.getDouble("PhysPosiInter", "voxelSize"));
}

TEST(ModuleParameter_test, serializeXml) {
    // temporary file
    boost::filesystem::path tmp = piper::tempDirectoryPath();
    tmp /= "piper_common_test_ModuleParameter.xml";
    {
        // save an xml file with parameters
        ModuleParameter parameter;
        parameter.set("PhysPosiDefo", "boneCollisionEnabled", true);
        parameter.set("PhysPosiInter", "affineDensity", 560.);

        tinyxml2::XMLDocument xmlDocument;
        tinyxml2::XMLElement* xmlProject = xmlDocument.NewElement("piper-project");
        xmlDocument.InsertEndChild(xmlProject);
        parameter.serializeXml(xmlProject);

        xmlDocument.SaveFile(tmp.string().c_str());
        ASSERT_FALSE(xmlDocument.Error());
    }
    {
        // read the xml file with parameters
        ModuleParameter parameter;
        tinyxml2::XMLDocument xmlDocument;
        xmlDocument.LoadFile(tmp.string().c_str());
        ASSERT_FALSE(xmlDocument.Error());

        parameter.parseXml(xmlDocument.RootElement());
        EXPECT_TRUE(parameter.getBool("PhysPosiDefo", "boneCollisionEnabled"));
        EXPECT_DOUBLE_EQ(560, parameter.getDouble("PhysPosiInter", "affineDensity"));

    }


}
