#include "hbm/Metadata.h"

#include "gtest/gtest.h"

using namespace piper;

class Metadata_test : public ::testing::Test {

protected:

    virtual void SetUp() {
        metadata.read("data/model_01.xml");
    }

    hbm::Metadata metadata;

};

TEST_F(Metadata_test, source) {
    EXPECT_EQ("data/model_01.dyn", metadata.sourcePath());
    EXPECT_EQ(piper::hbm::FE_FORMAT::LS_DYNA, metadata.sourceFormat());
}

TEST_F(Metadata_test, entity) {
    EXPECT_EQ(1, metadata.entities.size()==1);
    EXPECT_EQ(metadata.entities.end(), metadata.entities.find("Test_entity_does_not_exist"));
    EXPECT_NE(metadata.entities.end(), metadata.entities.find("Test_entity_01"));
    piper::hbm::Entity test_entity_01 = metadata.entities["Test_entity_01"];
    EXPECT_TRUE(test_entity_01.groupElement1D.empty());
    EXPECT_EQ(1, test_entity_01.groupElement3D.size());
    EXPECT_NE(test_entity_01.groupElement3D.end(), test_entity_01.groupElement3D.find(7000000));
}
