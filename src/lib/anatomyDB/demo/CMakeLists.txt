cmake_minimum_required (VERSION 2.8.12)
project (demo_anatomyDB)

find_package(Qt5 COMPONENTS Core Qml Sql Widgets)
set(CMAKE_AUTOMOC ON)
 
 set(SOURCE_FILES
    demo.cpp
)
set(QML_FILES
    demo.qml
)
set(QRC_FILES
    demo.qrc
)

qt5_add_resources(DEMO_RESOURCE_FILES ${QRC_FILES})

# add the executable
add_executable(${PROJECT_NAME} ${SOURCE_FILES} ${DEMO_RESOURCE_FILES} ${QML_FILES})
target_link_libraries(${PROJECT_NAME} anatomyDB Qt5::Core Qt5::Qml Qt5::Sql Qt5::Widgets)

# add the install targets
install (TARGETS demo_anatomyDB DESTINATION bin)
