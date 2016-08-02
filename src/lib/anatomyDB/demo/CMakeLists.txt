cmake_minimum_required (VERSION 2.8.12)
project (demo_anatomyDB)

find_package(Qt5 COMPONENTS Core Qml Sql Widgets)
set(CMAKE_AUTOMOC ON)


# add the executables
qt5_add_resources(DEMO_RESOURCE_FILES demo.qrc)
add_executable(demo_anatomyDB demo.cpp demo.qml ${DEMO_RESOURCE_FILES})
target_link_libraries(demo_anatomyDB anatomyDB Qt5::Core Qt5::Qml Qt5::Sql Qt5::Widgets)

qt5_add_resources(DEMO_RESOURCE_FILES demo_anatomicalTree.qrc)
add_executable(demo_anatomyDB_anatomicalTree demo_anatomicalTree.cpp demo_anatomicalTree.qml ${DEMO_RESOURCE_FILES})
target_link_libraries(demo_anatomyDB_anatomicalTree anatomyDB Qt5::Core Qt5::Qml Qt5::Sql Qt5::Widgets)


# add the install targets
install (TARGETS demo_anatomyDB DESTINATION bin)
