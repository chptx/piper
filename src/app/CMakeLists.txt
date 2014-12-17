# set(HEADER_FILES )

set(SOURCE_FILES main.cpp)

set(QML_FILES
    qml/main.qml
)

set(QRC_FILES
    resource.qrc
)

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

qt5_add_resources(RESOURCE_FILES ${QRC_FILES})

# add_executable(piper ${HEADER_FILES} ${MOC_FILES} ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})
add_executable(piper ${SOURCE_FILES} ${QRC_FILES} ${RESOURCE_FILES} ${QML_FILES})

target_link_libraries(piper Qt5::Core Qt5::Qml Qt5::Quick Qt5::Widgets)
target_link_libraries(piper common)
