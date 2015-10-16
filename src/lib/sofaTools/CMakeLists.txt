project(sofaTools)

# sofa
link_directories(${SOFA_LIBRARY_DIRS})
include_directories(${SOFA_INCLUDE_DIRS})

# some sofa header need boost
find_package(Boost REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})

# application/common header need QtCore
find_package(Qt5 COMPONENTS Core Concurrent REQUIRED)

set(HEADER_FILES
    MeshPiper.h
    generateRigid.h
    entity.h
)

set(SOURCE_FILES
    MeshPiper.cpp
    generateRigid.cpp
    entity.cpp
)

set(SWIG_FILES
    sofaTools.i
)

find_package(SofaSimulation REQUIRED)

# RPATH for unix, used at install time to set rpath of executable
if(UNIX)
    set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN")
endif(UNIX)

add_library(sofaTools SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
target_link_libraries(sofaTools SofaSimulationCommon hbm pipercommon)

if(${SOFA_USE_EXTERNAL})
    add_dependencies(sofaTools sofa-update)
endif(${SOFA_USE_EXTERNAL})

if(WIN32)
    install(TARGETS sofaTools LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
    install(TARGETS sofaTools LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()

find_package(SWIG)
find_package(PythonLibs)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.sofa python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})

    set_source_files_properties(sofaTools.i PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(sofaTools.i PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(sofa python sofaTools.i)
    swig_link_libraries(sofa ${PYTHON_LIBRARIES} sofaTools)
    set_target_properties(${SWIG_MODULE_sofa_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_sofa_REAL_NAME} DESTINATION lib/python/dist-packages/piper)
    if(MSVC)
        install(FILES ${CMAKE_SWIG_OUTDIR}/sofa.py DESTINATION lib/python/dist-packages/piper) # TODO python+version
    else(MSVC)
        install(FILES ${CMAKE_SWIG_OUTDIR}/sofa.py DESTINATION lib/python/dist-packages/piper) # TODO python+version
    endif(MSVC)
    IF(UNIX)
        set_target_properties(${SWIG_MODULE_sofa_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_sofa_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    ENDIF(UNIX)

endif(SWIG_FOUND AND PYTHONLIBS_FOUND)
