project(hbm)

find_package(Boost COMPONENTS system filesystem REQUIRED)
if(Boost_FOUND)
include_directories(${Boost_INCLUDE_DIR})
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
	MeshComponentContainer.h
	MeshComponentContainer.inl
	MeshComponentIdName.h
	MeshDefState.h
	Node.h
	NodeCoord.h
	ReaderLSDyna.h
	ModelWriter.h
	ModelReader.h
    xmlTools.h
	ParserRules.h
	ParserRules.inl
	MathHelper.h
	Frame.h
	Joint.h
	IdGenerator.h
	IdGenerator.inl
    types.h
	FEModelParameter.h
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
	Joint.cpp
	FEModelParameter.cpp
)

add_library(hbm ${HEADER_FILES} ${SOURCE_FILES})

target_link_libraries(hbm tinyxml2 ${Boost_LIBRARIES})

install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)

add_subdirectory(test)

