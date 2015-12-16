project(BodyDimDB)
SET(HEADER_FILES 
                 BodyDimDB.h
                 )

SET(SOURCE_FILES 
                 BodyDimDB.cpp
                 )
                 
SET(DATA_DB_FILES
                Data/gebod_dimdata.xml
                )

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

add_library(${PROJECT_NAME} ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME} tinyxml2)

if(MSVC_IDE)
    add_custom_target("copyBodyDimDB" 
                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/${DATA_DB_FILES}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$<CONFIGURATION>/"
					  COMMENT "Copy BodyDimDB"
	)
else()
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                       COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/${DATA_DB_FILES}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
                       COMMENT "Copy BodyDimDB"
    )
endif()

INSTALL (TARGETS ${PROJECT_NAME} DESTINATION lib)
INSTALL (FILES BodyDimDB.h DESTINATION include)
INSTALL (FILES ${PROJECT_SOURCE_DIR}/${DATA_DB_FILES} DESTINATION bin)


#add_subdirectory(test)
