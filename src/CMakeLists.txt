IF(WIN32)
cmake_minimum_required (VERSION 3.1.2)
ELSE(WIN32)
cmake_minimum_required (VERSION 2.8.12)
ENDIF(WIN32)

project(Piper)

# define our DEBUG macro ## TODO this is not enougn for multi config generator as MSVC
if(CMAKE_BUILD_TYPE MATCHES "Debug")
    add_definitions(-DDEBUG)
endif(CMAKE_BUILD_TYPE MATCHES "Debug")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Set the output directories globally
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# versioning
set(Piper_VERSION_MAJOR 0)
set(Piper_VERSION_MINOR 6)
configure_file (
    ${PROJECT_SOURCE_DIR}/version.h.in
    ${PROJECT_BINARY_DIR}/version.h
)
include_directories(${PROJECT_BINARY_DIR})

if(WIN32)
    # on windows help cmake to find all dependencies included in the pre-compiled package
    set(PIPER_PACKAGE_DIR "" CACHE PATH "Directory containing the pre-compiled Piper dependencies, leave it empty if you wish to manually specify which libraries to use")
	if(PIPER_PACKAGE_DIR STREQUAL "")
	    message("To use pre-compiled libraries from the piper package, set the PIPER_PACKAGE_DIR")
	    set(SOFA_ROOT "" CACHE PATH "Directory containing a Sofa install")
    else()
	message(STATUS "Using pre-compiled libraries from ${PIPER_PACKAGE_DIR}")
	set(BOOST_ROOT "${PIPER_PACKAGE_DIR}/boost")
	set(BOOST_LIBRARYDIR "${PIPER_PACKAGE_DIR}/boost/vc12_64/lib")
    set(PYTHON_EXECUTABLE "${PIPER_PACKAGE_DIR}/Python27/python.exe")
	set(PYTHON_LIBRARY "${PIPER_PACKAGE_DIR}/Python27/libs/python27.lib")
	set(PYTHON_INCLUDE_DIR "${PIPER_PACKAGE_DIR}/Python27/include")
	set(Qt5_DIR "${PIPER_PACKAGE_DIR}/Qt/5.5/msvc2013_64/lib/cmake/Qt5")
	set(SOFA_ROOT "${PIPER_PACKAGE_DIR}/sofa" CACHE PATH "Directory containing a Sofa install")
	set(VTK_DIR "${PIPER_PACKAGE_DIR}/vtk_6.3.0_msvc2013_64/lib/cmake/vtk-6.3")
	set(VTK_INSTALL_PREFIX "${PIPER_PACKAGE_DIR}/vtk_6.3.0_msvc2013_64")
	set(Mesquite_DIR "${PIPER_PACKAGE_DIR}/Mesquite_msvc2013_64/lib/cmake/Mesquite")
	set(Mesquite_BINARY_DIR "${PIPER_PACKAGE_DIR}/Mesquite_msvc2013_64/bin")
	set(Mesquite_LIBRARY_DIRS_ABS "${PIPER_PACKAGE_DIR}/Mesquite_msvc2013_64/lib")
    set(SWIG_EXECUTABLE "${CMAKE_CURRENT_SOURCE_DIR}/../extsoft/swigwin-3.0.8/swig.exe")
    endif()

	# trick to have dynamic linking of boost on windows
	add_definitions(-DBOOST_ALL_DYN_LINK)
else(LINUX)
    set(SOFA_ROOT "" CACHE PATH "Directory containing a Sofa install")
    # update sofa package on jenkins linux compilation slave
    add_custom_target(sofa-upload-ci
        COMMAND rsync -ravz --delete --progress "${SOFA_ROOT}/." ci@piper-linux64.ci:/local/usr/sofa
        COMMENT "copy sofa binary package to jenkins linux slave"
    )
    add_custom_target(sofa-make-binary-package
        COMMAND tar --transform "s/local2\\/build\\/sofa-piper-release\\/install/sofa/" --show-transformed-names -cvzf sofa.tar.gz ${SOFA_ROOT}
        COMMENT "make sofa binary package archive"
    ) # TODO transform ${SOFA_ROOT} to have the correct transform sed expression...
endif()

# Sofa cmake
list(APPEND CMAKE_PREFIX_PATH "${SOFA_ROOT}/lib/cmake")

# Enable the organisation in folders for generators that support
# it. (E.g. some versions of Visual Studio have 'solution folders')
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

# C++11 for unix
if(NOT MSVC)
    add_definitions(-std=c++11)
