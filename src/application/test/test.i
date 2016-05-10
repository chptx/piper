%module test

%include "std_string.i"

%{
#include "gtest/gtest.h"
%}

%inline
%{
void _add_failure_at(std::string const& file_path, unsigned int line_number, std::string message)
{
    ADD_FAILURE_AT(file_path.c_str(), line_number) << message;
}

%}

%pythoncode %{

import inspect

def expect_true(b, message="Test failed"):
    if not b:
        caller = inspect.getframeinfo(inspect.stack()[1][0])
        _add_failure_at(caller.filename, caller.lineno, message);

%}
