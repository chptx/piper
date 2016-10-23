#ifndef TESTHELPER_H
#define TESTHELPER_H

#pragma warning(push, 0) // disable all warnings from gtest
#include "gtest/gtest.h"
#pragma warning(pop)

#include <vector>

template<typename T>
::testing::AssertionResult VectorMatch(const std::vector<T>& expected,
									   const std::vector<T>&  actual) {
										   size_t size =  expected.size();
										   for (size_t i(0); i < size; ++i){
											   if (expected[i] != actual[i]){
												   return ::testing::AssertionFailure() << "actual[" << i
													   << "] (" << actual[i] << ") != expected[" << i
													   << "] (" << expected[i] << ")";
											   }
										   }

										   return ::testing::AssertionSuccess();
}


#endif