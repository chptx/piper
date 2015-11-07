#include <boost/filesystem.hpp>

#include "gtest/gtest.h"
#include "TestHelper.h"

#include "meshoptimizer/meshOptimizer.h"
#include "hbm/HumanBodyModel.h"

using namespace piper;

class meshoptimizer_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        //hbm.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.pfr", "data/data_test_optim.pmr", "data/data_test_optim.dyn", "mm");
        //hbm.fem().writeModel("data/data_test_optim.vtu");
        femodel.readModel("data/data_test_optim.vtu");
        myOptimizer.setMesh(femodel);
    }

    void checkMeshOperation() {
        EXPECT_TRUE(3,myOptimizer.get_geometric_dimension());
        //std::vector<int> elemhandleCheck = { 0, 1, 2, 3, 4, 5, 6, 7};
        //std::vector<Mesquite2::Mesh::ElementHandle> elemhandle;
        //Mesquite2::MsqError err;
        //myOptimizer.get_all_elements(elemhandle, err);
        //EXPECT_TRUE(VectorMatch(elemhandle, elemhandle));

    }

    //void checkMeshVertex() {

    //}

    //void checkMeshVertexTopology() {

    //}

    //void checkMeshElementTopology() {

    //}

    //hbm::HumanBodyModel hbm;
    hbm::FEModel femodel;
    meshoptimizer::meshOptimizer myOptimizer;

};


TEST_F(meshoptimizer_test, checkMeshOperation) {
    checkMeshOperation();
}
//
//TEST_F(meshquality_test, checkShapeSize2D) {
//    checkShapeSize2D();
//}
//
//TEST_F(meshquality_test, checkScaledJacobian3D) {
//    checkScaledJacobian2D();
//}
//
//TEST_F(meshquality_test, checkShapeSize3D) {
//    checkShapeSize2D();
//}