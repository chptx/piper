find_package(Qt5 COMPONENTS Core REQUIRED)

set(HEADER_FILES
    Landmark.h
    Entity.h
    Metadata.h
    HumanBodyModel.h
)

set(SOURCE_FILES
    Landmark.cpp
    Entity.cpp
    Metadata.cpp
    HumanBodyModel.cpp
)

add_library(hbm ${HEADER_FILES} ${SOURCE_FILES})

target_link_libraries(hbm tinyxml2)
qt5_use_modules(hbm Core)

install(TARGETS hbm LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)
