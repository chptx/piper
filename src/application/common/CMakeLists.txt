project(piper-common)
IF(NOT PYTHONLIBS_FOUND)
    find_package(PythonLibs REQUIRED)
endif()
include_directories(${PYTHON_INCLUDE_PATH})
link_directories(${SOFA_LIBRARY_DIRS})
include_directories(${SOFA_INCLUDE_DIRS})

set(HEADER_FILES
    message.h
    Context.h
    Project.h
    BatchEngine.h
    XMLValidationProcess.h
    ModuleParameter.h
)

set(SOURCE_FILES
    message.cpp
    Context.cpp
    Project.cpp
    BatchEngine.cpp
    XMLValidationProcess.cpp
    ModuleParameter.cpp
)

set(SWIG_FILES
    common.i
)

find_package(SofaSimulation REQUIRED)

add_library(pipercommon SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
target_link_libraries(pipercommon ${Boost_LIBRARIES} ${PYTHON_LIBRARIES} Qt5::Core Qt5::Concurrent Qt5::Qml SofaSimulationCommon SofaSimulationGraph tinyxml2 hbm)

if(WIN32)
	install(TARGETS pipercommon LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
elseif(UNIX)
	install(TARGETS pipercommon LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif(WIN32)

install(FILES ${HEADER_FILES} DESTINATION include/piper/common)

find_package(SWIG)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.common python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})
    set_source_files_properties(common.i PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(common.i PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(common python common.i)
    swig_link_libraries(common ${PYTHON_LIBRARIES} pipercommon)
    set_target_properties(${SWIG_MODULE_common_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_common_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    if(MSVC)
        install(FILES ${CMAKE_SWIG_OUTDIR}/common.py DESTINATION lib/python2.7/site-packages/piper)
    else(MSVC)
        install(FILES ${CMAKE_SWIG_OUTDIR}/common.py DESTINATION lib/python2.7/site-packages/piper)
    endif(MSVC)
    IF(UNIX)
        set_target_properties(${SWIG_MODULE_common_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_common_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    ENDIF(UNIX)

endif(SWIG_FOUND AND PYTHONLIBS_FOUND)

add_subdirectory(test)
