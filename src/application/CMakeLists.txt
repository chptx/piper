find_package(Qt5 COMPONENTS Core Qml Quick Widgets REQUIRED)
set(CMAKE_AUTOMOC ON)

set(HEADER_FILES
    common/Context.h
    module/info/Info.h
)

set(SOURCE_FILES
    main.cpp
    common/Context.cpp
    module/info/Info.cpp
)

set(QML_FILES
    qml/main.qml
    module/info/Info.qml
    module/testSofa/testSofa.qml
)

set(QRC_FILES
    resource.qrc
)

include_directories(${Qt5Core_INCLUDE_DIRS})
#include_directories(${Qt5Gui_INCLUDE_DIRS})
include_directories(${Qt5Qml_INCLUDE_DIRS})
include_directories(${Qt5Quick_INCLUDE_DIRS})
include_directories(${Qt5Widgets_INCLUDE_DIRS})

add_definitions(${Qt5Core_DEFINITIONS})
#add_definitions(${Qt5Gui_DEFINITIONS})
add_definitions(${Qt5Qml_DEFINITIONS})
add_definitions(${Qt5Quick_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

# add_executable(piper ${HEADER_FILES} ${MOC_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})
add_executable(piper ${HEADER_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})

target_link_libraries(piper SofaQtQuickGUI tinyxml2 Qt5::Core Qt5::Qml Qt5::Quick Qt5::Widgets)

find_package(SWIG)
if(SWIG_FOUND)
    find_package(PythonLibs)
    include_directories(${PYTHON_INCLUDE_PATH})
    include(${SWIG_USE_FILE})
    set_source_files_properties(piper.i PROPERTIES CPLUSPLUS ON)
    swig_add_module(piper python piper.i)
    swig_link_libraries(piper ${PYTHON_LIBRARIES})
endif(SWIG_FOUND)




