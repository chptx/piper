project(tet)
# Set  the minimum  required version  of cmake  for a  project.
cmake_minimum_required(VERSION 2.8.12)

set(HEADER_FILES
    tetgen.h
)

SET(SOURCE_FILES 

    tetgen.cxx 
    predicates.cxx

)


add_library(${PROJECT_NAME} STATIC ${HEADER_FILES} ${SOURCE_FILES})

#set_target_properties(tet PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

#Set properties on a target. 
#We use this here to set -DTETLIBRARY for when compiling the
#library

# Add an executable to the project using the specified source files.
#set(EXECUTABLE_OUTPUT_PATH Dir_where_executable_program_is_located)
add_executable(TetGenv ${SOURCE_FILES})

INSTALL( TARGETS TetGenv DESTINATION bin )


if(WIN32)
	install(TARGETS tet LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION bin)
else()
	install(TARGETS tet LIBRARY DESTINATION lib ARCHIVE DESTINATION lib RUNTIME DESTINATION lib)
endif()

install(FILES ${HEADER_FILES} DESTINATION include/piper/tetgen)

IF(MSVC)
    ADD_DEFINITIONS(/arch:SSE2)
else(NOT MSVC)
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse2")
ENDIF(MSVC)

