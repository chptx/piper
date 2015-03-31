project(piper-app)

find_package(Qt5 COMPONENTS Quick Widgets Concurrent REQUIRED)

find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS}  ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

#find_package(PythonLibs REQUIRED)
#include_directories(${PYTHON_INCLUDE_PATH})

# sofa
set(SOFA_BUILD "" CACHE PATH "path to sofa build")
set(SOFA_SRC "" CACHE PATH "path to sofa source")
link_directories(${SOFA_BUILD}/lib ${SOFA_BUILD}/extlibs/newmat )
IF(NOT EXISTS ${SOFA_BUILD} OR NOT EXISTS ${SOFA_SRC} OR NOT IS_DIRECTORY ${SOFA_BUILD} OR NOT IS_DIRECTORY ${SOFA_SRC})
MESSAGE(SEND_ERROR "Error, provided sofa_source dir / sofa_build dir does not exist")
endif()

set(SOFA_VERSION_NUM "1_0" CACHE VERSION "sofa version number")
set(SOFA_BUILD_SUFFIX "" CACHE STRING "sofa build suffix (d=debug, rd=ReleaseWithDebugInfo, default=Relase/minSizeRelease)")
if(NOT SOFA_BUILD_SUFFIX STREQUAL "d" AND NOT SOFA_BUILD_SUFFIX STREQUAL "rd"  AND NOT SOFA_BUILD_SUFFIX STREQUAL "")
	set(SOFA_BUILD_SUFFIX "")
endif()

OPTION(PIPER_BUNDLEINSTALL "Use bundle install to resolve dll dependencies when installing PiperAPP" ON)

link_directories(${SOFA_BUILD}/lib ${SOFA_BUILD}/extlibs/newmat ) #${SOFA_BUILD}/extlibs/miniFlowVR) ???
include_directories(${SOFA_SRC}/framework ${SOFA_SRC}/modules ${SOFA_SRC}/applications)

set(SOFA_LIBRARIES 
    SofaGuiCommon
    SofaHelper)

set(CMAKE_AUTOMOC ON)

add_subdirectory(common)

set(HEADER_FILES
    common/message.h
 #   common/Context.h
  #  common/XMLValidationProcess.h
    module/check/Check.h
    module/sofaDisplay/SofaDisplay.h
	module/Kriging/Kriging.h
)

set(SOURCE_FILES
    main.cpp
    common/message.cpp
 #   common/Context.cpp
 #   common/XMLValidationProcess.cpp
    module/check/Check.cpp
    module/sofaDisplay/SofaDisplay.cpp
    module/Kriging/Kriging.cpp
)

set(QML_FILES
    qml/main.qml
    module/check/Check.qml
    module/sofaDisplay/SofaDisplay.qml
    module/sofaSmoothing/sofaSmoothing.qml
    module/Kriging/Kriging.qml
)

set(SOFA_SCENES
    module/sofaDisplay/sceneDisplay.py
    module/sofaSmoothing/sceneSmoothing.py
)

set(QRC_FILES
    resource.qrc
)

set(SOFA_REQ_PLUGINS 
	SofaPython
	Anatomy 
	BranchingImage 
	Compliant 
	Flexible 
	Image
	SofaQtQuickGUI
    SofaPiper)

set(SOFA_REQ_BIN 
	GenerateRigid)

set(SOFA_REQ_COMPONENT_DIR 
	applications/plugins/Compliant/python/Compliant
	applications/plugins/Flexible/python/Flexible
	applications/plugins/SofaPython/python/SofaPython 
	applications-dev/plugins/Anatomy/python/Anatomy
	BehaviorModels	
	shaders
	)
	

file(GLOB PIPER_DTD_PATH
        "${CMAKE_SOURCE_DIR}/../share/*.dtd")
get_filename_component(PIPER_DTD_PATH "${PIPER_DTD_PATH}" ABSOLUTE)
set(SOFA_SCENES_FULLPATH)
foreach(sofa_scenes_i ${SOFA_SCENES})
	if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${sofa_scenes_i})
		LIST(APPEND SOFA_SCENES_FULLPATH ${CMAKE_CURRENT_SOURCE_DIR}/${sofa_scenes_i})
	endif()
endforeach()

