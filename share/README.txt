All content must not be redistributed outside PIPER consortium

Windows x86-64
==============

Requirements
------------

* windows 7

Installation / Run the application
----------------------------------

execute script 01-Piper_v0-1/runpiper.bat

Documentation
-------------

* pdf version: UserManual_Piper.pdf
* html version: UserManual_Piper_HTML_version.bat


Linux x86-64
============

Requirements
------------

* GLIBC 2.19 or more recent
* python 2.7
* libxml2-utils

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

1: CHILD_LBMC_3YO: Child model (3 years old) in LS-Dyna version and associted parser file (LBMC_3YO_Parsingrules_LSDyna.xml).
		   Entities and joints are already defined for this model. 

2: CHILD_LBMC_6YO: Child model (6 years old) in LS-Dyna version and associted parser file (LBMC_6YO_Parsingrules_LSDyna.xml).

3: GHBMC: parser file for LS-Dyna and Pam-Crash format.
	  Entities and joints defined in parser files for LS-Dyna formt are defined for GHBMC_M50-O_v4-1-1_2013-09-01 (academeic version of the GHBMC model).
	  