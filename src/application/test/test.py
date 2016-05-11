
## \addtogroup groupTestAPI Batch test API
## \{

## if \a b is false, add a failure to googletest with \a message
def expect_true(b, message="Test failed"):
    if not b:
        caller = inspect.getframeinfo(inspect.stack()[1][0])
        _add_failure_at(caller.filename, caller.lineno, message);

## \}

