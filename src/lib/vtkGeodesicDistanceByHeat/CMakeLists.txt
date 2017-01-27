cmake_minimum_required(VERSION 2.8.12)
project(vtkGeodesicDistanceByHeat)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()


SET(HEADER_FILES vtkGeodesicDistanceByHeat.h
		 vtkLaplacianPolyData.h
	)

SET(SOURCE_FILES vtkGeodesicDistanceByHeat.cpp
		 vtkLaplacianPolyData.cpp
	)
        
IF(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2 -fPIC")
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
ENDIF(NOT MSVC)

find_package(VTK 7.0 REQUIRED)
include(${VTK_USE_FILE})

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

add_library(vtkGeodesicDistanceByHeat ${HEADER_FILES} ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME}  ${VTK_LIBRARIES})

INSTALL (TARGETS vtkGeodesicDistanceByHeat DESTINATION lib)
INSTALL (FILES vtkGeodesicDistanceByHeat DESTINATION include)

