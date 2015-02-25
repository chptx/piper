project(piper-common)

set(HEADER_FILES
    Context.h
    XMLValidationProcess.h
)

set(SOURCE_FILES
    Context.cpp
    XMLValidationProcess.cpp
)

add_library(pipercommon SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(pipercommon ${Boost_LIBRARIES} hbm)
qt5_use_modules(pipercommon Core Concurrent)

install(TARGETS pipercommon LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)
install(FILES ${HEADER_FILES} DESTINATION include/piper/common)
