SET(HEADER_FILES HbmScalingParameter.h)

SET(SOURCE_FILES HbmScalingParameter.cpp)


add_library(HbmScalingParameter ${HEADER_FILES} ${SOURCE_FILES})

INSTALL (TARGETS HbmScalingParameter DESTINATION lib)
INSTALL (FILES HbmScalingParameter.h DESTINATION include)


add_subdirectory(test)
