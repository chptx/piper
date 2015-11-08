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
        //myOptimizer.setMesh(hbm.fem());
        //myOptimizer.optmizeMesh();
        femodel.readModel("data/data_test_optim.vtu");
        myOptimizer.setMesh(femodel);
    }

    void checkMeshOperation() {
        EXPECT_TRUE(3,myOptimizer.get_geometric_dimension());
        std::vector<hbm::Id> elemhandleCheck = { 0, 1, 2, 3, 4, 5, 6, 7};
        std::vector<Mesquite2::Mesh::ElementHandle> elemhandle;
        Mesquite2::MsqError err;
        myOptimizer.get_all_elements(elemhandle, err);
        for (int i = 0; i < 8; i++)
            EXPECT_EQ((hbm::Id)elemhandle[i], elemhandleCheck[i]);
        std::vector<Mesquite2::Mesh::ElementHandle> verticeshandle;
        myOptimizer.get_all_vertices(verticeshandle, err);
        for (int i = 0; i < 27; i++)
            EXPECT_EQ((hbm::Id)verticeshandle[i], i);
    }

    void checkMeshVertex() {
        Mesquite2::MsqError err;
        hbm::Id vert_array[1];
        vert_array[0] = 0;
        double *coordinates = new double[3];
        myOptimizer.vertices_get_coordinates((const Mesquite2::Mesh::VertexHandle*)vert_array,
            (Mesquite2::MsqVertex*) coordinates, 1, err);
        EXPECT_EQ(femodel.getNode(0).getCoordX(), coordinates[0]);
        EXPECT_EQ(femodel.getNode(0).getCoordY(), coordinates[1]);
        EXPECT_EQ(femodel.getNode(0).getCoordZ(), coordinates[2]);

        Mesquite2::Vector3D vv;
        vv.set(coordinates);
        coordinates[0] += 1.0;
        coordinates[1] += 2.0;
        coordinates[2] += 3.0;
        vv.set(coordinates);
        myOptimizer.vertex_set_coordinates((Mesquite2::Mesh::VertexHandle)vert_array[0],
            vv, err);
        EXPECT_EQ(femodel.getNode(0).getCoordX(), coordinates[0]);
        EXPECT_EQ(femodel.getNode(0).getCoordY(), coordinates[1]);
        EXPECT_EQ(femodel.getNode(0).getCoordZ(), coordinates[2]);
    }

    //void checkMeshVertexTopology() {

    //}

    //void checkMeshElementTopology() {

    //}

    hbm::HumanBodyModel hbm;
    hbm::FEModel femodel;
    meshoptimizer::meshOptimizer myOptimizer;

};


TEST_F(meshoptimizer_test, checkMeshOperation) {
    checkMeshOperation();
}

TEST_F(meshoptimizer_test, checkMeshVertex) {
    checkMeshVertex();
}
//
//TEST_F(meshquality_test, checkScaledJacobian3D) {
//    checkScaledJacobian2D();
//}
//
//TEST_F(meshquality_test, checkShapeSize3D) {
//    checkShapeSize2D();
//}