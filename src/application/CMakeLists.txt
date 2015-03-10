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
include_directories(${SOFA_SRC}/framework ${SOFA_SRC}/modules ${SOFA_SRC}/applications)
if(CMAKE_BUILD_TYPE MATCHES "Debug")
    if(MSVC)
        set(SOFA_LIBRARIES SofaGuiCommon_1_0rd SofaHelper_1_0rd)
    else(MSVC)
        set(SOFA_LIBRARIES SofaGuiCommond SofaHelperd)
    endif(MSVC)
else(CMAKE_BUILD_TYPE MATCHES "Debug")
    if(MSVC)
        set(SOFA_LIBRARIES SofaGuiCommon_1_0rd SofaHelper_1_0rd)
    else(MSVC)
        set(SOFA_LIBRARIES SofaGuiCommon SofaHelper)
    endif(MSVC)
endif(CMAKE_BUILD_TYPE MATCHES "Debug")

set(CMAKE_AUTOMOC ON)

add_subdirectory(common)

set(HEADER_FILES
    module/check/Check.h
)

set(SOURCE_FILES
    main.cpp
    module/check/Check.cpp
)

set(QML_FILES
    qml/main.qml
    module/check/Check.qml
    module/sofaDisplay/sofaDisplay.qml
)

set(SOFA_SCENES
    module/sofaDisplay/sceneDisplay.py
)

set(QRC_FILES
    resource.qrc
)

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})
add_executable(piper ${HEADER_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES} ${SOFA_SCENES})
target_link_libraries(piper tinyxml2 ${Boost_LIBRARIES} ${SOFA_LIBRARIES} hbm pipercommon)
qt5_use_modules(piper Core Widgets Qml Quick)

install(TARGETS piper RUNTIME DESTINATION bin) #BUNDLE DESTINATION . COMPONENT Runtime
IF(UNIX)
    set_target_properties(piper PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../lib")
    set_target_properties(piper PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
ENDIF(UNIX)

file(COPY  ${SOFA_SCENES} DESTINATION .)
install(FILES ${SOFA_SCENES} DESTINATION bin)

# redistributed dtd for piper model
file(COPY ../../share/piper.dtd DESTINATION .)
file(INSTALL ../../share/piper.dtd DESTINATION .)
# redistributed dtd for parsing rule
file(COPY ../../share/ParsingRules.dtd DESTINATION .)
file(INSTALL ../../share/ParsingRules.dtd DESTINATION .)

#copying DTD to VS directory to ease debugging
if(MSVC)
file(GLOB PIPER_DTD_PATH
        "${CMAKE_SOURCE_DIR}/../share/*.dtd")
get_filename_component(PIPER_DTD_PATH "${PIPER_DTD_PATH}" ABSOLUTE)
foreach( PIPER_DTD_FILE_i ${PIPER_DTD_PATH})
ADD_CUSTOM_COMMAND(
    TARGET piper
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${PIPER_DTD_FILE_i}
    "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/"
    )
endforeach(PIPER_DTD_FILE_i)

endif(MSVC)

#setting MSVC project properties for Environment variable (to ease setting project debugging environment)
IF(MSVC)
    SET(SYSTEM_NAME $ENV{USERDOMAIN} CACHE STRING SystemName)
    SET(USER_NAME $ENV{USERNAME} CACHE STRING UserName)
    if(CMAKE_CL_64) #TODOThomasD : make sure CMAKE_CL_64 is unset when compiling 32 bit target otherwise check sthg like  if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        SET(USERFILE_PLATFORM x64)
    else()
        SET(USERFILE_PLATFORM Win32)
    endif()
    get_filename_component(XMLLINT_DIR "${CMAKE_SOURCE_DIR}/../extsoft/xmllint-windows/${USERFILE_PLATFORM}/bin" ABSOLUTE)
	get_filename_component(PYTHONLIB_DIR ${PYTHON_LIBRARY} PATH)
	get_filename_component(PYTHON_DIR ${PYTHON_EXECUTABLE} PATH)

    SET(USERFILE_ENVIRONMENT "${PYTHONLIB_DIR};${PYTHON_DIR};${PYTHON_DIR}/DLLs/;${SOFA_BUILD}/bin/;${tinyxml2_BINARY_DIR}/$(CONFIGURATION)/;${hbm_BINARY_DIR}/$(CONFIGURATION)/;${piper-common_BINARY_DIR}/$(CONFIGURATION)/;${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${_qt5Core_install_prefix}/qml/QtQuick.2;${_qt5Core_install_prefix}/plugins/platforms;${_qt5Core_install_prefix}/qml/QtQuick;${_qt5Core_install_prefix}/qml/Qt;")
    # Configure the template file
    SET(USER_FILE piper.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC)

#copying required dlls as side-by-side for the application in the install package
IF(WIN32)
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
        file(GLOB_RECURSE QTPLUGINS
        \"\${CMAKE_INSTALL_PREFIX}/bin/*${CMAKE_SHARED_LIBRARY_SUFFIX}\")
        include(BundleUtilities)
        fixup_bundle(\"${APPS}\" \"\${QTPLUGINS}\" \"${DIRS}\")
        " COMPONENT Runtime)
        
    #installing DTD
	foreach( PIPER_DTD_FILE_i ${PIPER_DTD_PATH})
		INSTALL(FILES "${PIPER_DTD_FILE_i}" DESTINATION bin COMPONENT Runtime)
	endforeach (PIPER_DTD_FILE_i)
    #installing xml
    INSTALL(DIRECTORY "${XMLLINT_DIR}/" DESTINATION bin COMPONENT Runtime)
    
ENDIF(WIN32)

