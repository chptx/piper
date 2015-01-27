#include "hbm/FEModel.h"

#include <vector>

#include "gtest/gtest.h"


TEST(hbm_test,hbm) {
    std::string modelfile="data/model_01.dyn";

    piper::hbm::FEModel m;
    m.readMesh( piper::hbm::FE_FORMAT::LS_DYNA, modelfile, true);

    //piper::hbm::Id id=4000008;
    //piper::hbm::Part* part= m.get<piper::hbm::Part>( id);
    //ASSERT_TRUE(part != NULL);
    //EXPECT_EQ("TX_BC_R_Rib01_2D", part->getName());
}
