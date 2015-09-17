#
# Sofa integration in piper
# This scripts sets the variables:
#   SOFA_LIBRARY_DIRS, SOFA_INCLUDE_DIRS and SOFA_LIBRARIES variables to be used to compile targets
# If SOFA_USE_EXTERNAL is set, targets are created :
#   sofa-update, sofa-clean
# to update piper sofa header/python/libs from the given SOFA_SRC and SOFA_BUILD
#
# /!\ For your targets depending on sofa, it is advised to make them depend on sofa-update
#

set(SOFA_BUILD "" CACHE PATH "path to sofa build")
set(SOFA_SRC "" CACHE PATH "path to sofa source")

set(SOFA_USE_EXTERNAL False CACHE BOOL "Use the specified Sofa install (yes/no)")

set(SOFA_VERSION_NUM "1_0" CACHE VERSION "sofa version number")

set(SOFA_USE_FLOAT True CACHE BOOL "set this if sofa was compiled with SOFA_USE_FLOAT option")
set(SOFA_USE_DOUBLE False CACHE BOOL "set this if sofa was compiled with SOFA_USE_DOUBLE option")
set (SOFA_DEBUG_LIBS_AVAILABLE False CACHE BOOL "set this if you have compiled sofa libs in debug, unset it if you dont and want to run piper app in debug without sofa")
if(SOFA_DEBUG_LIBS_AVAILABLE)
   add_definitions(-DSOFA_DEBUG_LIBS_AVAILABLE)
endif()
set(SOFA_BUILD_SUFFIX "" CACHE STRING "sofa build suffix (d=debug, rd=ReleaseWithDebugInfo, default=Relase/minSizeRelease)")
if(NOT SOFA_BUILD_SUFFIX STREQUAL "d" AND NOT SOFA_BUILD_SUFFIX STREQUAL "rd"  AND NOT SOFA_BUILD_SUFFIX STREQUAL "")
	set(SOFA_BUILD_SUFFIX "")
endif()

set(SOFA_EXTLIBS_DIR ${CMAKE_SOURCE_DIR}/extlibs/sofa)

set(SOFA_EXTLIBS_INCLUDE_DIR ${SOFA_EXTLIBS_DIR}/include)
if(UNIX)
    set(SOFA_EXTLIBS_LIB_DIR ${SOFA_EXTLIBS_DIR}/lib/${CMAKE_LIBRARY_ARCHITECTURE}) #will be a problem with sofa compiled for other target machine 
elseif(WIN32)
    set(SOFA_EXTLIBS_LIB_DIR ${SOFA_EXTLIBS_DIR}/lib/${CMAKE_SYSTEM_NAME}/${CMAKE_SYSTEM_PROCESSOR}) #will be a problem with sofa compiled for other target machine
endif()
set(SOFA_EXTLIBS_PYTHON_DIR ${SOFA_EXTLIBS_DIR}/lib/python/dist-packages/sofa)

set(SOFA_VERSION_NUM "1_0" CACHE VERSION "sofa version number")
set(SOFA_BUILD_SUFFIX "" CACHE STRING "sofa build suffix (d=debug, rd=ReleaseWithDebugInfo, default=Relase/minSizeRelease)")
if(NOT SOFA_BUILD_SUFFIX STREQUAL "d" AND NOT SOFA_BUILD_SUFFIX STREQUAL "rd"  AND NOT SOFA_BUILD_SUFFIX STREQUAL "")
    set(SOFA_BUILD_SUFFIX "")
endif()

set(SOFA_INCLUDE_DIRS
    ${SOFA_EXTLIBS_INCLUDE_DIR}/framework
    ${SOFA_EXTLIBS_INCLUDE_DIR}/modules
    ${SOFA_EXTLIBS_INCLUDE_DIR}/applications
    ${SOFA_EXTLIBS_INCLUDE_DIR}/applications/plugins
    ${SOFA_EXTLIBS_INCLUDE_DIR}/applications-dev/plugins
    ${SOFA_EXTLIBS_INCLUDE_DIR}/extlibs/tinyxml
)



if(WIN32)
    set(SOFA_LIBRARY_DIRS ${SOFA_EXTLIBS_LIB_DIR})
elseif(UNIX)
    set(SOFA_LIBRARY_DIRS ${CMAKE_BINARY_DIR}/lib)
endif(WIN32)

# required libraries for piper
set(SOFA_LIBRARIES 
    SofaSimulationGraph
    SofaGuiCommon
    SofaHelper
)
#if(UNIX)
    LIST(APPEND SOFA_LIBRARIES SofaPython SofaSimulationCommon SofaSimulationGraph SofaCore)
