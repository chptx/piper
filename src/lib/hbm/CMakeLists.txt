project(hbm)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

set(HEADER_FILES
    Landmark.h
    ControlPoint.h
    Entity.h
    Metadata.h
    HumanBodyModel.h
	Element.h
	Element.inl
    FEModel.h
    FEModel.inl
	Group.h
	Helper.h
	MeshComponent.h
	MeshComponent.inl
	MeshComponentContainer.h
	MeshComponentContainer.inl
	MeshComponentIdName.h
	MeshDefState.h
	Node.h
    xmlTools.h
	ParserHelper.h
	ParserHelper.inl
	ParserContext.h
	ParserContext.inl
	ParserModelDescription.h
	ParserModelFile.h
	ParserFormatRule.h
	Frame.h
	IdGenerator.h
	IdRegistrator.h
	IdRegistrator.inl
    types.h
	FEModelParameter.h
	EntityJoint.h
    EntityContact.h
	Contour.h
	EnvironmentModels.h
    target.h
	EnvironmentModel.h
	HbmParameter.h
	FEModelVTK.h
	ModCoord.h
	BaseMetadata.h
    GenericMetadata.h
    History.h
    History.inl
    AnthropoMetadata.h
    contourCLbr.h
    contourCLj.h
    contourCL.h
    apriorKnowledge.h
    VtkSelectionTools.h
)

set(SOURCE_FILES
    Landmark.cpp
    ControlPoint.cpp
    Entity.cpp
    Metadata.cpp
    HumanBodyModel.cpp
	Element.cpp
    FEModel.cpp
	Group.cpp
	Helper.cpp
	MeshDefState.cpp
	Node.cpp
    xmlTools.cpp
	ParserHelper.cpp
	ParserContext.cpp
	ParserModelDescription.cpp
	ParserModelFile.cpp
	ParserFormatRule.cpp
	Frame.cpp
	FEModelParameter.cpp
	IdRegistrator.cpp
	EntityJoint.cpp
    EntityContact.cpp
	Contour.cpp
	EnvironmentModels.cpp
    target.cpp
	EnvironmentModel.cpp
	HbmParameter.cpp
	FEModelVTK.cpp
    ModCoord.cpp
    BaseMetadata.cpp
    GenericMetadata.cpp
    IdGenerator.cpp
    AnthropoMetadata.cpp
    contourCLbr.cpp
    contourCLj.cpp
    contourCL.cpp
    apriorKnowledge.cpp
    VtkSelectionTools.cpp
)

set(SWIG_FILES
    hbm.i
)

find_package(VTK 7.0 REQUIRED)
include(${VTK_USE_FILE})

add_library(hbm SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
target_link_libraries(hbm tinyxml2 ${Boost_LIBRARIES} ${VTK_LIBRARIES} anatomyDB units)
if(WIN32)
	install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
	install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()
install(FILES ${HEADER_FILES} DESTINATION include/piper/hbm)




find_package(SWIG)
IF(NOT PYTHONLIBS_FOUND)
	find_package(PythonLibs)
endif()
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.hbm python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    if(WIN32)
        include_directories(${PYTHON_INCLUDE_PATH}/../Lib/site-packages/numpy/core/include)
    endif()
    include(${SWIG_USE_FILE})

    set_source_files_properties(hbm.i PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(hbm.i PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(hbm python hbm.i)
    swig_link_libraries(hbm ${PYTHON_LIBRARIES} hbm)
    set_target_properties(${SWIG_MODULE_hbm_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_hbm_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/hbm.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_hbm_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_hbm_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(MSVC)
    add_definitions(/arch:SSE2)
else()
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2")
endif()

add_subdirectory(test)

