//#include "hbm/Metadata.h"
//
//#include "gtest/gtest.h"
//
//using namespace piper;
//
//class MetadataTest : public ::testing::Test {
//
//protected:
//
//    virtual void SetUp() {
//        metadata.read("data/model_01.xml");
//    }
//
//    hbm::Metadata metadata;
//
//};
//
//TEST_F(MetadataTest, source) {
//    EXPECT_EQ("data/model_01.dyn", metadata.source());
//    EXPECT_EQ(piper::hbm::FE_FORMAT::LS_DYNA, metadata.sourceFormat());
//}
