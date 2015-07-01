#
# common installation parameters
#

#
# Qt
#

# trick to find Qt5 install prefix
get_target_property(PIPER_QT_INSTALL_PREFIX Qt5::Core LOCATION)
get_filename_component(PIPER_QT_INSTALL_PREFIX ${PIPER_QT_INSTALL_PREFIX} DIRECTORY)
get_filename_component(PIPER_QT_INSTALL_PREFIX "${PIPER_QT_INSTALL_PREFIX}/.." ABSOLUTE)
message(STATUS "Found Qt5 install prefix: ${PIPER_QT_INSTALL_PREFIX}")

# list required Qt components
set(PIPER_QT_LIBS libicudata libicui18n libicuuc libQt5Core libQt5Gui libQt5Qml libQt5Quick libQt5Widgets)

