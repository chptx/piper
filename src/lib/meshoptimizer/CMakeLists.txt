cmake_minimum_required(VERSION 2.8.12)
project(meshoptimizer)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

SET(HEADER_FILES meshOptimizerInterface.h
	meshOptimizer.h
	MeshMesquiteTag.h
	meshQualityAbstract.h
	meshQualityVTK.h
	meshQualityMesquite.h
	meshDamageDetector.h)

SET(SOURCE_FILES meshOptimizerInterface.cpp 
	meshOptimizer.cpp
	MeshMesquiteTag.cpp
    meshQualityAbstract.cpp
	meshQualityVTK.cpp
	meshQualityMesquite.cpp
	meshDamageDetector.cpp)

find_package(VTK 6.2 REQUIRED)
include(${VTK_USE_FILE})


find_package(Mesquite REQUIRED)
include_directories(${Mesquite_INCLUDE_DIRS})
link_directories(${Mesquite_LIBRARY_DIRS})

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME}  hbm ${Mesquite_LIBRARIES} ${VTK_LIBRARIES} anatomyDB)
if(WIN32)
	install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
	install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()
install(FILES ${HEADER_FILES} DESTINATION include/piper/meshOptimizer)

add_subdirectory(test)
add_dependencies(${PROJECT_NAME} anatomyDB)
add_dependencies(${PROJECT_NAME} copyAnatomyDb)