#endif(UNIX)

# required plugins for piper
set(SOFA_PLUGINS 
    SofaPython
    Anatomy 
    ContactMapping
    BranchingImage 
    Compliant 
    Flexible 
    image
    SofaQtQuickGUI
    SofaPiper
)

# to reduce memory consumption Sofa is compiled using USE_FLOAT
if(SOFA_USE_DOUBLE)
add_definitions(-DSOFA_DOUBLE)
elseif(SOFA_USE_FLOAT)
add_definitions(-DSOFA_FLOAT)
endif()

#
# rename SOFA_LIBRARIES with version number and build suffix and debug version (windows only ?)
#
if(WIN32) 
    set(temp_SOFA_LIBRARIES)
    foreach( sofa_lib_i ${SOFA_LIBRARIES})
        if(SOFA_DEBUG_LIBS_AVAILABLE)
            LIST(APPEND temp_SOFA_LIBRARIES optimized ${sofa_lib_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX} debug ${sofa_lib_i}_${SOFA_VERSION_NUM}d)
        else()
            LIST(APPEND temp_SOFA_LIBRARIES ${sofa_lib_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX})
        endif()
    endforeach()
    set(SOFA_LIBRARIES ${temp_SOFA_LIBRARIES})
 #   LIST(APPEND SOFA_LIBRARIES optimized SofaPython_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX} debug SofaPython_${SOFA_VERSION_NUM}d${CMAKE_SHARED_LIBRARY_SUFFIX})
else(WIN32)
    set(temp_SOFA_LIBRARIES)
    foreach( sofa_lib_i ${SOFA_LIBRARIES})
        LIST(APPEND temp_SOFA_LIBRARIES ${sofa_lib_i}${SOFA_BUILD_SUFFIX})
    endforeach()
    set(SOFA_LIBRARIES ${temp_SOFA_LIBRARIES})
endif(WIN32)

#
# have a variable with plugins full path 
#
SET(SOFA_PLUGINS_FULLPATH)
if(WIN32)
	foreach( sofa_plugin_i ${SOFA_PLUGINS})
        if(NOT ${SOFA_USE_EXTERNAL} OR EXISTS ${SOFA_BUILD}/bin/${sofa_plugin_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX})
			LIST(APPEND SOFA_PLUGINS_FULLPATH ${SOFA_EXTLIBS_LIB_DIR}/${sofa_plugin_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX})
        endif()
        if(EXISTS ${SOFA_EXTLIBS_LIB_DIR}/${sofa_plugin_i}_${SOFA_VERSION_NUM}d${CMAKE_SHARED_LIBRARY_SUFFIX} OR EXISTS ${SOFA_BUILD}/bin/${sofa_plugin_i}_${SOFA_VERSION_NUM}d${CMAKE_SHARED_LIBRARY_SUFFIX})
			LIST(APPEND SOFA_PLUGINS_FULLPATH ${SOFA_EXTLIBS_LIB_DIR}/${sofa_plugin_i}_${SOFA_VERSION_NUM}d${CMAKE_SHARED_LIBRARY_SUFFIX})
        endif()
	endforeach()
