#include <memory>
#include <iostream>

#include <boost/filesystem.hpp>

#include "hbm/Metadata.h"

#include "gtest/gtest.h"

using namespace piper::hbm;

class Metadata_test : public ::testing::Test {

protected:

    virtual void SetUp() {
        metadata.reset(new Metadata("data/model_01.xml"));
    }

    void checkSource() {
        EXPECT_TRUE(boost::filesystem::equivalent("data/model_01.dyn", metadata->sourcePath()));
        EXPECT_EQ(piper::hbm::FE_FORMAT::LS_DYNA, metadata->sourceFormat());
    }

    void checkEntity() {
        EXPECT_EQ(1, metadata->entities().size()==1);
        EXPECT_EQ(metadata->entities().end(), metadata->entities().find("Test_entity_does_not_exist"));
        EXPECT_NE(metadata->entities().end(), metadata->entities().find("Test_entity_01"));
        piper::hbm::Entity& test_entity_01 = metadata->findEntity("Test_entity_01")->second;
        EXPECT_TRUE(test_entity_01.groupElement1D.empty());
        EXPECT_EQ(1, test_entity_01.groupElement3D.size());
        EXPECT_NE(test_entity_01.groupElement3D.end(), test_entity_01.groupElement3D.find(7000000));
    }

    std::shared_ptr<Metadata> metadata;

};

TEST_F(Metadata_test, source) {
    checkSource();
}

TEST_F(Metadata_test, entity) {
    checkEntity();
}

TEST_F(Metadata_test, write) {
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_metadata.xml";
    metadata->write(tmp.string());

    metadata.reset(new Metadata(tmp.string()));
    checkSource();
    checkEntity();
}
