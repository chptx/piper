#include <boost/filesystem.hpp>

#include "gtest/gtest.h"
#include "TestHelper.h"

#include "meshoptimizer/meshOptimizerInterface.h"
#include "hbm/HumanBodyModel.h"

#include <algorithm>

using namespace piper;

class meshOptimizerInteface_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        hbm.setSource("../../../../share/formatrules/Formatrules_LSDyna_Fixed.pfr", "data/data_test_quality_3.pmr", "data/data_test_quality_3.dyn", "mm");
        myInterface.reset();
        myInterface.setMetric(meshoptimizer::METRIC_TYPE::MESQUITE);
        myInterface.initialize(hbm.fem());
        myInterface.computeMeshQuality();
        //m_threshold[meshoptimizer::QualityMetrics::MESQUITE_Inverted] = 1;
        m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = 1;
        //
        idgcheck = *hbm.metadata().entity("Entity_3").groupElement3D.begin();
    }


    void checkLowQualityGroup() {
        hbm::VId vidg;
        hbm::VId vidignore;
        std::vector<std::vector<int>> numbelem; 
        myInterface.identifyLowQualityGroup(m_threshold, vidg, numbelem, vidignore);
        EXPECT_EQ(idgcheck, vidg[0]);
    }

    void checkOptimSkin() {
        hbm::VId vidSkin = hbm.metadata().entity("Skin").getEntityNodesIds(hbm.fem());
        EXPECT_EQ(vidSkin.size(), 26);
        hbm::Id idncheck, idfe;
        std::string key, idstr;
        hbm.fem().getInfoId<hbm::Node>(vidSkin.at(0), key, idfe, idstr);
        EXPECT_EQ(idfe, 51);
        hbm.fem().getInfoId<hbm::Node>(vidSkin.at(5), key, idfe, idstr);
        EXPECT_EQ(idfe, 74);
        hbm.fem().getInfoId<hbm::Node>(vidSkin.at(15), key, idfe, idstr);
        EXPECT_EQ(idfe, 55);
        //
        hbm::Id idnodecoord;
        hbm.fem().getCorrespondingId<hbm::Node>(idnodecoord, "*NODE", 71);
        hbm::Coord coordbefore = hbm.fem().get<hbm::Node>(idnodecoord)->get();
        std::vector<meshoptimizer::QualityMetrics> metrics;
        metrics.push_back(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
        myInterface.optimizeMeshQuality(idgcheck, vidSkin, metrics);
        hbm::Coord coordafter = hbm.fem().get<hbm::Node>(idnodecoord)->get();
        std::cout << coordbefore << std::endl;
        std::cout << coordafter << std::endl;

        EXPECT_NEAR(coordbefore[0], coordafter[0],1e-6);
        EXPECT_NEAR(coordbefore[1], coordafter[1], 1e-6);
        EXPECT_NEAR(coordbefore[2], coordafter[2], 1e-6);

    }





    hbm::HumanBodyModel hbm;
    hbm::FEModel femodel;
    meshoptimizer::meshOptimizerInterface myInterface;
    std::map<meshoptimizer::QualityMetrics, double> m_threshold;
    hbm::Id idgcheck;
    int numelemcheck;
};


TEST_F(meshOptimizerInteface_test, test_improveskin) {
    checkLowQualityGroup();
    checkOptimSkin();
}
