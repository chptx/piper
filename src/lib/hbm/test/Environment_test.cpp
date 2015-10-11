#include "hbm/EnvironmentModels.h"

#include <vector>

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

#include "TestHelper.h"

using namespace piper::hbm;

class Environment_test : public ::testing::Test {

protected:

	virtual void SetUp() {
		env.addModel("Env_test", "data/env.dyn", "../../../../share/formatrules/Formatrules_LSDyna_Fixed.xml", "mm");
	}
	EnvironmentModels env;

	void check() {
		EXPECT_TRUE(env.isExistingName("Env_test"));
		EXPECT_EQ("mm", env.getEnvironmentModel("Env_test").lengthUnit());
		EXPECT_EQ(30, env.getEnvironmentModel("Env_test").envmodel().getNbNode());
		EXPECT_EQ(0, env.getEnvironmentModel("Env_test").envmodel().getNbElement1D());
		EXPECT_EQ(4, env.getEnvironmentModel("Env_test").envmodel().getNbElement2D());
		EXPECT_EQ(3, env.getEnvironmentModel("Env_test").envmodel().getNbElement3D());
		EXPECT_EQ("mm", env.getEnvironmentModel("Env_test").lengthUnit());
	}

};


TEST_F(Environment_test, addModel) {
	check();
	env.clear();
}

TEST_F(Environment_test, read) {
	env.clear();
	Metadata metadata;
	metadata.read("data/model_env.xml");
	env.read("data/model_env.xml", metadata.modelPath());
	check();
	env.clear();
}

TEST_F(Environment_test, write) {
	env.clear();
	Metadata metadata;
	metadata.read("data/model_env.xml");
	env.read("data/model_env.xml", metadata.modelPath());
	// write current model to tmp
	boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
	tmp /= "piper_hbm_test_EnvModel.xml";
	metadata.write(tmp.string());
	env.writeEnvironmentModelMetadata(tmp.string(), metadata.modelPath());
	env.clear();
	// read it
	env.read(tmp.string(), metadata.modelPath());
	check();
	env.clear();
}