set(SOFA_DYNAMIC_LIBRARIES_FULLPATH)
if(MSVC)
	set(temp_SOFA_LIBRARIES)
	foreach( sofa_lib_i ${SOFA_LIBRARIES})
		LIST(APPEND temp_SOFA_LIBRARIES ${sofa_lib_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX})
		if( EXISTS ${SOFA_BUILD}/bin/${sofa_lib_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX})
			LIST(APPEND SOFA_DYNAMIC_LIBRARIES_FULLPATH ${SOFA_BUILD}/bin/${sofa_lib_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX})
		endif()
	endforeach()
    set(SOFA_LIBRARIES ${temp_SOFA_LIBRARIES})
else(MSVC)
	foreach( sofa_lib_i ${SOFA_LIBRARIES})
        if( EXISTS ${SOFA_BUILD}/lib/${sofa_lib_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
            LIST(APPEND SOFA_DYNAMIC_LIBRARIES_FULLPATH ${SOFA_BUILD}/lib/${sofa_lib_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
		endif()
	endforeach()
endif(MSVC)


SET(SOFA_PLUGINS_FULLPATH)
if(MSVC)
	foreach( sofa_plugin_i ${SOFA_REQ_PLUGINS})
		if( EXISTS ${SOFA_BUILD}/bin/${sofa_plugin_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX})
			LIST(APPEND SOFA_PLUGINS_FULLPATH ${SOFA_BUILD}/bin/${sofa_plugin_i}_${SOFA_VERSION_NUM}${SOFA_BUILD_SUFFIX}${CMAKE_SHARED_LIBRARY_SUFFIX})
		endif()
	endforeach()
else(MSVC)
	foreach( sofa_plugin_i ${SOFA_REQ_PLUGINS})
        if( EXISTS ${SOFA_BUILD}/lib/${sofa_plugin_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
            LIST(APPEND SOFA_PLUGINS_FULLPATH ${SOFA_BUILD}/lib/${sofa_plugin_i}${CMAKE_SHARED_LIBRARY_SUFFIX})
		endif()
	endforeach()
endif(MSVC)
target_link_libraries(piper tinyxml2 hbm KrigingDeformation)
qt5_use_modules(piper Widgets Quick)
CONFIGURE_FILE(pathHelper.h.in ${CMAKE_CURRENT_BINARY_DIR}/pathHelper.h @ONLY)
LIST(APPEND HEADER_FILES ${CMAKE_CURRENT_BINARY_DIR}/pathHelper.h)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/pathHelper.h DESTINATION include)

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

add_executable(piper ${HEADER_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})
target_link_libraries(piper tinyxml2 ${Boost_LIBRARIES} ${SOFA_LIBRARIES} hbm pipercommon)
qt5_use_modules(piper Core Widgets Qml Quick)

install(TARGETS piper RUNTIME DESTINATION bin) #BUNDLE DESTINATION . COMPONENT Runtime
IF(UNIX)
    set_target_properties(piper PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../lib")
    set_target_properties(piper PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
ENDIF(UNIX)

if(NOT WIN32)
# sofa scene: copy to build tree
foreach(SCENE ${SOFA_SCENES})
    get_filename_component(TARGET_NAME ${SCENE} NAME)
    add_custom_target(copy_${TARGET_NAME}
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SCENE} ${CMAKE_CURRENT_BINARY_DIR}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        SOURCES ${SCENE}
        COMMENT "Copy sofa scene: ${SCENE}"
    )
    add_dependencies(piper copy_${TARGET_NAME})
endforeach(SCENE ${SOFA_SCENES})
# sofa scene: install
file(COPY ${PIPER_DTD_PATH} DESTINATION .)
endif(NOT WIN32)

install(FILES ${SOFA_SCENES} DESTINATION bin)
install(FILES ${PIPER_DTD_PATH} DESTINATION bin)

if(UNIX)
#file(COPY ${SOFA_DYNAMIC_LIBRARIES_FULLPATH} DESTINATION .)
install(FILES ${SOFA_DYNAMIC_LIBRARIES_FULLPATH} DESTINATION lib/sofa)

#file(COPY ${SOFA_PLUGINS_FULLPATH} DESTINATION .)
install(FILES ${SOFA_PLUGINS_FULLPATH} DESTINATION lib/sofa)
elseif(WIN32)
#file(COPY ${SOFA_DYNAMIC_LIBRARIES_FULLPATH} DESTINATION .)
install(FILES ${SOFA_DYNAMIC_LIBRARIES_FULLPATH} DESTINATION bin)

#file(COPY ${SOFA_PLUGINS_FULLPATH} DESTINATION .)
install(FILES ${SOFA_PLUGINS_FULLPATH} DESTINATION bin)
endif()

#FIND sofaplugins python component
SET(SOFA_REQ_PLUGINS_PYTHON_FULLPATH)
foreach(sofa_plugin_i ${SOFA_REQ_PLUGINS})
	FILE(GLOB_RECURSE SOFA_PYTHON_PATH_1 "${SOFA_SRC}/applications/plugins/${sofa_plugin_i}/python/*.py")
	FILE(GLOB_RECURSE SOFA_PYTHON_PATH_2 "${SOFA_SRC}/applications-dev/plugins/${sofa_plugin_i}/python/*.py")
	FILE(GLOB SOFA_PYTHON_PATH_3 "${SOFA_SRC}/applications/plugins/${sofa_plugin_i}/*.py")
	FILE(GLOB SOFA_PYTHON_PATH_4 "${SOFA_SRC}/applications-dev/plugins/${sofa_plugin_i}/*.py")
	LIST(APPEND SOFA_REQ_PLUGINS_PYTHON_FULLPATH ${SOFA_PYTHON_PATH_1} ${SOFA_PYTHON_PATH_2} ${SOFA_PYTHON_PATH_3} ${SOFA_PYTHON_PATH_4})
endforeach()

#COPY AND INSTALL sofaplugins python component
STRING(LENGTH ${SOFA_SRC} SOFA_SOURCE_PATH_LENGTH)
foreach(sofa_plugin_python_i ${SOFA_REQ_PLUGINS_PYTHON_FULLPATH})
    get_filename_component(sofa_plugin_i_relativePath ${sofa_plugin_python_i} DIRECTORY)
    STRING(SUBSTRING ${sofa_plugin_i_relativePath} ${SOFA_SOURCE_PATH_LENGTH} -1 sofa_plugin_i_relativePath)
	file(COPY ${sofa_plugin_python_i} DESTINATION "share/sofa${sofa_plugin_i_relativePath}")
	install(FILES ${sofa_plugin_python_i} DESTINATION "share/sofa${sofa_plugin_i_relativePath}")
endforeach()

#installing xmllint
if(MSVC)
	INSTALL(DIRECTORY "${XMLLINT_DIR}/" DESTINATION bin COMPONENT Runtime)
endif(MSVC)

#copying DTD and SOFA DLLS to VS directory to ease debugging
if(MSVC)
    SET(FILES_TOCOPY ${PIPER_DTD_PATH} ${SOFA_PLUGINS_FULLPATH})
    foreach( FILES_TOCOPY_i ${FILES_TOCOPY})
        ADD_CUSTOM_COMMAND(
            TARGET piper
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${FILES_TOCOPY_i}
            "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/"
            )
    endforeach(FILES_TOCOPY_i)
    ADD_CUSTOM_COMMAND(
        TARGET piper
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SWIG_OUTDIR}/$<CONFIGURATION>/
        "${CMAKE_SWIG_OUTDIR}/"
        )
    foreach(SCENE ${SOFA_SCENES_FULLPATH})
		get_filename_component(TARGET_NAME ${SCENE} NAME)
		add_custom_target(copy_${TARGET_NAME}
			COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SCENE} "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/"
			WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
			SOURCES ${SCENE}
			COMMENT "Copy sofa scene: ${SCENE}"
		)
		add_dependencies(piper copy_${TARGET_NAME})
endforeach(SCENE ${SOFA_SCENES_FULLPATH})
endif(MSVC)

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC)
    SET(USERFILE_ENVIRONMENT "${PYTHONLIB_DIR};${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_BUILD}/bin/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${piper-common_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${_qt5Core_install_prefix}/qml/QtQuick.2;${_qt5Core_install_prefix}/plugins/platforms;${_qt5Core_install_prefix}/qml/QtQuick;${_qt5Core_install_prefix}/qml/Qt;")
    # Configure the template file
    SET(USER_FILE piper.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(${CMAKE_SOURCE_DIR}/piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC)

#copying required external dlls as side-by-side for the application in the install package
IF(WIN32 AND PIPER_BUNDLEINSTALL)
    FILE(TO_CMAKE_PATH $ENV{SYSTEMROOT} systemRoot)
    IF(MSVC)
        #install msvc runtime libraries
		set(CMAKE_INSTALL_OPENMP_LIBRARIES ON)
        include(InstallRequiredSystemLibraries)
        #install MSVC12 runtime libraries when not compiling with MSVC12 in case specific lib are linked against these (for instance qt 5.4.0 x64 not compiled from source) 
        IF(NOT MSVC12 AND EXISTS "$ENV{SYSTEMROOT}/system32/msvcp120.dll")
            IF(CMAKE_CL_64 AND EXISTS ${systemRoot}/Sysnative/msvcp120.dll) #TODOThomasD : make sure CMAKE_CL_64 is unset when compiling 32 bit target otherwise check sthg like  if(CMAKE_SIZEOF_VOID_P EQUAL 8)
                INSTALL(PROGRAMS ${systemRoot}/Sysnative/msvcp120.dll ${systemRoot}/Sysnative/msvcr120.dll DESTINATION bin COMPONENT Runtime) #needed to avoid File System Redirector WOW64 to redirect to 32bit version of the dlls when run from 32bit cmake app
            ELSE()
                INSTALL(PROGRAMS ${systemRoot}/System32/msvcp120.dll ${systemRoot}/System32/msvcr120.dll DESTINATION bin COMPONENT Runtime)
            ENDIF()
        endif()
    ENDIF(MSVC)
    
    SET(APPS "\${CMAKE_INSTALL_PREFIX}/bin/piper.exe")
    INSTALL(DIRECTORY "${_qt5Core_install_prefix}/qml/QtQuick.2" DESTINATION bin COMPONENT Runtime)
    INSTALL(DIRECTORY "${_qt5Core_install_prefix}/plugins/platforms" DESTINATION bin COMPONENT Runtime)
    INSTALL(DIRECTORY "${_qt5Core_install_prefix}/qml/QtQuick" DESTINATION bin COMPONENT Runtime)
    INSTALL(DIRECTORY "${_qt5Core_install_prefix}/qml/Qt" DESTINATION bin COMPONENT Runtime)
	
	IF(EXISTS ${systemRoot}/System32/python27.dll)
		INSTALL(PROGRAMS ${systemRoot}/System32/python27.dll DESTINATION bin COMPONENT Runtime)
	elseif(EXISTS ${systemRoot}/Sysnative/python27.dll)
		INSTALL(PROGRAMS ${systemRoot}/Sysnative/python27.dll DESTINATION bin COMPONENT Runtime) #needed if python64bit is installed for all users AND to avoid File System Redirector WOW64 to redirect to 32bit path windows/SysWOW64 version of the dlls when run from 32bit cmake app
	ENDIF()
	
    # directories to look for dependencies
   SET(DIRS  ${PYTHONLIB_DIR} ${PYTHON_DIR} ${PYTHON_DIR}/DLLs ${SOFA_BUILD}/bin/ ${tinyxml2_BINARY_DIR}/\${BUILD_TYPE} ${hbm_BINARY_DIR}/\${BUILD_TYPE} ${piper-common_BINARY_DIR}/\${BUILD_TYPE} ${QT_LIBRARY_DIRS}  ${QT_BINARY_DIR} ${_qt5Core_install_prefix}/bin ${Boost_LIBRARY_DIRS})

    # looking for dependencies and installing files
    INSTALL(CODE "
        file(GLOB_RECURSE INSTALLED_PLUGINGS
        \"\${CMAKE_INSTALL_PREFIX}/bin/*${CMAKE_SHARED_LIBRARY_SUFFIX}\")
        include(BundleUtilities)
        fixup_bundle(\"${APPS}\" \"\${INSTALLED_PLUGINGS}\" \"${DIRS}\")
        " COMPONENT Runtime)
ENDIF(WIN32 AND PIPER_BUNDLEINSTALL)
