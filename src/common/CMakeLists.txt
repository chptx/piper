
set(HEADER_FILES Context.h)

set(SOURCE_FILES Context.cpp)

include_directories(${Qt5Core_INCLUDE_DIRS})
add_definitions(${Qt5Core_DEFINITIONS})

add_library(common SHARED ${HEADER_FILES} ${SOURCE_FILES})

