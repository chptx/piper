IF(MSVC)
cmake_minimum_required (VERSION 3.1.2)
ELSE(MSVC)
cmake_minimum_required (VERSION 2.8.12)
ENDIF(MSVC)

project(Piper)

# common cmake options

# Enable the organisation in folders for generators that support
# it. (E.g. some versions of Visual Studio have 'solution folders')
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

# C++11 for unix
if(NOT MSVC)
    add_definitions(-std=gnu++11)
endif()

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

#activate parallel build by default for all projects for MSVC
IF(MSVC)
   SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP") 
ENDIF(MSVC)

# define our DEBUG macro
if(CMAKE_BUILD_TYPE MATCHES "Debug")
    add_definitions(-DDEBUG)
endif(CMAKE_BUILD_TYPE MATCHES "Debug")

# python piper package
find_package(SWIG)
find_package(PythonLibs)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper python package")
    file(COPY __init__.py DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/lib/python/dist-packages/piper)
    install(FILES __init__.py DESTINATION lib/python/dist-packages/piper) # TODO python+version
    if(MSVC)
        set(CMAKE_SWIG_OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/lib/python/dist-packages/piper) # @thomasD: you may have to tune this
    else(MSVC)
        set(CMAKE_SWIG_OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/lib/python/dist-packages/piper)
    endif(MSVC)
endif(SWIG_FOUND AND PYTHONLIBS_FOUND)

# redistributed external libs
add_subdirectory(extlibs/tinyxml)

#add_subdirectory(extlibs/gtest)
#include_directories(extlibs/gtest/include)
#enable_testing()

include_directories(extlibs)

# piper libraries
include_directories(lib)
add_subdirectory(lib/hbm)

add_subdirectory(application)

find_package(Doxygen)
if(DOXYGEN_FOUND)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
    add_custom_target(doc
    ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generating API documentation with Doxygen"
    VERBATIM)
endif(DOXYGEN_FOUND)
