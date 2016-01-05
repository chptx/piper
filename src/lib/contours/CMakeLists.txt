cmake_minimum_required(VERSION 2.8.12)
project(contours)
find_package(Boost COMPONENTS system filesystem REQUIRED)
include_directories(${Boost_INCLUDE_DIR})
 link_directories(${Boost_LIBRARY_DIR})
if(MSVC)
    if(Boost_FOUND)
        link_directories(${Boost_LIBRARY_DIRS} ${Boost_LIBRARY_DIR}) #somehow compulsory on windows VS to link with hbm
    endif()
endif()

set(HEADER_FILES
    hello.h 
    vector_func.h 
    delaunnay_data_struct.h
    processing_func.h
    delaunnay_func.h
    repo_consts.h
    main_repositioning.h
)

SET(SOURCE_FILES 
                 hello.cpp 
                 vector_func.cpp




)




add_library(${PROJECT_NAME} SHARED ${HEADER_FILES} ${SOURCE_FILES})
target_link_libraries(contours hbm ${Boost_LIBRARIES} )



INSTALL (TARGETS contours DESTINATION lib)
install(FILES ${HEADER_FILES} DESTINATION include/piper/contours)