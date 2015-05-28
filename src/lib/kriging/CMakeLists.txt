SET(HEADER_FILES krigingdeformation.h 
		KrigingPiperInterface.h
		CtrlPtLoader.h)

SET(SOURCE_FILES krigingdeformation.cpp 
		KrigingPiperInterface.cpp
		CtrlPtLoader.cpp)

IF(MSVC)
    ADD_DEFINITIONS(/arch:SSE2)
else(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2")
ENDIF(MSVC)

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

# RPATH for unix, used at install time to set rpath of executable
if(UNIX)
    set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_RPATH}:\$ORIGIN")
endif(UNIX)

add_library(KrigingDeformation ${HEADER_FILES} ${SOURCE_FILES})

INSTALL (TARGETS KrigingDeformation DESTINATION lib)
INSTALL (FILES krigingdeformation.h DESTINATION include)


add_subdirectory(test)
