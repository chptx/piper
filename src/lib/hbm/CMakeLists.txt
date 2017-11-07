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
	FEFrame.h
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
    HistoryManager.h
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
	FEFrame.cpp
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
    HistoryManager.cpp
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

find_package(Qt5 COMPONENTS Core Widgets Qml Quick Concurrent OpenGL Sql REQUIRED) #required by VTK
find_package(VTK 7.0.0 EXACT REQUIRED)
include(${VTK_USE_FILE})

add_library(hbm SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
target_link_libraries(hbm tinyxml2 ${Boost_LIBRARIES} ${VTK_LIBRARIES} anatomyDB units)
if(WIN32)
	install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
	install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()
install(FILES ${HEADER_FILES} DESTINATION include/piper/hbm)




find_package(SWIG 3)
IF(NOT PYTHONLIBS_FOUND)
	find_package(PythonLibs)
endif()
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.hbm python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    
    find_path(PYTHON_NUMPY_INCLUDE_PATH "numpy/numpyconfig.h" "${PYTHON_INCLUDE_PATH}" "${PYTHON_INCLUDE_PATH}/../Lib/site-packages/numpy/core/include" "/opt/local/Library/Frameworks/Python.framework/Versions/2.7/lib/python2.7/site-packages/numpy/core/include")
    if (DEFINED PYTHON_NUMPY_INCLUDE_PATH)
        message(STATUS "Found numpy headers in ${PYTHON_NUMPY_INCLUDE_PATH}")
        include_directories(${PYTHON_NUMPY_INCLUDE_PATH})
    else()
        message(FATAL_ERROR "python numpy includes were not found, set the PYTHON_NUMPY_INCLUDE_PATH variable")
    endif()
    
    set(SWIG_FILE hbm.i)

    if(MSVC) # hack to be able to fix the (sed command) the SWIG genrated c++ code which MSVC cannot compile
        set(SWIG_OUTPUT_FILE "${CMAKE_SWIG_OUTDIR}/${PROJECT_NAME}PYTHON_wrap.cxx")
        add_custom_command(OUTPUT ${SWIG_OUTPUT_FILE}
                           COMMAND ${SWIG_EXECUTABLE} -c++ -python -includeall -module ${PROJECT_NAME} -outdir ${CMAKE_SWIG_OUTDIR} -o ${SWIG_OUTPUT_FILE} ${CMAKE_SWIG_FLAGS} ${CMAKE_CURRENT_SOURCE_DIR}/${SWIG_FILE} 
                           COMMAND ${SED_EXECUTABLE} -i -e "s/< enum piper::units::Length >/< piper::units::Length >/g" ${SWIG_OUTPUT_FILE}
                           COMMAND ${SED_EXECUTABLE} -i -e "s/< enum piper::units::Mass >/< piper::units::Mass >/g" ${SWIG_OUTPUT_FILE}
                           COMMAND ${SED_EXECUTABLE} -i -e "s/< enum piper::units::Age >/< piper::units::Age >/g" ${SWIG_OUTPUT_FILE}
                           DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${SWIG_FILE}
                           COMMENT "Generate and patch hbm python module source file in ${SWIG_OUTPUT_FILE}" )
        add_library(_hbm SHARED ${SWIG_OUTPUT_FILE})
        SET_TARGET_PROPERTIES(_hbm PROPERTIES COMPILE_FLAGS "-D__WIN32__" SUFFIX ".pyd" RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
        target_link_libraries(_hbm ${PYTHON_LIBRARIES} ${PROJECT_NAME})
        
        set(SWIG_MODULE_hbm_REAL_NAME "_hbm") # to be compatible with the standard SWIG cmake
    else()
        include(${SWIG_USE_FILE})
    
        set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
        set_source_files_properties(${SWIG_FILE} PROPERTIES SWIG_FLAGS "-includeall")
        swig_add_module(${PROJECT_NAME} python ${SWIG_FILE})
        swig_link_libraries(${PROJECT_NAME} ${PYTHON_LIBRARIES} ${PROJECT_NAME})
        set_target_properties(${SWIG_MODULE_hbm_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    endif()
    
    install(TARGETS ${SWIG_MODULE_hbm_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_hbm_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_hbm_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
    
    install(FILES ${CMAKE_SWIG_OUTDIR}/hbm.py DESTINATION lib/python2.7/site-packages/piper)
    
    if(MSVC_IDE)
        add_custom_command(TARGET ${SWIG_MODULE_hbm_REAL_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SWIG_OUTDIR}/$<CONFIGURATION>/" "${CMAKE_SWIG_OUTDIR}/" )
    endif()
    
endif()

if(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2")
endif(NOT MSVC)

add_subdirectory(test)

