#include "gtest/gtest.h"
#include <boost/filesystem.hpp>

#include "common/ModuleParameter.h"

using namespace piper;

TEST(ModuleParameter_test, init) {
    ModuleParameter parameter;
    EXPECT_EQ(0, parameter.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_EQ(1000, parameter.getUInt("PhysPosiDefo","affineDensity"));
    EXPECT_DOUBLE_EQ(8e-3, parameter.getDouble("PhysPosiInter", "voxelSize"));
    EXPECT_EQ(2, parameter.getUInt("PhysPosiInter","voxelCoarsening"));
    EXPECT_FALSE(parameter.getBool("PhysPosiDefo", "boneCollisionEnabled"));
    EXPECT_EQ(0, parameter.getListUInt("PhysPosi","customAffineAtNodes").size());
}

TEST(ModuleParameter_test, parseXml) {
    ModuleParameter parameter;
    tinyxml2::XMLDocument xmlProject;
    xmlProject.LoadFile("model_01.ppj");
    ASSERT_FALSE(xmlProject.Error());
    parameter.parseXml(xmlProject.RootElement());
    EXPECT_EQ(10,parameter.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_DOUBLE_EQ(1e-3, parameter.getDouble("PhysPosiInter", "voxelSize"));
    std::list<unsigned int> list = parameter.getListUInt("PhysPosi","customAffineAtNodes");
    EXPECT_EQ(2, list.size());
    auto it = list.begin();
    EXPECT_EQ(50936, *it);
    it++;
    EXPECT_EQ(60936, *it);
}

TEST(ModuleParameter_test, serializeXml) {
    // temporary file
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_common_test_ModuleParameter.xml";
    {
        // save an xml file with parameters
        ModuleParameter parameter;
        parameter.set("PhysPosiDefo", "boneCollisionEnabled", true);
        parameter.set("PhysPosiInter", "affineDensity", 560.);
        QVariantList list;
        list << (unsigned int)1234 << (unsigned int)5678 << (unsigned int)90;
        parameter.set("PhysPosi", "customAffineAtNodes", list);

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

        std::list<unsigned int> list = parameter.getListUInt("PhysPosi","customAffineAtNodes");
        EXPECT_EQ(3, list.size());
        auto it = list.begin();
        EXPECT_EQ(1234, *it);
        it++;
        EXPECT_EQ(5678, *it);
        it++;
        EXPECT_EQ(90, *it);
    }


}
