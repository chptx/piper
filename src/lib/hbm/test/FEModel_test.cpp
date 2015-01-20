#include "hbm/FEModel.h"

#include <vector>

#include "gtest/gtest.h"


TEST(hbm_test,hbm) {
	std::string modelfile="C:\\LAB\\DATA\\user\\j001149\\CppProject\\PIPER\\GIT_PIPER_PROJECT\\model\\GHBM\\lsdyna\\GHBM_FixedFormat\\GHBMC_M50-O_v4-1-1_2013-09-01\\GHBMC_M50-O_Main.dyn";
	piper::hbm::FEmodel m;
	m.readMesh( piper::hbm::FE_FORMAT::LS_DYNA, modelfile, true);
	m.printSummary();
	piper::hbm::Id id=4000008;
	piper::hbm::Part* testgetpart= m.get<piper::hbm::Part>( id);
    ASSERT_TRUE(testgetpart != NULL);
	testgetpart->print();
}
