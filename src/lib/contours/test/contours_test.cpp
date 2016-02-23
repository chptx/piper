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
		MainRepositioning repo;
		int size_RightFoot;
		int size_LeftFoot;
		virtual void SetUp() {
			m_hbm = repo.readContour("data/contours.txt");
			size_RightFoot = m_hbm.Right_Foot.size();
			size_LeftFoot = m_hbm.Left_Foot.size();
			//			size_RightFoot = 5;
			}
		virtual void TearDown(){

		}
		HBM_contours m_hbm;
};

// Test with Test Fixture

TEST_F(ContoursTest, test_m_hbm_contours_size){
	/// ContoursTest : test case name (test fixture class name)
	/// test_m_hbm_contours_size : test name
	EXPECT_EQ(15, size_RightFoot);
	EXPECT_EQ(15, size_LeftFoot);
}

TEST_F(ContoursTest, test_m_hbm_contours_empty){
	EXPECT_TRUE(m_hbm.Left_Ankle_to_Calf.size() != 0);
	EXPECT_TRUE(m_hbm.Right_Ankle_to_Calf.size() != 0);

}
