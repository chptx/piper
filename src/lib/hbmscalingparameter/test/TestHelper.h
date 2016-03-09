#ifndef TESTHELPER_H
#define TESTHELPER_H

#include "gtest/gtest.h"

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

template<typename T>
::testing::AssertionResult VectorMatchNear(const std::vector<T>& expected,
    const std::vector<T>&  actual,double const& precision) {
    size_t size = expected.size();
    for (size_t i(0); i < size; ++i){
        if (std::abs(expected[i] - actual[i])>precision){
            return ::testing::AssertionFailure() << "actual[" << i
                << "] (" << actual[i] << ") != expected[" << i
                << "] (" << expected[i] << ")";
        }
    }

    return ::testing::AssertionSuccess();
}
#endif