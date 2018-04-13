IF(WIN32)
cmake_minimum_required (VERSION 3.1.2)
ELSE(WIN32)
cmake_minimum_required (VERSION 2.8.12)
ENDIF(WIN32)

project(Piper)

## Default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release")
endif()

# define our DEBUG macro ## TODO this is not enougn for multi config generator as MSVC
if(CMAKE_BUILD_TYPE MATCHES "Debug")
    add_definitions(-DDEBUG)
endif()

# just a shortcut
set(PIPER_SOURCE_DIR ${CMAKE_SOURCE_DIR})
# the share folder in source tree
set(PIPER_SHARE_DIR "${CMAKE_SOURCE_DIR}/../share")
set(PIPER_DATA_PATH "${PIPER_SHARE_DIR}/data/")
set(PIPER_OCTAVE_SCRIPT_PATH "${PIPER_SHARE_DIR}/octave/")
set(PIPER_PYTHON_SCRIPT_PATH "${PIPER_SHARE_DIR}/python/")
# the share folder in build tree
if(MSVC_IDE)
    set(PIPER_BUILD_SHARE_DIR "${CMAKE_BINARY_DIR}/bin/share") # hack to have correct relative path from piper executable
else()
    set(PIPER_BUILD_SHARE_DIR "${CMAKE_BINARY_DIR}/share")
endif()

# versioning
set(Piper_VERSION_MAJOR 1)
set(Piper_VERSION_MINOR 0)
set(Piper_VERSION_PATCH 2)

string(TIMESTAMP Piper_VERSION_DATE "%Y-%m-%d")

find_package(Git)
if(GIT_FOUND)
    execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
                    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
                    OUTPUT_VARIABLE Piper_VERSION_GIT_HASH
                    OUTPUT_STRIP_TRAILING_WHITESPACE )
else()
    set(Piper_VERSION_GIT_HASH "none")
endif()

message(STATUS "Configuring PIPER version ${Piper_VERSION_MAJOR}.${Piper_VERSION_MINOR}.${Piper_VERSION_PATCH} - git #${Piper_VERSION_GIT_HASH}")

configure_file (
    ${PROJECT_SOURCE_DIR}/version.h.in
    ${PROJECT_BINARY_DIR}/version.h
)
include_directories(${PROJECT_BINARY_DIR})

if(WIN32)
    # not sure if this is the "correct" solution, but I want to be able to add the folder with all octave's .exe into environment
    set(OCTAVE_ROOT_DIR "" CACHE PATH "Directory containing Octave")
    option(INSTALL_OCTAVE "If on, entire Octave will be copied to the installation directory when INSTALL bundle is built. If off, Octave must be in PATH to work" ON)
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
		set(Qt5_DIR "${PIPER_PACKAGE_DIR}/Qt/5.6/msvc2013_64/lib/cmake/Qt5")
		set(VTK_DIR "${PIPER_PACKAGE_DIR}/vtk_7.0.0_msvc2013_64/lib/cmake/vtk-7.0")
		set(VTK_INSTALL_PREFIX "${PIPER_PACKAGE_DIR}/vtk_7.0.0_msvc2013_64")
		set(Mesquite_DIR "${PIPER_PACKAGE_DIR}/Mesquite_msvc2013_64/lib/cmake/Mesquite")
		set(Mesquite_BINARY_DIR "${PIPER_PACKAGE_DIR}/Mesquite_msvc2013_64/bin")
		set(Mesquite_LIBRARY_DIRS_ABS "${PIPER_PACKAGE_DIR}/Mesquite_msvc2013_64/lib")
		set(SWIG_EXECUTABLE "${CMAKE_CURRENT_SOURCE_DIR}/../extsoft/swigwin-3.0.8/swig.exe")
		set(SOFA_ROOT "${PIPER_PACKAGE_DIR}/sofa")
    endif()

	# trick to have dynamic linking of boost on windows
	add_definitions(-DBOOST_ALL_DYN_LINK)
    
