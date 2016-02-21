#include "hbm/HumanBodyModel.h"
#include "contours/main_repositioning.h"

#include <memory>
#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;
using namespace piper::contours;

std::unique_ptr<HumanBodyModel> hbm_ptr;

