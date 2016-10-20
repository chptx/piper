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
        hbm.setSource("../formatrules/Formatrules_LSDyna_Fixed.pfr", "meshoptimizer_optim_quality_3.pmr", "meshoptimizer_optim_quality_3.dyn", piper::units::Length::mm);
        myInterface.reset();
        myInterface.setMetric(meshoptimizer::METRIC_TYPE::MESQUITE);
        myInterface.initialize(hbm.fem());
        myInterface.computeMeshQuality();
        //m_threshold[meshoptimizer::QualityMetrics::MESQUITE_Inverted] = 1;
        m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = 1;
        //
        idgcheck = *hbm.metadata().entity("Entity_3").get_groupElement3D().begin();
    }


    void checkLowQualityGroup() {
        hbm::VId vidg;
        hbm::VId vidignore;
        std::vector<std::vector<size_t>> numbelem; 
        myInterface.identifyLowQualityGroup(m_threshold, vidg, numbelem, vidignore);
        EXPECT_EQ(idgcheck, vidg[0]);
    }

    void checkOptimSkin() {
        hbm::VId vidSkin;
        hbm.metadata().entity("Skin").getEntityNodesIds(hbm.fem(), vidSkin);
        EXPECT_EQ(vidSkin.size(), 26);
        hbm::IdKey idncheck, idfe;
        std::string key;
        hbm.fem().getInfoId<hbm::Node>(vidSkin.at(0), key, idfe);
        EXPECT_EQ(idfe.id, 51);
        hbm.fem().getInfoId<hbm::Node>(vidSkin.at(5), key, idfe);
        EXPECT_EQ(idfe.id, 74);
        hbm.fem().getInfoId<hbm::Node>(vidSkin.at(15), key, idfe);
        EXPECT_EQ(idfe.id, 55);
        //
        hbm::NodePtr nd = hbm.fem().get<hbm::Node>( "*NODE", hbm::IdKey(71));
        hbm::Coord coordbefore = nd->get();
        std::vector<meshoptimizer::QualityMetrics> metrics;
        metrics.push_back(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
        myInterface.optimizeMeshQuality(idgcheck, vidSkin, metrics);
        hbm::Coord coordafter = nd->get();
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
