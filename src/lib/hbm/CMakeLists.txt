find_package(Qt5 COMPONENTS Core REQUIRED)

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
	Part.h
	ReaderLSDyna.h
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
	Part.cpp
	ReaderLSDyna.cpp
)

add_library(hbm ${HEADER_FILES} ${SOURCE_FILES})

target_link_libraries(hbm tinyxml2)
qt5_use_modules(hbm Core)

install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)

# test
add_executable(test_hbm test/FEModel_test.cpp)
target_link_libraries(test_hbm hbm tinyxml2 gtest_main)
add_test(NAME test_hbm WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/test COMMAND test_hbm )
