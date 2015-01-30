#include "hbm/FEModel.h"

#include <vector>

#include "gtest/gtest.h"


TEST(FEModel_test,hbm) {
    std::string modelfile="data/model_01.dyn";
    piper::hbm::FEModel m;
    m.readMesh( piper::hbm::FE_FORMAT::LS_DYNA, modelfile, true);
	m.writeModel("data/model_01.vtu");

	ASSERT_TRUE(m.getNbNode() == 32149);
	ASSERT_TRUE(m.getNbElement3D() == 27486);
	ASSERT_TRUE(m.getNbElement2D() == 5931);
	ASSERT_TRUE(m.getNbGroupElements3D() == 5);
	ASSERT_TRUE(m.getNbGroupElements2D() == 5);

}
