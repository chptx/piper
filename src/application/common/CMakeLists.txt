project(piper-common)

find_package(PythonLibs REQUIRED)
include_directories(${PYTHON_INCLUDE_PATH})
link_directories(${SOFA_LIBRARY_DIRS})
include_directories(${SOFA_INCLUDE_DIRS})

set(HEADER_FILES
    message.h
    Context.h
    BatchEngine.h
    XMLValidationProcess.h
)

set(SOURCE_FILES
    message.cpp
    Context.cpp
    BatchEngine.cpp
    XMLValidationProcess.cpp
)

set(SWIG_FILES
    common.i
)

add_library(pipercommon SHARED ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
target_link_libraries(pipercommon ${Boost_LIBRARIES} ${PYTHON_LIBRARIES} ${SOFA_LIBRARIES} hbm)
qt5_use_modules(pipercommon Core Gui Concurrent Qml)

if(WIN32)
	install(TARGETS pipercommon LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
	install(TARGETS pipercommon LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()
install(FILES ${HEADER_FILES} DESTINATION include/piper/common)

find_package(SWIG)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.common python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    include_directories(${Qt5Core_INCLUDE_DIRS})
    add_definitions(${Qt5Core_DEFINITIONS})
    include(${SWIG_USE_FILE})

    set_source_files_properties(common.i PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(common.i PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(common python common.i)
    swig_link_libraries(common ${PYTHON_LIBRARIES} pipercommon)
    set_target_properties(${SWIG_MODULE_common_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    install(TARGETS ${SWIG_MODULE_common_REAL_NAME} DESTINATION lib/python/dist-packages/piper)
    if(MSVC)
        install(FILES ${CMAKE_SWIG_OUTDIR}/common.py DESTINATION lib/python/dist-packages/piper) # TODO python+version   
    else(MSVC)
        install(FILES ${CMAKE_SWIG_OUTDIR}/common.py DESTINATION lib/python/dist-packages/piper) # TODO python+version
    endif(MSVC)
    IF(UNIX)
        set_target_properties(${SWIG_MODULE_common_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_common_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    ENDIF(UNIX)

endif(SWIG_FOUND AND PYTHONLIBS_FOUND)
