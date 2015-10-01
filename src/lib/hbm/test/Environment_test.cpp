#include "hbm/EnvironmentModels.h"

#include <vector>

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

#include "TestHelper.h"

using namespace piper::hbm;

class Environment_test : public ::testing::Test {

protected:

	virtual void SetUp() {
	}
};


TEST(Environment_test, setEnv) {
	{
		EnvironmentModels env;
		env.addModel("Env0", "data/env.dyn","../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml", "data/model_01_description_LSDyna.xml");
		EXPECT_EQ(30,env.getEnvironmentModel("Env0").envmodel().getNbNode());
		EXPECT_EQ(0, env.getEnvironmentModel("Env0").envmodel().getNbElement1D());
		EXPECT_EQ(4, env.getEnvironmentModel("Env0").envmodel().getNbElement2D());
		EXPECT_EQ(3, env.getEnvironmentModel("Env0").envmodel().getNbElement3D());
		std::string str=Node::infoIds();
		std::cout << "Node : " << Node::getcount() << " - " << Node::getlastId() << std::endl << str << std::endl;

	}
	std::string str=Node::infoIds();
	std::cout << "Node : " << Node::getcount() << " - " << Node::getlastId() << std::endl << str << std::endl;


}