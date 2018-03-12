find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()


SET(HEADER_FILES krigingdeformation.h 
		KrigingPiperInterface.h
                IntermediateTargetsInterface.h
		CtrlPtLoader.h)

SET(SOURCE_FILES krigingdeformation.cpp 
		KrigingPiperInterface.cpp
                IntermediateTargetsInterface.cpp
		CtrlPtLoader.cpp)
        
IF(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2 -fPIC")
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
ENDIF(NOT MSVC)

find_package(VTK 7.0.0 EXACT REQUIRED)
include(${VTK_USE_FILE})

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

add_library(KrigingDeformation ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(KrigingDeformation vtkSurfaceDistance ${VTK_LIBRARIES})

INSTALL (TARGETS KrigingDeformation DESTINATION lib)
INSTALL (FILES krigingdeformation.h DESTINATION include)


add_subdirectory(test)
