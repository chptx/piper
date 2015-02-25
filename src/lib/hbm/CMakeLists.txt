project(hbm)

find_package(Boost COMPONENTS system filesystem REQUIRED)

include_directories(${Boost_INCLUDE_DIR})

# C++11 for unix
if(NOT MSVC)
    add_definitions(-std=gnu++11)
endif()


set(HEADER_FILES
    Landmark.h
    Entity.h
    Metadata.h
    HumanBodyModel.h
	CardLSDyna.h
	Contact.h
	Element.h
	Factory.h
    FEModel.h
    FEModel.inl
	Group.h
	Helper.h
	IMeshComponent.h
	InitRegistration.h
	IReader.h
	MeshComponent.h
	MeshComponent.inl
	MeshComponentContainer.h
	MeshComponentContainer.inl
	MeshComponentIdName.h
	MeshDefState.h
	Node.h
	ReaderLSDyna.h
	ModelWriter.h
	ModelReader.h
    xmlTools.h
	ParserRules.h
	ParserRules.inl
	MathHelper.h
	Frame.h
)

set(SOURCE_FILES
    Landmark.cpp
    Entity.cpp
    Metadata.cpp
    HumanBodyModel.cpp
	CardLSDyna.cpp
	Element.cpp
    FEModel.cpp
	Group.cpp
	Helper.cpp
	IMeshComponent.h
	InitRegistration.cpp
	MeshDefState.cpp
	Node.cpp
	ReaderLSDyna.cpp
	ModelWriter.cpp
	ModelReader.cpp
    xmlTools.cpp
	ParserRules.cpp
	MathHelper.cpp
	Frame.cpp
)

find_package(OpenMP)
if (OPENMP_FOUND)
	add_definitions( -DUSE_OPENMP )
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

add_library(hbm ${HEADER_FILES} ${SOURCE_FILES})

target_link_libraries(hbm tinyxml2 ${Boost_LIBRARIES})

install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)

add_subdirectory(test)

