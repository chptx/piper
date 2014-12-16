set(SOURCE_FILES main.cpp)

# set(HEADER_FILES )

set(QML_FILES
    qml/main.qml
)

set(QRC_FILES
    resource.qrc
)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

#find_package(Qt5 COMPONENTS Core Gui Widgets Quick Qml REQUIRED PATHS "${SOFA-EXTERNAL_QT5_PATH}")
find_package(Qt5 COMPONENTS Core Qml Quick Widgets REQUIRED PATHS "/local/usr/Qt/5.3")

include_directories(${Qt5Core_INCLUDE_DIRS})
#include_directories(${Qt5Gui_INCLUDE_DIRS})
include_directories(${Qt5Qml_INCLUDE_DIRS})
include_directories(${Qt5Quick_INCLUDE_DIRS})
include_directories(${Qt5Widgets_INCLUDE_DIRS})

add_definitions(-fPIC)
add_definitions(${Qt5Core_DEFINITIONS})
#add_definitions(${Qt5Gui_DEFINITIONS})
add_definitions(${Qt5Qml_DEFINITIONS})
add_definitions(${Qt5Quick_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})

set(CMAKE_AUTOMOC ON)
qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

# add_executable(piper ${HEADER_FILES} ${MOC_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})
add_executable(piper ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})

target_link_libraries(piper Qt5::Core Qt5::Qml Qt5::Quick Qt5::Widgets)
