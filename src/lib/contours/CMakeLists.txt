cmake_minimum_required(VERSION 2.8.12)
project(contours)
find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

find_package(VTK REQUIRED)
include(${VTK_USE_FILE})

set(HEADER_FILES
    vector_func.h 
    delaunnay_data_struct.h
    processing_func.h
    delaunnay_func.h
    repo_consts.h
    main_repositioning.h
    lsn.h
    poly34.h
    ContoursHbmInterface.h
    SpaceTransform.h
    ContoursDeformation.h
    ParserContourFile.h
    Joint.h
    Spline.h
    HbmSkeleton.h
    BodyRegion.h
    VtkDelaunay.h
    LineSkeleton.h
    ParseLineSkeleton.h
    ParseContourCL.h
    SpinePredictor.h
    ComputeTarget.h
)

SET(SOURCE_FILES
    vector_func.cpp
    delaunnay_data_struct.cpp
    delaunnay_func.cpp
    main_repositioning.cpp
    processing_func.cpp
    lsn.cpp
    poly34.cpp
    ContoursHbmInterface.cpp  
    SpaceTransform.cpp
    ContoursDeformation.cpp
    ParserContourFile.cpp
    Joint.cpp
    Spline.cpp
    HbmSkeleton.cpp
    BodyRegion.cpp
    VtkDelaunay.cpp
    LineSkeleton.cpp
    ParseLineSkeleton.cpp
    ParseContourCL.cpp
    SpinePredictor.cpp
    ComputeTarget.cpp
)



add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(contours hbm ${Boost_LIBRARIES} )
if(WIN32)
	install(TARGETS contours LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin )
else()
	install(TARGETS contours LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib )
endif()


install(FILES ${HEADER_FILES} DESTINATION include/piper/contours)

IF(MSVC)
    ADD_DEFINITIONS(/arch:SSE2)
else(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2")
ENDIF(MSVC)

add_subdirectory(test)
