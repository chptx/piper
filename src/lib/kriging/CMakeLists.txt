find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()


SET(HEADER_FILES krigingdeformation.h 
		KrigingPiperInterface.h
                IntermediateTargetsInterface.h
		CtrlPtLoader.h)

SET(SOURCE_FILES krigingdeformation.cpp 
		KrigingPiperInterface.cpp
                IntermediateTargetsInterface.cpp
		CtrlPtLoader.cpp)

set(SWIG_FILES
    kriging.i
)
        
IF(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2 -fPIC")
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
ENDIF(NOT MSVC)

find_package(VTK 7.0.0 EXACT REQUIRED)
include(${VTK_USE_FILE})

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

add_library(KrigingDeformation ${HEADER_FILES} ${SOURCE_FILES} ${SWIG_FILES})
target_link_libraries(KrigingDeformation vtkSurfaceDistance ${VTK_LIBRARIES})

INSTALL (TARGETS KrigingDeformation DESTINATION lib)
INSTALL (FILES krigingdeformation.h DESTINATION include)



find_package(SWIG 3)
IF(NOT PYTHONLIBS_FOUND)
	find_package(PythonLibs)
endif()
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper.KrigingDeformation python package generation using SWIG")
    include_directories(${PYTHON_INCLUDE_PATH})
    
    find_path(PYTHON_NUMPY_INCLUDE_PATH "numpy/numpyconfig.h" "${PYTHON_INCLUDE_PATH}" "${PYTHON_INCLUDE_PATH}/../Lib/site-packages/numpy/core/include" "/opt/local/Library/Frameworks/Python.framework/Versions/2.7/lib/python2.7/site-packages/numpy/core/include")
    if (DEFINED PYTHON_NUMPY_INCLUDE_PATH)
        message(STATUS "Found numpy headers in ${PYTHON_NUMPY_INCLUDE_PATH}")
        include_directories(${PYTHON_NUMPY_INCLUDE_PATH})
    else()
        message(FATAL_ERROR "python numpy includes were not found, set the PYTHON_NUMPY_INCLUDE_PATH variable")
    endif()
    
    set(SWIG_FILE kriging.i)

    if(MSVC) # hack to be able to fix the (sed command) the SWIG genrated c++ code which MSVC cannot compile
        set(SWIG_OUTPUT_FILE "${CMAKE_SWIG_OUTDIR}/krigingPYTHON_wrap.cxx")
        add_custom_command(OUTPUT ${SWIG_OUTPUT_FILE}
                           COMMAND ${SWIG_EXECUTABLE} -c++ -python -includeall -module KrigingDeformation -outdir ${CMAKE_SWIG_OUTDIR} -o ${SWIG_OUTPUT_FILE} ${CMAKE_SWIG_FLAGS} ${CMAKE_CURRENT_SOURCE_DIR}/${SWIG_FILE} 
                           DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/${SWIG_FILE}
                           COMMENT "Generate and patch kriging python module source file in ${SWIG_OUTPUT_FILE}" )
        add_library(_KrigingDeformation SHARED ${SWIG_OUTPUT_FILE})
        SET_TARGET_PROPERTIES(_KrigingDeformation PROPERTIES COMPILE_FLAGS "-D__WIN32__" SUFFIX ".pyd" RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
        target_link_libraries(_KrigingDeformation ${PYTHON_LIBRARIES} KrigingDeformation hbm)
        
        set(SWIG_MODULE_kriging_REAL_NAME "_KrigingDeformation") # to be compatible with the standard SWIG cmake
    else()
        include(${SWIG_USE_FILE})
    
        set_source_files_properties(${SWIG_FILE} PROPERTIES CPLUSPLUS ON)
        set_source_files_properties(${SWIG_FILE} PROPERTIES SWIG_FLAGS "-includeall")
        swig_add_module(KrigingDeformation python ${SWIG_FILE})
        swig_link_libraries(KrigingDeformation ${PYTHON_LIBRARIES} KrigingDeformation hbm)
        set_target_properties(${SWIG_MODULE_kriging_REAL_NAME} PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SWIG_OUTDIR})
    endif()
    
    install(TARGETS ${SWIG_MODULE_kriging_REAL_NAME} DESTINATION lib/python2.7/site-packages/piper)
    if(UNIX)
        set_target_properties(${SWIG_MODULE_kriging_REAL_NAME} PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../../..")
        set_target_properties(${SWIG_MODULE_kriging_REAL_NAME} PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
    
    install(FILES ${CMAKE_SWIG_OUTDIR}/KrigingDeformation.py DESTINATION lib/python2.7/site-packages/piper)
    
    if(MSVC_IDE)
        add_custom_command(TARGET ${SWIG_MODULE_kriging_REAL_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SWIG_OUTDIR}/$<CONFIGURATION>/" "${CMAKE_SWIG_OUTDIR}/" )
    endif()
    
endif()


add_subdirectory(test)
