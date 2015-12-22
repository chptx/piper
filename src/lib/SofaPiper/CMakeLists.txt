cmake_minimum_required(VERSION 2.8.12)
project(SofaPiper)

set(SOFAPIPER_MAJOR_VERSION 0)
set(SOFAPIPER_MINOR_VERSION 1)
set(SOFAPIPER_VERSION ${SOFAPIPER_MAJOR_VERSION}.${SOFAPIPER_MINOR_VERSION})

find_package(Boost COMPONENTS filesystem REQUIRED) # when piper will have modern cmake, this will be specified in "imported targets"
include_directories(${Boost_INCLUDE_DIR})

if(NOT MSVC)
    add_definitions(-std=gnu++11 -fpermissive) # TODO: remove this
endif()

link_directories(${PIPER_INSTALL_PREFIX}/lib)

set(HEADER_FILES
    initPlugin.h
    PiperMeshLoader.h
    PiperExporter.h
    PiperExporter.inl
    PiperVisualModelImpl.h
    PiperOglModel.h
    meshQualityMapping/ScaledJacobianMapping.h
    meshQualityMapping/ScaledJacobianMapping.inl
    visu/DataDisplayTopo.h
)

set(SOURCE_FILES
    initPlugin.cpp
    PiperMeshLoader.cpp
    PiperExporter.cpp
    PiperVisualModelImpl.cpp
    PiperOglModel.cpp
    meshQualityMapping/ScaledJacobianMapping.cpp
    visu/DataDisplayTopo.cpp
)

set(PYTHON_FILES
    python/SofaPiper/__init__.py
    python/SofaPiper/sml.py
    python/SofaPiper/tools.py
)

set(README_FILES
    SofaPiper.txt
)

find_package(Qt5 COMPONENTS Core Qml REQUIRED PATHS "${SOFA-EXTERNAL_QT5_PATH}")

find_package(SofaMisc REQUIRED)

# Config files and install rules for pythons scripts
sofa_set_python_directory(${PROJECT_NAME} "python")
# copy the python config file to sofa in install dir
file(COPY "${CMAKE_BINARY_DIR}/etc/sofa/python.d/${PROJECT_NAME}" DESTINATION "${SOFA_ROOT}/etc/sofa/python.d/")

add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${README_FILES} ${PYTHON_FILES})

target_include_directories(${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>")
target_include_directories(${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>")
set_target_properties(${PROJECT_NAME} PROPERTIES DEBUG_POSTFIX "_d")
set_target_properties(${PROJECT_NAME} PROPERTIES VERSION ${SOFAPIPER_VERSION})

qt5_use_modules(${PROJECT_NAME} Core Qml)

add_definitions("-DSOFA_BUILD_SOFAPIPER")

target_link_libraries(${PROJECT_NAME} SofaSimulationTree pipercommon hbm SofaSimulationCommon SofaBaseVisual SofaOpenglVisual SofaBaseTopology SofaCore SofaHelper SofaDefaultType)

## Install rules for the library; CMake package configurations files
# sofa_create_package(${PROJECT_NAME} ${SOFAPIPER_VERSION} ${PROJECT_NAME} ${PROJECT_NAME})

## Install rules for the resources
install(DIRECTORY examples/ DESTINATION share/sofa/plugins/${PROJECT_NAME})
