cmake_minimum_required(VERSION 2.8.12)
project(vtkPIPERFilters)


SET(HEADER_FILES vtkSurfaceRegistrationPIPER.h
    vtkOBJWriter.h
    vtkLaplacianPolyData.h
    vtkSurfaceDistance.h
	)

SET(SOURCE_FILES vtkSurfaceRegistrationPIPER.cpp
    vtkOBJWriter.cxx
    vtkLaplacianPolyData.cpp
    vtkSurfaceDistance.cpp
	)
        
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

add_library(vtkPIPERFilters ${HEADER_FILES} ${SOURCE_FILES})

target_link_libraries(vtkPIPERFilters ${VTK_LIBRARIES})

INSTALL (TARGETS vtkPIPERFilters DESTINATION lib)
INSTALL (FILES ${HEADER_FILES} DESTINATION include/piper/vtkPIPERFilters)

add_subdirectory(test)
