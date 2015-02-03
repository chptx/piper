find_package(Qt5 COMPONENTS Quick Widgets REQUIRED)
find_package(Boost COMPONENTS system filesystem REQUIRED)
if(MSVC)
if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

set(CMAKE_AUTOMOC ON)

set(HEADER_FILES
    common/Context.h
    module/check/Check.h
)

set(SOURCE_FILES
    main.cpp
    common/Context.cpp
    module/check/Check.cpp
)

set(QML_FILES
    qml/main.qml
    module/check/Check.qml
)

set(QRC_FILES
    resource.qrc
)

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

add_executable(piper ${HEADER_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})

target_link_libraries(piper tinyxml2 hbm)
qt5_use_modules(piper Widgets Quick)

IF(UNIX)
    set_target_properties(piper PROPERTIES INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN/../lib")
    set_target_properties(piper PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
ENDIF(UNIX)

install(TARGETS piper RUNTIME DESTINATION bin)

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
