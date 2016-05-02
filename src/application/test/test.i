%module test

%{
#include "gtest/gtest.h"
%}

%inline
%{
void expect_true(bool b)
{
    EXPECT_TRUE(b);
}

%}