else(LINUX)
    set(SOFA_ROOT "" CACHE PATH "Directory containing a Sofa install")
    # update sofa package on jenkins linux compilation slave
    add_custom_target(sofa-upload-ci
        COMMAND sshpass -p "ci" rsync -ravz --delete --progress "${SOFA_ROOT}/." ci@piper-linux64.ci:/local/usr/sofa
        COMMENT "copy sofa binary package to jenkins linux slave"
    )
    add_custom_target(sofa-make-binary-package
        COMMAND tar --transform "s/local2\\/build\\/sofa-piper-release\\/install/sofa/" --show-transformed-names -cvzf sofa.tar.gz ${SOFA_ROOT}
        COMMENT "make sofa binary package archive"
    ) # TODO transform ${SOFA_ROOT} to have the correct transform sed expression...
endif()

include(${PIPER_SOURCE_DIR}/cmake/common.cmake)

# Sofa cmake
list(APPEND CMAKE_PREFIX_PATH "${SOFA_ROOT}/lib/cmake")
if(WIN32)
    list(APPEND CMAKE_PREFIX_PATH "${SOFA_ROOT}") # to find zlib, libpng, glew, glut
endif()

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
#    get_filename_component(TETGEN_DIR_DEFAULT "${CMAKE_SOURCE_DIR}/../extsoft/tetgen" ABSOLUTE)
#    SET(TETGEN_DIR "${TETGEN_DIR_DEFAULT}" CACHE PATH "path to tetgen binary")
endif(WIN32)

# redistributed external libs
add_subdirectory(extlibs/tinyxml)
add_subdirectory(extlibs/tet)

include_directories(extlibs/eigen-3.3.3)
include_directories(extlibs/glm)
include_directories(extlibs)

# piper libraries
include_directories(${CMAKE_CURRENT_SOURCE_DIR}) # to include application/common

add_subdirectory(lib/hbm)
add_subdirectory(lib/kriging)
add_subdirectory(lib/bodyDimDB)
add_subdirectory(../../anatomyDB lib/anatomyDB)
add_subdirectory(lib/meshoptimizer)
add_subdirectory(lib/units)
add_subdirectory(lib/SofaPiper)
add_subdirectory(lib/contours)
add_subdirectory(lib/vtkSurfaceDistance)
include_directories(lib/vtkSurfaceDistance)
include_directories(lib/kriging)
add_subdirectory(lib/hbmscalingparameter)
include_directories(lib/hbmscalingparameter)
add_subdirectory(lib/BodySectionPersonalizer)
add_subdirectory(application)