endif()

find_package(OpenMP)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

if(WIN32)
    list(APPEND CMAKE_PREFIX_PATH "${SOFA_ROOT}") # to find zlib, libpng, glew, glut
endif()

# RPATH for unix, used at install time to set rpath of executable
if(UNIX)
    # use, i.e. don't skip the full RPATH for the build tree
    SET(CMAKE_SKIP_BUILD_RPATH  FALSE)

    # when building, don't use the install RPATH already
    # (but later on when installing)
    SET(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)

    SET(CMAKE_INSTALL_RPATH "\$ORIGIN/../lib")

    # add the automatically determined parts of the RPATH
    # which point to directories outside the build tree to the install RPATH
    SET(CMAKE_INSTALL_RPATH_USE_LINK_PATH FALSE)


#    # the RPATH to be used when installing, but only if it's not a system directory
#    LIST(FIND CMAKE_PLATFORM_IMPLICIT_LINK_DIRECTORIES "${CMAKE_INSTALL_PREFIX}/lib" isSystemDir)
#    IF("${isSystemDir}" STREQUAL "-1")
#       SET(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib")
#    ENDIF("${isSystemDir}" STREQUAL "-1")

endif(UNIX)

#activate parallel build by default for all projects for MSVC
IF(MSVC)
   SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP") 
ENDIF(MSVC)

find_package(SWIG 3 REQUIRED)
set(CMAKE_SWIG_FLAGS "-I${CMAKE_SOURCE_DIR}/swig")

find_package(PythonLibs REQUIRED)
if(SWIG_FOUND AND PYTHONLIBS_FOUND)
    message(STATUS "Add piper python package")
    if(MSVC_IDE)
        set(CMAKE_SWIG_OUTDIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/lib/python2.7/site-packages/piper)
    else(MSVC_IDE)
        set(CMAKE_SWIG_OUTDIR ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/python2.7/site-packages/piper)
    endif(MSVC_IDE)
    file(COPY __init__.py DESTINATION ${CMAKE_SWIG_OUTDIR})
    install(FILES __init__.py DESTINATION lib/python2.7/site-packages/piper)
endif(SWIG_FOUND AND PYTHONLIBS_FOUND)

#defining some our macro  (win)
if(WIN32)
	if(CMAKE_CL_64) #TODOThomasD : make sure CMAKE_CL_64 is unset when compiling 32 bit target otherwise check sthg like  if(CMAKE_SIZEOF_VOID_P EQUAL 8)
		SET(USERFILE_PLATFORM x64)
	else()
		SET(USERFILE_PLATFORM Win32)
	endif()

	if(MSVC_IDE)
		SET(SYSTEM_NAME $ENV{USERDOMAIN} CACHE STRING SystemName)
		SET(USER_NAME $ENV{USERNAME} CACHE STRING UserName)
		SET(USERFILE_WORKINGDIR "\$(ProjectDir)")
		get_filename_component(PYTHON_DIR ${PYTHON_EXECUTABLE} PATH)
	endif(MSVC_IDE)
	get_filename_component(XMLLINT_DIR_DEFAULT "${CMAKE_SOURCE_DIR}/../extsoft/xmllint-windows/${USERFILE_PLATFORM}/bin" ABSOLUTE)
	SET(XMLLINT_DIR "${XMLLINT_DIR_DEFAULT}" CACHE PATH "path to xmllint binary")
    get_filename_component(TETGEN_DIR_DEFAULT "${CMAKE_SOURCE_DIR}/../extsoft/tetgen" ABSOLUTE)
    SET(TETGEN_DIR "${TETGEN_DIR_DEFAULT}" CACHE PATH "path to tetgen binary")
endif(WIN32)

# redistributed external libs
add_subdirectory(extlibs/tinyxml)
add_subdirectory(extlibs/gtest)
add_subdirectory(extlibs/tet)

include_directories(extlibs/eigen-3.2.3)
include_directories(extlibs/glm)
include_directories(extlibs)

# testing
include_directories(extlibs/gtest/include)
enable_testing()
set(GTEST_OUTPUT "xml:${CMAKE_BINARY_DIR}/test-reports/")


# piper libraries
include_directories(${CMAKE_CURRENT_SOURCE_DIR}) # to include application/common
include_directories(lib)

