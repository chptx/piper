project(pipercommon)

find_package(Qt5 COMPONENTS Core Widgets Qml Quick Concurrent REQUIRED)
IF(NOT PYTHONLIBS_FOUND)
    find_package(PythonLibs REQUIRED)
endif()
include_directories(${PYTHON_INCLUDE_PATH})
link_directories(${SOFA_LIBRARY_DIRS})
include_directories(${SOFA_INCLUDE_DIRS})

set(HEADER_FILES
    init.h
    message.h
    logging.h
    helper.h
    VtkErrorObserver.h
    Context.h # TODO: move it to application/
    memoryUsage.h # TODO: move it to application/
    Project.h
    XMLValidationProcess.h
    ModuleParameter.h
    batch.h
    VtkMouseInteract.h
    VtkDisplayHighlighters.h
    QVTKFramebufferObjectItem.h
    VtkDisplay.h
    MetaViewManager.h
	MetaEditor.h
# Classes to call octave scripts
    OctaveProcess.h
    SpinePredictor.h
    PythonScript.h
    KrigingTargetGenerator.h
    ChildScaling.h
    KrigingDisplay.h
    MetadataQmlProxy.h
    AnthropometryPredictor.h
)

set(SOURCE_FILES
    init.cpp
    message.cpp
    logging.cpp
    helper.cpp
    VtkErrorObserver.cpp
    Context.cpp
    Project.cpp
    XMLValidationProcess.cpp
    ModuleParameter.cpp
    batch_sofaPositioning.cpp
    batch_scalingParameter.cpp
    batch_contourPositioning.cpp
    batch_scaling.cpp
    QVTKFramebufferObjectItem.cpp
    VtkDisplay.cpp
    VtkMouseInteract.cpp
    VtkDisplayHighlighters.cpp
    MetaViewManager.cpp
	MetaEditor.cpp
# Classes to call octave scripts
    OctaveProcess.cpp
    SpinePredictor.cpp
    PythonScript.cpp
    KrigingTargetGenerator.cpp
    ChildScaling.cpp
    KrigingDisplay.cpp
    MetadataQmlProxy.cpp
    AnthropometryPredictor.cpp
)

if(WIN32) # TODO: move it to application/
    list(APPEND SOURCE_FILES memoryUsage_win32.cpp)
else()
    list(APPEND SOURCE_FILES memoryUsage_linux.cpp)
endif()

set(SWIG_FILE app.i)

find_package(SofaSimulation REQUIRED)
find_package(SofaPython REQUIRED)


add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILE})
target_link_libraries(${PROJECT_NAME} ${Boost_LIBRARIES} ${PYTHON_LIBRARIES} Qt5::Core Qt5::OpenGL Qt5::Concurrent Qt5::Gui Qt5::Qml Qt5::Quick SofaSimulationCommon SofaSimulationGraph tinyxml2 anatomyDB hbm SofaPiper SofaPython HbmScalingParameter AnthropoModel contours vtkPIPERFilters)

if(WIN32)
    install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
elseif(UNIX)
    install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif(WIN32)

install(FILES ${HEADER_FILES} DESTINATION include/piper/common)

find_package(SWIG)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.app python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})
    set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
    swig_add_module(app python ${SWIG_FILE})
    swig_link_libraries(app ${PYTHON_LIBRARIES} Qt5::Core ${PROJECT_NAME})
    set_target_properties(${SWIG_MODULE_app_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})

    if(MSVC_IDE)
	    add_custom_command(TARGET ${SWIG_MODULE_app_REAL_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SWIG_OUTDIR}/$<CONFIGURATION>/" "${CMAKE_SWIG_OUTDIR}/" )
    endif()

    install(TARGETS ${SWIG_MODULE_app_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    install(FILES ${CMAKE_SWIG_OUTDIR}/app.py DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_app_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_app_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

add_subdirectory(test)