find_package(Doxygen)
if(DOXYGEN_FOUND)
    message(STATUS "Doxygen ${DOXYGEN_VERSION} in ${DOXYGEN_EXECUTABLE}")
    if(DOXYGEN_DOT_FOUND)
        message(STATUS "Dot in ${DOXYGEN_DOT_EXECUTABLE}")
    else()
        message(WARNING "Dot not found, Doxygen will not use it to generate graph")
    endif()

    file(COPY ${PIPER_SHARE_DIR}/doc/footer.html DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# full documentation, user guide and API
    file(MAKE_DIRECTORY ${PIPER_BUILD_SHARE_DIR}/doc_api)
    set(DOXYGEN_INPUT "${PIPER_SHARE_DIR}/doc/. ${CMAKE_CURRENT_BINARY_DIR}/generatedDoc/. ${CMAKE_CURRENT_SOURCE_DIR}/.")
    set(DOXYGEN_FILE_PATTERNS "*.h test.py *.dox *.md")
    set(DOXYGEN_OUTPUT_DIRECTORY "${PIPER_BUILD_SHARE_DIR}/doc_api/")
    set(DOXYGEN_GENERATE_TODOLIST "YES")
    set(DOXYGEN_SHOW_NAMESPACES "YES")
    set(DOXYGEN_SHOW_FILES "YES")
    set(DOXYGEN_SEARCHENGINE "YES")
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
    add_custom_target(doc
    ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generating API documentation with Doxygen"
    VERBATIM)

# user guide only
    file(MAKE_DIRECTORY ${PIPER_BUILD_SHARE_DIR}/doc)
    set(DOXYGEN_INPUT "${PIPER_SHARE_DIR}/doc/. ${CMAKE_CURRENT_BINARY_DIR}/generatedDoc/. ${CMAKE_CURRENT_SOURCE_DIR}/application/common/batch.h ${CMAKE_CURRENT_SOURCE_DIR}/lib/anatomyDB/doc")
    set(DOXYGEN_FILE_PATTERNS "batch.h *.dox *.md *.i")
    set(DOXYGEN_OUTPUT_DIRECTORY "${PIPER_BUILD_SHARE_DIR}/doc/")
    set(DOXYGEN_GENERATE_TODOLIST "NO")
    set(DOXYGEN_SHOW_NAMESPACES "YES")
    set(DOXYGEN_SHOW_FILES "NO")
    set(DOXYGEN_SEARCHENGINE "YES")
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile_user_guide @ONLY)
    add_custom_target(user-guide
    COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile_user_guide
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Generating user guide with Doxygen"
    VERBATIM)
    install(DIRECTORY ${DOXYGEN_OUTPUT_DIRECTORY}/html DESTINATION share/doc)

    find_package(LATEX)
    if(PDFLATEX_COMPILER)
        add_custom_target(user-guide-pdf
            COMMAND make pdf
            WORKING_DIRECTORY ${PIPER_BUILD_SHARE_DIR}/doc/latex
            COMMENT "Generating user guide pdf with LaTeX")
        add_dependencies(user-guide-pdf user-guide)
