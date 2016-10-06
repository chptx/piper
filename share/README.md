All content must not be redistributed outside PIPER consortium

Windows x86-64
==============

Requirements
------------

* windows 7

Installation / Run the application
----------------------------------

execute script runpiper.bat

Documentation
-------------

* html version: UserManual_Piper_HTML_version_0.5.bat
* documentation for iitd module (contour based transformations): PIPER_iitd_doc.pdf


Linux x86-64
============

Requirements
------------

* GLIBC 2.19 or more recent
* python 2.7
* python-numpy
* libxml2-utils
* freeglut3 / opengl drivers with glut
* octave with io and statistics packages

Installation / Run the application
----------------------------------

- make Piper-x-y-z-Linux.sh executable if not
 $ chmod a+x Piper-x-y-z-Linux.sh
- run the installer and follow instructions
 $ ./Piper-x-y-z-Linux.sh
- launch the application
 $ /path/to/install/bin/piper

Documentation
-------------

* pdf version: share/doc/piper/refman.pdf
* html version: share/doc/piper/html/index.html

Change log
==========

See file changelog.md


Test Data (piper_test_data.zip)
===============================

kriging: Input Data files for kriging module
--------------------------------------------

1: control points to scale the GHBMC model 50th to 5th:
	- source control points: CTRLPT-SRC_GHBMC_M50.txt
	- target control points: CTRLPT-TARGET_GHBMC_F05.txt

2: control points to scale the CHILD LBMC 6YO to 18 months old:
	- source control points: CTRLPT-SRC_LBMC_6YO_Ref_Model_v1_casper-72m
	- target control points: CTRLPT-TARGET_LBMC_6YO_Ref_Model_v1_casper-18m


Models & Parser files 
---------------------

1: CHILD_LBMC_3YO: Child model (3 years old) in LS-Dyna version and associated description file (CHILD6YO_description_LSDyna.pmr).
		   Metadata are already defined for this model. 

2: CHILD_LBMC_6YO: Child model (6 years old) in LS-Dyna version and associated description file (CHILD3YO-v2-36_description_LSDyna.pmr).

3: GHBMC: 
	  - Metadata are defined indescription file (GHBMC_M50_v4-1-1_description_LSDyna.pmr) for GHBMC_M50-O_v4-1-1_2013-09-01 (academic LS-Dyna version of the GHBMC model).
      - package_iitd: contains contours files for ittd_module positioning / personalizing
	  
