#include "hbm/HumanBodyModel.h"
#include "contours/main_repositioning.h"

#include <memory>
#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;
using namespace piper::contours;

std::unique_ptr<HumanBodyModel> hbm_ptr;


class ContoursTest : public::testing::Test{

protected:  // either public or protected cannot be private
	HBM_contours m_hbm;
	virtual void SetUp() {
		m_hbm = repo.readContour("data/contours.txt");
	}

	virtual void TearDown(){

	}
	MainRepositioning repo;
};


// Test with Test Fixture

TEST_F(ContoursTest, testm_hbm_contours){
	// ContoursTest : test case name (test fixture class name)
	// test_m_hbm_contours : test name
	int size_RightFoot = m_hbm.Right_Foot.size();
	EXPECT_EQ(15, size_RightFoot);
	

}
