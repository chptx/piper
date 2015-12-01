#
# common installation parameters
#

#
# Qt
#

# trick to find Qt5 install prefix ## is it fin on windows ?
get_target_property(PIPER_QT_INSTALL_PREFIX Qt5::Core LOCATION)
get_filename_component(PIPER_QT_INSTALL_PREFIX ${PIPER_QT_INSTALL_PREFIX} DIRECTORY)
get_filename_component(PIPER_QT_INSTALL_PREFIX "${PIPER_QT_INSTALL_PREFIX}/.." ABSOLUTE)
message(STATUS "Found Qt5 install prefix: ${PIPER_QT_INSTALL_PREFIX}")

# list required Qt components
set(PIPER_QT_LIBS libicudata libicui18n libicuuc libQt5Core libQt5Gui libQt5Qml libQt5Quick libQt5Widgets libQt5Concurrent libQt5DBus libQt5Sql)
set(PIPER_QT_PLUGINS platforms)
set(PIPER_QT_QML_MODULES Qt QtGraphicalEffects QtQuick "QtQuick.2")
