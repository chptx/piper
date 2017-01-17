cmake_minimum_required(VERSION 2.8.12)
project(SofaPiper)

set(SOFAPIPER_MAJOR_VERSION 0)
set(SOFAPIPER_MINOR_VERSION 1)
set(SOFAPIPER_VERSION ${SOFAPIPER_MAJOR_VERSION}.${SOFAPIPER_MINOR_VERSION})

find_package(Boost COMPONENTS filesystem REQUIRED) # when piper will have modern cmake, this will be specified in "imported targets"
include_directories(${Boost_INCLUDE_DIR})

if(NOT MSVC)
    add_definitions(-fpermissive) # TODO: remove this
endif()

find_package(VTK REQUIRED)
include(${VTK_USE_FILE})

set(HEADER_FILES
    initPlugin.h
    PiperMeshLoader.h
    PiperExporter.h
    PiperExporter.inl
#    PiperVisualModelImpl.h
#    PiperOglModel.h
#    meshQualityMapping/ScaledJacobianMapping.h
#    meshQualityMapping/ScaledJacobianMapping.inl
#    visu/DataDisplayTopo.h
    MeshPiper.h
    generateRigid.h
    tools.h
)

set(SOURCE_FILES
    initPlugin.cpp
    PiperMeshLoader.cpp
    PiperExporter.cpp
#    PiperVisualModelImpl.cpp
#    PiperOglModel.cpp
#    meshQualityMapping/ScaledJacobianMapping.cpp
#    visu/DataDisplayTopo.cpp
    MeshPiper.cpp
    generateRigid.cpp
    tools.cpp
)

set(PYTHON_FILES
    python/SofaPiper/__init__.py
    python/SofaPiper/sml.py
    python/SofaPiper/tools.py
)

set(SWIG_FILES
    piperSofa.i
)

set(README_FILES
    SofaPiper.txt
)

find_package(Qt5 COMPONENTS Core Qml REQUIRED PATHS "${SOFA-EXTERNAL_QT5_PATH}")

find_package(SofaFramework REQUIRED)
find_package(SofaBase REQUIRED)
find_package(SofaSimulation REQUIRED)
find_package(SofaGeneral REQUIRED)

# Config files and install rules for pythons scripts
sofa_set_python_directory(${PROJECT_NAME} "python")
# copy the python config file to sofa in install dir
file(COPY "${CMAKE_BINARY_DIR}/etc/sofa/python.d/${PROJECT_NAME}" DESTINATION "${SOFA_ROOT}/etc/sofa/python.d/")

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${README_FILES} ${PYTHON_FILES} ${SWIG_FILES})
target_link_libraries(${PROJECT_NAME} hbm SofaSimulationTree SofaSimulationCommon SofaBaseVisual SofaOpenglVisual SofaBaseTopology SofaCore SofaHelper SofaDefaultType)

target_include_directories(${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>")
target_include_directories(${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>")
set_target_properties(${PROJECT_NAME} PROPERTIES DEBUG_POSTFIX "_d")
set_target_properties(${PROJECT_NAME} PROPERTIES VERSION ${SOFAPIPER_VERSION})

qt5_use_modules(${PROJECT_NAME} Core Qml)

add_definitions("-DSOFA_BUILD_SOFAPIPER")

find_package(SWIG)
find_package(PythonLibs)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.sofa python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})

    set_source_files_properties(piperSofa.i PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(piperSofa.i PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(sofa python piperSofa.i)
    swig_link_libraries(sofa ${PYTHON_LIBRARIES} ${PROJECT_NAME})
    set_target_properties(${SWIG_MODULE_sofa_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})

    if(MSVC_IDE)
	    add_custom_command(TARGET ${SWIG_MODULE_sofa_REAL_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SWIG_OUTDIR}/$<CONFIGURATION>/" "${CMAKE_SWIG_OUTDIR}/" )
    endif()

    install(TARGETS ${SWIG_MODULE_sofa_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/sofa.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_sofa_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_sofa_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

## install rules
if(WIN32)
    install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
    install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()

## Install rules for the resources
install(DIRECTORY examples/ DESTINATION share/sofa/plugins/${PROJECT_NAME})
