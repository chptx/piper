#include <iostream>

#include <boost/filesystem.hpp>

#include "hbm/Metadata.h"

#include "gtest/gtest.h"

using namespace piper::hbm;

class Metadata_test : public ::testing::Test {

protected:

    virtual void SetUp() {
        metadata.read("data/model_01.xml");
    }

    void checkSource() {
        EXPECT_TRUE(boost::filesystem::equivalent("data/model_01.dyn", metadata.sourcePath()));
        EXPECT_EQ(piper::hbm::FE_FORMAT::LS_DYNA, metadata.sourceFormat());
    }

    void checkEntity() {
        EXPECT_EQ(4, metadata.entities().size());
        EXPECT_EQ(metadata.entities().end(), metadata.entities().find("Test_entity_does_not_exist"));
        EXPECT_NE(metadata.entities().end(), metadata.entities().find("Entity_4_Auto"));
        Entity const& Entity_4_Auto = metadata.entities().find("Entity_4_Auto")->second;
		EXPECT_TRUE(Entity_4_Auto.groupNode.empty());
        EXPECT_EQ(1, Entity_4_Auto.groupElement1D.size());
        EXPECT_NE(Entity_4_Auto.groupElement1D.end(), Entity_4_Auto.groupElement1D.find(3));
        EXPECT_EQ(1, Entity_4_Auto.groupElement2D.size());
        EXPECT_NE(Entity_4_Auto.groupElement2D.end(), Entity_4_Auto.groupElement2D.find(2));
        EXPECT_EQ(1, Entity_4_Auto.groupElement3D.size());
        EXPECT_NE(Entity_4_Auto.groupElement3D.end(), Entity_4_Auto.groupElement3D.find(1));
        EXPECT_TRUE(Entity_4_Auto.groupGroup.empty());
    }

    Metadata metadata;

};

TEST_F(Metadata_test, source) {
    checkSource();
}

TEST_F(Metadata_test, entity) {
    checkEntity();
    Entity newEntity("Test_entity_123");
    newEntity.groupElement1D.insert(123);
    EXPECT_TRUE(metadata.addEntity(newEntity));
    Metadata::EntityCont::const_iterator it = metadata.entities().find("Test_entity_123");
    ASSERT_TRUE(it!=metadata.entities().end());
    EXPECT_EQ(1, it->second.groupElement1D.count(123));
}

TEST_F(Metadata_test, write) {
    // write current model to tmp
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_metadata.xml";
    metadata.write(tmp.string());

    // read it
    metadata.clear();
    metadata.read(tmp.string());
    checkSource();
    checkEntity();
}
