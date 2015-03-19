#
# Sofa integration in piper
# This scripts sets variables:
#   SOFA_LIBRARY_DIRS, SOFA_INCLUDE_DIRS and SOFA_LIBRARIES variables
# If SOFA_SRC and SOFA_BUILD are set, It creates the targets:
#   sofa-header-copy, sofa-header-clean, sofa-libs-copy, sofa-libs-clean
#

set(SOFA_BUILD "" CACHE PATH "path to sofa build")
set(SOFA_SRC "" CACHE PATH "path to sofa source")

set(SOFA_EXTLIBS_DIR ${Piper_SOURCE_DIR}/extlibs/sofa)
set(SOFA_EXTLIBS_INCLUDE_DIR ${SOFA_EXTLIBS_DIR}/include)
set(SOFA_EXTLIBS_LIB_DIR ${SOFA_EXTLIBS_DIR}/lib/${CMAKE_LIBRARY_ARCHITECTURE})
set(SOFA_EXTLIBS_PYTHON_DIR ${SOFA_EXTLIBS_DIR}/lib/python/dist-packages/sofa)

# required librairies for piper
set(SOFA_LIBRARIES 
    SofaGuiCommon
    SofaHelper
)

if(EXISTS ${SOFA_BUILD} AND EXISTS ${SOFA_SRC})
    set(SOFA_LIBRARY_DIRS ${SOFA_BUILD}/lib)
    set(SOFA_INCLUDE_DIRS ${SOFA_SRC}/framework ${SOFA_SRC}/modules ${SOFA_SRC}/applications)
    message(STATUS "Using Sofa from header: ${SOFA_SRC} lib: ${SOFA_BUILD}/lib")
    
    # sofa headers
    add_custom_target(sofa-header-copy
        COMMENT "[sofa] copying headers from ${SOFA_SRC} to ${SOFA_EXTLIBS_INCLUDE_DIR}"
    )
    add_custom_target(sofa-header-clean
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${SOFA_EXTLIBS_INCLUDE_DIR}
        COMMENT "[sofa] removing headers from ${SOFA_EXTLIBS_INCLUDE_DIR}"
    )

    file(GLOB_RECURSE SOFA_HEADERS RELATIVE ${SOFA_SRC}
        ${SOFA_SRC}/framework/*.h ${SOFA_SRC}/framework/*.inl
        ${SOFA_SRC}/modules/*.h ${SOFA_SRC}/modules/*.inl
        ${SOFA_SRC}/applications/sofa/*.h ${SOFA_SRC}/applications/sofa/*.inl
    )
    foreach(HEADER ${SOFA_HEADERS})
        add_custom_command(TARGET sofa-header-copy
            PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_SRC}/${HEADER} ${SOFA_EXTLIBS_INCLUDE_DIR}/${HEADER}
    #         COMMENT "${SOFA_SRC}/${HEADER} -> ${SOFA_EXTLIBS_INCLUDE_DIR}/${HEADER}"
        )
    endforeach(HEADER)

    # sofa libs
    add_custom_target(sofa-libs-copy
        COMMENT "[sofa] copying libraries from ${SOFA_BUILD} to ${SOFA_EXTLIBS_LIB_DIR}"
    )
    add_custom_target(sofa-libs-clean
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${SOFA_EXTLIBS_INCLUDE_DIR}
        COMMENT "[sofa] removing libraries from ${SOFA_EXTLIBS_LIB_DIR}"
    )

    if(UNIX)
        file(GLOB SOFA_LIBS RELATIVE ${SOFA_BUILD}/lib ${SOFA_BUILD}/lib/*.so)
    elseif(MSVC)
        file(GLOB SOFA_LIBS RELATIVE ${SOFA_BUILD}/bin ${SOFA_BUILD}/bin/*.dll)
    endif(UNIX)
    # message("SOFA_BUILD: ${SOFA_BUILD}")
    # message("SOFA_LIBS: ${SOFA_LIBS}")
    foreach(LIB ${SOFA_LIBS})
        add_custom_command(TARGET sofa-libs-copy
            PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_BUILD}/lib/${LIB} ${SOFA_EXTLIBS_LIB_DIR}/${LIB}
    #         COMMENT "${SOFA_BUILD}/lib/${LIB} -> ${SOFA_EXTLIBS_LIB_DIR}/${LIB}"
        )
    endforeach(LIB)

    # sofa python plugins
    # required plugins for piper
    set(SOFA_PLUGINS 
        SofaPython
        Anatomy 
        BranchingImage 
        Compliant 
        Flexible 
        image
        SofaQtQuickGUI
        SofaPiper
    )
    add_custom_target(sofa-python-copy
        COMMENT "[sofa] copying python packages from ${SOFA_BUILD} to ${SOFA_EXTLIBS_PYTHON_DIR}"
    )
    add_custom_target(sofa-python-clean
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${SOFA_EXTLIBS_PYTHON_DIR}
        COMMENT "[sofa] removing python packages from ${SOFA_EXTLIBS_PYTHON_DIR}"
    )

    #FIND sofaplugins python component
    SET(SOFA_PLUGINS_PYTHON_FILES)
    foreach(PLUGIN ${SOFA_PLUGINS})
        FILE(GLOB_RECURSE SOFA_PYTHON_PATH_1 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications/plugins/${PLUGIN}/python/*.py")
        FILE(GLOB_RECURSE SOFA_PYTHON_PATH_2 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications-dev/plugins/${PLUGIN}/python/*.py")
        FILE(GLOB SOFA_PYTHON_PATH_3 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications/plugins/${PLUGIN}/*.py")
        FILE(GLOB SOFA_PYTHON_PATH_4 RELATIVE ${SOFA_SRC} "${SOFA_SRC}/applications-dev/plugins/${PLUGIN}/*.py")
        LIST(APPEND SOFA_PLUGINS_PYTHON_FILES ${SOFA_PYTHON_PATH_1} ${SOFA_PYTHON_PATH_2} ${SOFA_PYTHON_PATH_3} ${SOFA_PYTHON_PATH_4})
    endforeach(PLUGIN)

    foreach(PYTHON_FILE ${SOFA_PLUGINS_PYTHON_FILES})
        add_custom_command(TARGET sofa-python-copy
            PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SOFA_SRC}/${PYTHON_FILE} ${SOFA_EXTLIBS_PYTHON_DIR}/${PYTHON_FILE}
        )
    endforeach(PYTHON_FILE)
    
else(EXISTS ${SOFA_BUILD} AND EXISTS ${SOFA_SRC})
    set(SOFA_LIBRARY_DIRS ${SOFA_EXTLIBS_LIB_DIR})
    set(SOFA_INCLUDE_DIRS ${SOFA_EXTLIBS_INCLUDE_DIR}/framework ${SOFA_EXTLIBS_INCLUDE_DIR}/modules ${SOFA_EXTLIBS_INCLUDE_DIR}/applications)
    message(STATUS "Using Sofa from header: ${SOFA_EXTLIBS_INCLUDE_DIR} lib: ${SOFA_EXTLIBS_LIB_DIR}")
endif(EXISTS ${SOFA_BUILD} AND EXISTS ${SOFA_SRC})

# copy / install libs
if(UNIX)
    file(GLOB SOFA_LIBS ${SOFA_EXTLIBS_LIB_DIR}/*.so)
    file(COPY ${SOFA_LIBS} DESTINATION ${Piper_BINARY_DIR}/lib/sofa)
    install(FILES ${SOFA_LIBS} DESTINATION lib/sofa)
elseif(MSVC)
    file(GLOB SOFA_LIBS ${SOFA_EXTLIBS_LIB_DIR}/*.dll)
    # To be continued
endif(UNIX)

# copy / install python
# file(GLOB_RECURSE SOFA_PLUGINS_PYTHON_FILES RELATIVE ${SOFA_EXTLIBS_PYTHON_DIR} ${SOFA_EXTLIBS_PYTHON_DIR}/*.py)
# foreach(PYTHON_FILE ${SOFA_PLUGINS_PYTHON_FILES})
#     file(COPY ${SOFA_EXTLIBS_PYTHON_DIR}/${PYTHON_FILE} )
# endforeach(PYTHON_FILE)
file(COPY ${SOFA_EXTLIBS_PYTHON_DIR} DESTINATION ${Piper_BINARY_DIR}/lib/python/dist-packages)
install(DIRECTORY ${SOFA_EXTLIBS_PYTHON_DIR} DESTINATION lib/python/dist-packages)
