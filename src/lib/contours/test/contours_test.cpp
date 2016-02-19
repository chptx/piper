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

	virtual void SetUp() {
		HBM_contours m_hbm = repo.readContour("data/contours.txt");
	}

	virtual void TearDown(){

	}
	MainRepositioning repo;
};

TEST(repositioning_test, basic_test){
	
	MainRepositioning repo;

}