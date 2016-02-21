#include "hbm/HumanBodyModel.h"
#include "contours/main_repositioning.h"

#include <memory>
#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;
using namespace piper::contours;

std::unique_ptr<HumanBodyModel> hbm_ptr;

MainRepositioning repo;



class ContoursTest : public::testing::Test{


protected:  // either public or protected cannot be private
		int size_RightFoot;
		virtual void SetUp() {
			m_hbm = repo.readContour("data/contours.txt");
			size_RightFoot = m_hbm.Right_Foot.size();
//			size_RightFoot = 5;

	}

	virtual void TearDown(){

	}
	HBM_contours m_hbm;


};

// Test with Test Fixture

TEST_F(ContoursTest, testm_hbm_contours){
	// ContoursTest : test case name (test fixture class name)
	// test_m_hbm_contours : test name
	EXPECT_EQ(18, size_RightFoot);


}
