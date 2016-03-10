project(HbmScalingParameter)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

SET(HEADER_FILES HbmScalingParameter.h)

SET(SOURCE_FILES HbmScalingParameter.cpp)


add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME} hbm)

INSTALL (TARGETS HbmScalingParameter DESTINATION lib)
INSTALL (FILES HbmScalingParameter.h DESTINATION include)


add_subdirectory(test)
