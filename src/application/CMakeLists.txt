find_package(Qt5 COMPONENTS Quick Widgets Concurrent REQUIRED)
find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})


if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

# sofa
set(SOFA_BUILD /local/usr/build/sofa-qt5-release)
link_directories(${SOFA_BUILD}/lib ${SOFA_BUILD}/extlibs/newmat ${SOFA_BUILD}/extlibs/miniFlowVR)

# C++11 for unix
if(NOT MSVC)
    add_definitions(-std=gnu++11)
endif()


set(CMAKE_AUTOMOC ON)

set(HEADER_FILES
    common/Context.h
    common/XMLValidationProcess.h
    module/check/Check.h
)

set(SOURCE_FILES
    main.cpp
    common/Context.cpp
    common/XMLValidationProcess.cpp
    module/check/Check.cpp
)

set(QML_FILES
    qml/main.qml
    module/check/Check.qml
    module/testSofa/testSofa.qml
    module/sofaPositioning/sofaPositioning.qml
)

set(QRC_FILES
    resource.qrc
)

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

add_executable(piper ${HEADER_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})

# redistributed dtd for piper model
file(COPY ../../share/piper.dtd DESTINATION .)
file(INSTALL ../../share/piper.dtd DESTINATION .)
# redistributed dtd for parsing rule
file(COPY ../../share/ParsingRules.dtd DESTINATION .)
file(INSTALL ../../share/ParsingRules.dtd DESTINATION .)

#copying DTD to VS directory to ease debugging
if(MSVC)
get_filename_component(PIPER_DTD_PATH "${CMAKE_SOURCE_DIR}/../share/piper.dtd" ABSOLUTE)
ADD_CUSTOM_COMMAND(
    TARGET piper
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${PIPER_DTD_PATH}
    "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/piper.dtd"
    )
get_filename_component(PIPER_DTD_PARSING_PATH "${CMAKE_SOURCE_DIR}/../share/ParsingRules.dtd" ABSOLUTE)
ADD_CUSTOM_COMMAND(
    TARGET piper
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${PIPER_DTD_PARSING_PATH}
    "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/ParsingRules.dtd"
    )
endif(MSVC)



target_link_libraries(piper tinyxml2 ${Boost_LIBRARIES} hbm)
qt5_use_modules(piper Widgets Qml Quick)

IF(UNIX)
    set_target_properties(piper PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../lib")
    set_target_properties(piper PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
ENDIF(UNIX)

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
    SET(USERFILE_ENVIRONMENT "${XMLLINT_DIR};${QT_LIBRARY_DIRS};${QT_LIBRARY_DIR};${QT_BINARY_DIR};${_qt5Core_install_prefix}/bin;${Boost_LIBRARY_DIRS};${Boost_LIBRARY_DIR};${_qt5Core_install_prefix}/qml/QtQuick.2;${_qt5Core_install_prefix}/plugins/platforms;${_qt5Core_install_prefix}/qml/QtQuick;${_qt5Core_install_prefix}/qml/Qt;")
    # Configure the template file
    SET(USER_FILE piper.vcxproj.user)
    SET(OUTPUT_PATH ${CMAKE_CURRENT_BINARY_DIR}/${USER_FILE})
    CONFIGURE_FILE(piper.vcxproj.user.in ${USER_FILE} @ONLY)
ENDIF(MSVC)



install(TARGETS piper RUNTIME DESTINATION bin) #BUNDLE DESTINATION . COMPONENT Runtime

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

    # directories to look for dependencies
    SET(DIRS ${QT_LIBRARY_DIRS}  ${QT_BINARY_DIR} ${_qt5Core_install_prefix}/bin ${Boost_LIBRARY_DIRS}) # $ENV{PATH})

    # looking for dependencies and installing files
    INSTALL(CODE "
        file(GLOB_RECURSE QTPLUGINS
        \"\${CMAKE_INSTALL_PREFIX}/bin/*${CMAKE_SHARED_LIBRARY_SUFFIX}\")
        include(BundleUtilities)
        fixup_bundle(\"${APPS}\" \"\${QTPLUGINS}\" \"${DIRS}\")
        " COMPONENT Runtime)
        
    #installing DTD
    INSTALL(FILES "${PIPER_DTD_PATH}" DESTINATION bin COMPONENT Runtime)
    #installing xml
    INSTALL(DIRECTORY "${XMLLINT_DIR}/" DESTINATION bin COMPONENT Runtime)
    
ENDIF(WIN32)

    
if(SWIG_FOUND)
    find_package(PythonLibs)
    include_directories(${PYTHON_INCLUDE_PATH})
    include_directories(${Qt5Core_INCLUDE_DIRS})
    add_definitions(${Qt5Core_DEFINITIONS})
    include(${SWIG_USE_FILE})

    set_source_files_properties(piper.i PROPERTIES CPLUSPLUS ON)
    set_source_files_properties(piper.i PROPERTIES SWIG_FLAGS "-includeall")
    swig_add_module(piper python piper.i)
    swig_link_libraries(piper ${PYTHON_LIBRARIES})
    install(TARGETS ${SWIG_MODULE_piper_REAL_NAME} DESTINATION lib)
endif(SWIG_FOUND)




