cmake_minimum_required(VERSION 2.8.12)
project(contours)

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




)




target_link_libraries(hbm )
add_library(${PROJECT_NAME} ${HEADER_FILES} ${SOURCE_FILES})



INSTALL (TARGETS contours DESTINATION lib)
install(FILES ${HEADER_FILES} DESTINATION include/piper/contours)