# vtk
#find_package(VTK 6.2 REQUIRED)
#include(${VTK_USE_FILE})
#install(DIRECTORY "${VTK_DIR}/bin" DESTINATION .)
#install(DIRECTORY "${VTK_DIR}/lib" DESTINATION .)

# sofa
install(DIRECTORY "${SOFA_ROOT}/bin" DESTINATION .)
install(DIRECTORY "${SOFA_ROOT}/lib" DESTINATION .)
install(DIRECTORY "${SOFA_ROOT}/etc" DESTINATION .)

# examples
INSTALL(DIRECTORY "${CMAKE_SOURCE_DIR}/../share/example" DESTINATION "${CMAKE_INSTALL_PREFIX}/share/")