elseif(UNIX)
	foreach( sofa_plugin_i ${SOFA_PLUGINS})
        if(NOT ${SOFA_USE_EXTERNAL} OR EXISTS ${SOFA_BUILD}/lib/${sofa_plugin_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
            LIST(APPEND SOFA_PLUGINS_FULLPATH ${SOFA_EXTLIBS_LIB_DIR}/${sofa_plugin_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
        endif()
	endforeach()
endif()


message(STATUS "Using Sofa")

if(${SOFA_USE_EXTERNAL})
    #
    # copy external sofa headers to extlib/sofa
    # copy external sofa python/libs to extlib/sofa and to CMAKE_BINARY_DIR
    #
    if(NOT EXISTS ${SOFA_BUILD} OR NOT EXISTS ${SOFA_SRC})
        message(FATAL_ERROR "Set valid SOFA_BUILD and SOFA_SRC")
    endif(NOT EXISTS ${SOFA_BUILD} OR NOT EXISTS ${SOFA_SRC})

    message(STATUS "  Sofa piper updated from header/python: ${SOFA_SRC} lib: ${SOFA_BUILD}")
    
    # sofa headers
    add_custom_target(sofa-header-copy
        COMMENT "[sofa] copy headers from ${SOFA_SRC}"
    )
    add_custom_target(sofa-header-clean
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${SOFA_EXTLIBS_INCLUDE_DIR}
        COMMENT "[sofa] remove headers from ${SOFA_EXTLIBS_INCLUDE_DIR}"
    )

    file(GLOB_RECURSE SOFA_HEADERS RELATIVE ${SOFA_SRC}
        ${SOFA_SRC}/framework/*.h ${SOFA_SRC}/framework/*.inl
        ${SOFA_SRC}/modules/*.h ${SOFA_SRC}/modules/*.inl
        ${SOFA_SRC}/applications/sofa/*.h ${SOFA_SRC}/applications/sofa/*.inl
        ${SOFA_SRC}/applications/plugins/SofaPython/*.h
        ${SOFA_SRC}/applications-dev/plugins/SofaQtQuickGUI/*.h
    )
    list(APPEND SOFA_HEADERS extlibs/tinyxml/tinyxml.h)
    foreach(HEADER ${SOFA_HEADERS})
        add_custom_command(TARGET sofa-header-copy
            PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_SRC}/${HEADER} ${SOFA_EXTLIBS_INCLUDE_DIR}/${HEADER}
        )
    endforeach(HEADER)

    # sofa libs
    add_custom_target(sofa-libs-copy
        COMMENT "[sofa] copy libraries from ${SOFA_BUILD}"
    )
    add_custom_target(sofa-libs-clean
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${SOFA_EXTLIBS_INCLUDE_DIR}
        COMMENT "[sofa] remove libraries from ${SOFA_EXTLIBS_LIB_DIR}"
    )
    if(UNIX)
        file(GLOB SOFA_LIBS RELATIVE ${SOFA_BUILD}/lib ${SOFA_BUILD}/lib/*.so)
        foreach(LIB ${SOFA_LIBS})
            add_custom_command(TARGET sofa-libs-copy
                PRE_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/lib/${LIB} ${SOFA_EXTLIBS_LIB_DIR}/${LIB}
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/lib/${LIB} ${CMAKE_BINARY_DIR}/lib/${LIB}
                )
        endforeach(LIB)
    elseif(WIN32)
        file(GLOB SOFA_STATIC_LIBS RELATIVE ${SOFA_BUILD}/lib ${SOFA_BUILD}/lib/*.lib ${SOFA_BUILD}/lib/*.exp)
        foreach(LIB ${SOFA_STATIC_LIBS})
            add_custom_command(TARGET sofa-libs-copy
                PRE_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/lib/${LIB} ${SOFA_EXTLIBS_LIB_DIR}/${LIB}
                )
            if(NOT MSVC_IDE)
                add_custom_command(TARGET sofa-libs-copy
                    PRE_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/lib/${LIB} ${CMAKE_BINARY_DIR}/lib/sofa/${LIB}
                )
            endif(NOT MSVC_IDE)
        endforeach(LIB)
        file(GLOB SOFA_DYNAMIC_LIBS RELATIVE ${SOFA_BUILD}/bin ${SOFA_BUILD}/bin/*.dll ${SOFA_BUILD}/bin/*.pdb)
        foreach(LIB ${SOFA_DYNAMIC_LIBS})
            add_custom_command(TARGET sofa-libs-copy
                PRE_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/bin/${LIB} ${SOFA_EXTLIBS_LIB_DIR}/${LIB}
                )
            if(NOT MSVC_IDE)
                add_custom_command(TARGET sofa-libs-copy
                    PRE_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/bin/${LIB} ${CMAKE_BINARY_DIR}/lib/sofa/${LIB}
                )
            endif(NOT MSVC_IDE)
        endforeach(LIB)
    endif(UNIX)

    # sofa python plugins
    add_custom_target(sofa-python-copy
        COMMENT "[sofa] copy python packages from ${SOFA_SRC}"
    )
    add_custom_target(sofa-python-clean
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${SOFA_EXTLIBS_PYTHON_DIR}
        COMMENT "[sofa] remove python packages from ${SOFA_EXTLIBS_PYTHON_DIR}"
    )

    #FIND sofaplugins python component
    SET(SOFA_PLUGINS_PYTHON_FILES)
    foreach(PLUGIN ${SOFA_PLUGINS})
        FILE(GLOB_RECURSE SOFA_PYTHON_PATH_1 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications/plugins/${PLUGIN}/python/*.py"
                                                                  "${SOFA_SRC}/applications/plugins/${PLUGIN}/python/*.json")
        FILE(GLOB_RECURSE SOFA_PYTHON_PATH_2 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications-dev/plugins/${PLUGIN}/python/*.py"
                                                                  "${SOFA_SRC}/applications-dev/plugins/${PLUGIN}/python/*.json")
        FILE(GLOB SOFA_PYTHON_PATH_3 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications/plugins/${PLUGIN}/*.py")
        FILE(GLOB SOFA_PYTHON_PATH_4 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications-dev/plugins/${PLUGIN}/*.py")
        LIST(APPEND SOFA_PLUGINS_PYTHON_FILES ${SOFA_PYTHON_PATH_1} ${SOFA_PYTHON_PATH_2} ${SOFA_PYTHON_PATH_3} ${SOFA_PYTHON_PATH_4})
    endforeach(PLUGIN)

    foreach(PYTHON_FILE ${SOFA_PLUGINS_PYTHON_FILES})
        add_custom_command(TARGET sofa-python-copy
            PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_SRC}/${PYTHON_FILE} ${SOFA_EXTLIBS_PYTHON_DIR}/${PYTHON_FILE}
#            COMMENT "copy python: ${PYTHON_FILE}"
        )
        if(MSVC_IDE)
            add_custom_command(TARGET sofa-python-copy
                PRE_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_SRC}/${PYTHON_FILE} ${CMAKE_BINARY_DIR}/application/lib/python/dist-packages/sofa/${PYTHON_FILE}
            )         
        elseif(NOT MSVC_IDE)
            add_custom_command(TARGET sofa-python-copy
                PRE_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_SRC}/${PYTHON_FILE} ${CMAKE_BINARY_DIR}/lib/python/dist-packages/sofa/${PYTHON_FILE}
            )           
        endif(MSVC_IDE)
    endforeach(PYTHON_FILE)
    
    # convenient sofa global update target
    add_custom_target(sofa-update)
    add_custom_target(sofa-clean)
    
    add_dependencies(sofa-update sofa-header-copy sofa-libs-copy sofa-python-copy)
    add_dependencies(sofa-clean sofa-header-clean sofa-libs-clean sofa-python-clean)
    
else(${SOFA_USE_EXTERNAL})
    #
    # copy sofa python/libs to CMAKE_BINARY_DIR
    #
    
    # lib
    if(UNIX)
        file(GLOB SOFA_LIBS ${SOFA_EXTLIBS_LIB_DIR}/*.so)
        file(COPY ${SOFA_LIBS} DESTINATION ${CMAKE_BINARY_DIR}/lib)
    elseif(NOT MSVC_IDE)
        foreach( sofa_lib_i ${SOFA_LIBRARIES})
            if(EXISTS ${SOFA_EXTLIBS_LIB_DIR}/${sofa_lib_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
                file(COPY ${SOFA_EXTLIBS_LIB_DIR}/${sofa_lib_i}${CMAKE_SHARED_LIBRARY_SUFFIX} DESTINATION ${CMAKE_BINARY_DIR}/application)
            endif()
        endforeach()
        foreach( sofa_plugin_i ${SOFA_PLUGINS_FULLPATH})
            if(EXISTS ${sofa_plugin_i})
                file(COPY ${sofa_plugin_i} DESTINATION ${CMAKE_BINARY_DIR}/application)
            endif()
        endforeach()
    endif(UNIX)
    
    # python
    if(MSVC_IDE)
        file(COPY ${SOFA_EXTLIBS_PYTHON_DIR} DESTINATION ${CMAKE_BINARY_DIR}/application/lib/python/dist-packages)
    elseif(NOT MSVC_IDE)
        file(COPY ${SOFA_EXTLIBS_PYTHON_DIR} DESTINATION ${CMAKE_BINARY_DIR}/lib/python/dist-packages)
    endif(MSVC_IDE)
endif(${SOFA_USE_EXTERNAL})



#
# install libs
#
if(UNIX)
    file(GLOB SOFA_LIBS ${SOFA_EXTLIBS_LIB_DIR}/*.so)
    install(FILES ${SOFA_LIBS} DESTINATION lib)
elseif(WIN32)
    foreach( sofa_lib_i ${SOFA_LIBRARIES})
        if(EXISTS ${SOFA_EXTLIBS_LIB_DIR}/${sofa_lib_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
            install(FILES ${SOFA_EXTLIBS_LIB_DIR}/${sofa_lib_i}${CMAKE_SHARED_LIBRARY_SUFFIX} DESTINATION bin)
        endif()
    endforeach()
    foreach( sofa_plugin_i ${SOFA_PLUGINS_FULLPATH})
        if(EXISTS ${sofa_plugin_i})
            install(FILES ${sofa_plugin_i} DESTINATION bin)
        endif()
	endforeach()
endif(UNIX)


#
# install python
#
install(DIRECTORY ${SOFA_EXTLIBS_PYTHON_DIR} DESTINATION lib/python/dist-packages)
