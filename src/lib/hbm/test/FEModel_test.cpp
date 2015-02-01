#include "hbm/FEModel.h"

#include <vector>

#include "gtest/gtest.h"


TEST(FEModel_test,hbm) {
	std::string direct="F:/Users/Wan/DevCpp/01-PIPER/piper/piper/src/lib/hbm/test/";
    std::string modelfile=direct+"data/model_01.dyn";
    piper::hbm::FEModel m;
    m.readMesh( piper::hbm::FE_FORMAT::LS_DYNA, modelfile, true);

	ASSERT_TRUE(m.getNbNode() == 32149);
	ASSERT_TRUE(m.getNbElement3D() == 27486);
	ASSERT_TRUE(m.getNbElement2D() == 5931);
	ASSERT_TRUE(m.getNbGroupElements3D() == 5);
	ASSERT_TRUE(m.getNbGroupElements2D() == 5);

	m.writeModel(direct+"data/model_01.vtu");
	m.readModel(direct+"data/model_01.vtu");

	ASSERT_TRUE(m.getNbNode() == 32149);
	ASSERT_TRUE(m.getNbElement3D() == 27486);
	ASSERT_TRUE(m.getNbElement2D() == 5931);
	ASSERT_TRUE(m.getNbGroupElements3D() == 5);
	ASSERT_TRUE(m.getNbGroupElements2D() == 5);

	piper::hbm::FEModel mm;
	mm.readModel( direct+"data/model_01.vtu");

	ASSERT_TRUE(mm.getNbNode() == 32149);
	ASSERT_TRUE(mm.getNbElement3D() == 27486);
	ASSERT_TRUE(mm.getNbElement2D() == 5931);


	system("PAUSE");
}
