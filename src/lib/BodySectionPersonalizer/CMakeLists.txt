cmake_minimum_required(VERSION 2.8.12)
project(AnthropoModel)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

SET(HEADER_FILES BodySectionPersonalizer.h
    AnthropoModel.h
    AnthropoComponent.h
	BodySectionDimension.h
    BodySegmentDimension.h
    AnthropoTree.h
	)

SET(SOURCE_FILES BodySectionPersonalizer.cpp 
    AnthropoModel.cpp
    AnthropoComponent.cpp
	BodySectionDimension.cpp
    BodySegmentDimension.cpp
    AnthropoTree.cpp)

find_package(VTK 7.0 REQUIRED)
include(${VTK_USE_FILE})




add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME} tinyxml2 hbm ${VTK_LIBRARIES} anatomyDB KrigingDeformation)
if(WIN32)
	install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
	install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()
install(FILES ${HEADER_FILES} DESTINATION include/piper/AnthropoModel)

add_subdirectory(test)