#        install(FILES ${CMAKE_BINARY_DIR}/doc/latex/refman.pdf DESTINATION share/doc)
        # TODO: pdftk does not keep the pdf table of content as produced by LaTeX
        find_program(PDFTK_EXECUTABLE NAMES pdftk DOC "path to pdftk, an open source pdf manipulation tool, www.pdftk.com")
        find_program(LIBREOFFICE_EXECUTABLE NAMES libreoffice DOC "path to libreoffice, www.libreoffice.org")
        if (PDFTK_EXECUTABLE AND LIBREOFFICE_EXECUTABLE)
            set(PIPER_FINAL_USER_GUIDE_PATH ${PIPER_BUILD_SHARE_DIR}/doc/user-guide.pdf)
            add_custom_target(user-guide-pdf-final
                COMMAND ${LIBREOFFICE_EXECUTABLE} --convert-to pdf ${PIPER_SHARE_DIR}/doc/user-guide_cover_page.docx --outdir ${PIPER_BUILD_SHARE_DIR}/doc
                COMMAND ${PDFTK_EXECUTABLE} COVER=${PIPER_BUILD_SHARE_DIR}/doc/user-guide_cover_page.pdf DOC=${PIPER_BUILD_SHARE_DIR}/doc/latex/refman.pdf cat COVER1 DOC2-end output ${PIPER_BUILD_SHARE_DIR}/doc/user-guide_temp.pdf
                COMMAND ${PDFTK_EXECUTABLE} ${PIPER_BUILD_SHARE_DIR}/doc/latex/refman.pdf dump_data_utf8 output ${PIPER_BUILD_SHARE_DIR}/doc/user-guide.dat
                COMMAND ${PDFTK_EXECUTABLE} ${PIPER_BUILD_SHARE_DIR}/doc/user-guide_temp.pdf update_info_utf8 ${PIPER_BUILD_SHARE_DIR}/doc/user-guide.dat output ${PIPER_FINAL_USER_GUIDE_PATH}
                COMMENT "Adding user guide cover page")
            install(FILES ${PIPER_FINAL_USER_GUIDE_PATH} DESTINATION share/doc)
            add_dependencies(user-guide-pdf-final user-guide-pdf)
        endif()
    endif()

    set(Python_ADDITIONAL_VERSIONS "2.7")
    find_package(PythonInterp)
    if (PYTHONINTERP_FOUND)
        if (UNIX)
            add_custom_target(doc-appendix-anatomyDB
				COMMAND "PYTHONPATH=${CMAKE_CURRENT_BINARY_DIR}/lib/python2.7/site-packages" ${PYTHON_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../script/make_doc_appendix_anatomyDB.py"
				WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
				COMMENT "Generating documentation appendix from anatomyDB")
        elseif(WIN32)
            add_custom_target(doc-appendix-anatomyDB set "PYTHONPATH=${CMAKE_CURRENT_BINARY_DIR}/bin/lib/python2.7/site-packages"
				# sets paths for dependency dlls of _anatomyDB.pyd...the dependency on SOFA is a bit strange, but does not work without it, there are perhaps some common system libraries found there that ideally should be fetched from the proper place, but don't know where that is...
				COMMAND set "PATH=${PYTHON_DIR}/DLLs/;${SOFA_ROOT}/bin/;"
                COMMAND ${PYTHON_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/../script/make_doc_appendix_anatomyDB.py"
                WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
                COMMENT "Generating documentation appendix from anatomyDB")
        endif()
        add_dependencies(doc-appendix-anatomyDB _anatomyDB) # doc generation requires anatomyDB python module
        add_dependencies(doc doc-appendix-anatomyDB)
        add_dependencies(user-guide doc-appendix-anatomyDB)
    endif()

    find_package(Qt5 COMPONENTS Core)
    find_program(QCOLLECTIONGENERATOR_EXECUTABLE NAMES qcollectiongenerator HINTS "${Qt5_DIR}/../../../bin" DOC "path to qcollectiongenerator, part of the QtHelp tools")
#    if (QCOLLECTIONGENERATOR_EXECUTABLE)
#        add_custom_target(user-guide-qthelp
#            COMMAND ${CMAKE_COMMAND} -E copy ${PIPER_SHARE_DIR}/doc/piper.qhcp .
#            COMMAND ${QCOLLECTIONGENERATOR_EXECUTABLE} piper.qhcp -o piper.qhc
#            WORKING_DIRECTORY ${PIPER_BUILD_SHARE_DIR}/doc
#            COMMENT "Generating user QtHelp documentation")
#        add_dependencies(user-guide-qthelp user-guide)
#        install(FILES ${PIPER_BUILD_SHARE_DIR}/doc/piper.qhc DESTINATION share/doc)
#    else()
#        message(WARNING "Without QCOLLECTIONGENERATOR the integrated help cannot be generated")
#    endif()

    find_program(QASSISTANT_EXECUTABLE NAMES assistant HINTS "${Qt5_DIR}/../../../bin" DOC "path to assistant, part of the QtHelp tools")
    if (QASSISTANT_EXECUTABLE)
        file(COPY ${QASSISTANT_EXECUTABLE} DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
        install(FILES ${QASSISTANT_EXECUTABLE} DESTINATION bin)
    else()
        message(WARNING "Without QASSISTANT the integrated help cannot be browsed")
    endif()

# upload targets (usefull en jenkins slaves)
    add_custom_target(doc-upload-gforge
        COMMAND rsync -rl --delete ${PIPER_BUILD_SHARE_DIR}/doc/html/ piper-jenkins@scm.gforge.inria.fr:/home/groups/piper/htdocs/doc
        COMMENT "copy html doc to gforge web server"
    )
#    add_custom_target(user-guide-upload-gforge
#        COMMAND rsync -rl --delete ${PIPER_BUILD_SHARE_DIR}/doc/latex/refman.pdf piper-jenkins@scm.gforge.inria.fr:/home/groups/piper/htdocs/doc/.
#        COMMENT "copy pdf user guide to gforge web server"
#    )
else()
    message(WARNING "Doxygen not found, documentation generation is not available")
endif() 


