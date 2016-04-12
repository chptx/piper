# vtk
#find_package(VTK 6.2 REQUIRED)
#include(${VTK_USE_FILE})
#install(DIRECTORY "${VTK_DIR}/bin" DESTINATION .)
#install(DIRECTORY "${VTK_DIR}/lib" DESTINATION .)

# sofa
install(DIRECTORY "${SOFA_ROOT}/bin" DESTINATION bin)
install(DIRECTORY "${SOFA_ROOT}/lib" DESTINATION lib)
install(DIRECTORY "${SOFA_ROOT}/etc" DESTINATION etc)