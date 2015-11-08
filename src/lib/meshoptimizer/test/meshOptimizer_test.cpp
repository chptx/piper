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
        hbm::Node nd;
        //hbm.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.pfr", "data/data_test_optim.pmr", "data/data_test_optim.dyn", "mm");
        //hbm.fem().writeModel("data/data_test_optim.vtu");
        //myOptimizer.setMesh(hbm.fem());
        //hbm.fem().setMeshDef_INDEX();
        //myOptimizer.optmizeMesh();
        femodel.readModel("data/data_test_optim.vtu");
        myOptimizer.setMesh(femodel);
        femodel.setMeshDef_INDEX();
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
        for (int i = 0; i < myOptimizer.max_vertex_index(); i++)
            EXPECT_EQ((hbm::Id)verticeshandle[i], i);
    }

    void checkMeshVertex() {
        Mesquite2::MsqError err;
        Mesquite2::MsqVertex coordinates;
        const Mesquite2::Mesh::VertexHandle vert_array[1] = { (Mesquite2::Mesh::VertexHandle)(10) };
        myOptimizer.vertices_get_coordinates(vert_array,
            &coordinates, 1, err);
        EXPECT_EQ(femodel.getNode(10).getCoordX(), coordinates.x());
        EXPECT_EQ(femodel.getNode(10).getCoordY(), coordinates.y());
        EXPECT_EQ(femodel.getNode(10).getCoordZ(), coordinates.z());

        coordinates.set(coordinates.x() + 1, coordinates.y() + 2, coordinates.z() + 3);
        myOptimizer.vertex_set_coordinates((Mesquite2::Mesh::VertexHandle)vert_array[0],
            coordinates, err);
        EXPECT_EQ(femodel.getNode(10).getCoordX(), coordinates.x());
        EXPECT_EQ(femodel.getNode(10).getCoordY(), coordinates.y());
        EXPECT_EQ(femodel.getNode(10).getCoordZ(), coordinates.z());
    }

    void checkFixSkin() {
        Mesquite2::MsqError err;
        myOptimizer.set_skin_flags(true, err);
        std::vector<bool> fixed_flag_array;
        std::cout << myOptimizer.max_vertex_index() << std::endl;
        for (int i = 2; i < myOptimizer.max_vertex_index(); i++) {
            fixed_flag_array.clear();
            const Mesquite2::Mesh::VertexHandle vert_array[1] = { (Mesquite2::Mesh::VertexHandle)(i) };
            myOptimizer.vertices_get_fixed_flag(vert_array, fixed_flag_array, 1, err);
            if (i!=27)
                EXPECT_TRUE(fixed_flag_array[0]);
            else
                EXPECT_FALSE(fixed_flag_array[0]);
        }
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


TEST_F(meshoptimizer_test, checkFixSkin) {
    checkFixSkin();
}
//
//TEST_F(meshquality_test, checkScaledJacobian3D) {
//    checkScaledJacobian2D();
//}
//
//TEST_F(meshquality_test, checkShapeSize3D) {
//    checkShapeSize2D();
//}