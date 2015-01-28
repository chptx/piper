#include "hbm/FEModel.h"

#include <vector>

#include "gtest/gtest.h"


TEST(hbm_test,hbm) {
//int main(int argc, char** argv) {

    //std::string modelfile="data/model_01.dyn";
	//std::string modelfile="F:\\Users\\Wan\\DevCpp\\01-PIPER\\piper\\src\\lib\\hbm\\test\\data\\model_01.dyn";
	std::string modelfile="C:\\LAB\\DATA\\user\\j001149\\CppProject\\PIPER\\GIT_PIPER_PROJECT\\piper\\src\\lib\\hbm\\test\\data\\model_01.dyn";
    piper::hbm::FEModel m;
    m.readMesh( piper::hbm::FE_FORMAT::LS_DYNA, modelfile, true);

	ASSERT_TRUE(m.getNbNode() == 32149);
	ASSERT_TRUE(m.getNbElement3D() == 27486);
	ASSERT_TRUE(m.getNbElement2D() == 5931);
	ASSERT_TRUE(m.getNbGroupElements3D() == 5);
	ASSERT_TRUE(m.getNbGroupElements2D() == 5);
    //piper::hbm::Id id=4000008;
    //piper::hbm::Part* part= m.get<piper::hbm::Part>( id);
    //ASSERT_TRUE(part != NULL);
    //EXPECT_EQ("TX_BC_R_Rib01_2D", part->getName());

#ifdef _WIN32
	system("PAUSE");
#endif
//	return 0;
}