add_subdirectory(lib/hbm)
add_subdirectory(lib/kriging)
add_subdirectory(lib/bodyDimDB)
add_subdirectory(lib/anatomyDB)
add_subdirectory(lib/meshoptimizer)
add_subdirectory(lib/units)
add_subdirectory(lib/SofaPiper)
add_subdirectory(lib/contours)
include_directories(lib/kriging)
add_subdirectory(lib/hbmscalingparameter)
include_directories(lib/hbmscalingparameter)
add_subdirectory(application)

find_package(Doxygen)
if(DOXYGEN_FOUND)
    message(STATUS "Doxygen ${DOXYGEN_VERSION} in ${DOXYGEN_EXECUTABLE}")
    if(DOXYGEN_DOT_FOUND)
        message(STATUS "Dot in ${DOXYGEN_DOT_EXECUTABLE}")
    else()
        message(WARNING "Dot not found, Doxygen will not use it to generate graph")
    endif()

# full documentation, user manual and API
    set(DOXYGEN_INPUT "${CMAKE_CURRENT_SOURCE_DIR}/../share/doc/. ${CMAKE_CURRENT_BINARY_DIR}/generatedDoc/. ${CMAKE_CURRENT_SOURCE_DIR}/.")
    set(DOXYGEN_FILE_PATTERNS "*.h *.dox *.md")
    set(DOXYGEN_OUTPUT_DIRECTORY "doc/")
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
    add_custom_target(doc
    ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generating documentation with Doxygen"
    VERBATIM)

# user manual only
    set(DOXYGEN_INPUT "${CMAKE_CURRENT_SOURCE_DIR}/../share/doc/. ${CMAKE_CURRENT_BINARY_DIR}/generatedDoc/. ${CMAKE_CURRENT_SOURCE_DIR}/.")
    set(DOXYGEN_FILE_PATTERNS "batch.h *.dox *.md")
    set(DOXYGEN_OUTPUT_DIRECTORY "userManual/")
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile_userManual @ONLY)
    add_custom_target(user-manual
    COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile_userManual
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generating user manual with Doxygen"
    VERBATIM)
    find_package(LATEX)
    if(PDFLATEX_COMPILER)
        add_custom_target(user-manual-pdf
            COMMAND make pdf
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/userManual/latex
            COMMENT "Generating user manual pdf with LaTeX")
        add_dependencies(user-manual-pdf user-manual)
#        install(FILES ${CMAKE_BINARY_DIR}/userManual/latex/refman.pdf DESTINATION share/doc/piper)
    endif()

    set(Python_ADDITIONAL_VERSIONS "2.7")
    find_package(PythonInterp)
    if (PYTHONINTERP_FOUND)
		if (UNIX)
			add_custom_target(doc-appendix-anatomyDB
                              COMMAND "PYTHONPATH=${CMAKE_CURRENT_BINARY_DIR}/lib/python2.7/site-packages" ${PYTHON_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../script/make_doc_appendix_anatomyDB.py"
                              WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
							  COMMENT "Generating documentation appendix from anatomyDB")
			add_dependencies(doc doc-appendix-anatomyDB)
            add_dependencies(user-manual doc-appendix-anatomyDB)
		elseif(WIN32)
			add_custom_target(doc-appendix-anatomyDB
                              COMMAND set "PYTHONPATH=${CMAKE_CURRENT_BINARY_DIR}/lib/python2.7/site-packages" ${PYTHON_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../script/make_doc_appendix_anatomyDB.py"
                              WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
							  COMMENT "Generating documentation appendix from anatomyDB")
			add_dependencies(doc doc-appendix-anatomyDB)
            add_dependencies(user-manual doc-appendix-anatomyDB)

        endif()
    endif()

    install(DIRECTORY ${CMAKE_BINARY_DIR}/userManual/html DESTINATION share/doc/piper)

# upload targets (usefull en jenkins slaves)
    add_custom_target(doc-upload-gforge
        COMMAND rsync -rl --delete ${CMAKE_CURRENT_BINARY_DIR}/doc/html/ piper-jenkins@scm.gforge.inria.fr:/home/groups/piper/htdocs/doc
        COMMENT "copy html doc to gforge web server"
    )
    add_custom_target(user-manual-upload-gforge
        COMMAND rsync -rl --delete ${CMAKE_CURRENT_BINARY_DIR}/userManual/latex/refman.pdf piper-jenkins@scm.gforge.inria.fr:/home/groups/piper/htdocs/doc/.
        COMMENT "copy pdf user manual to gforge web server"
    )
else()
    message(WARNING "Doxygen not found, documentation generation is not available")
endif()
