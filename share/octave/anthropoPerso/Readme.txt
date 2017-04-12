This directory contains:
=========================
A) two subdirectories to update the PIPER anthropometric tools to support
the CEESAR/LAB anthropometric data ("CCTanthro"):
    - the subdirectory "Dataset_CCTanthro_2017" to be stored in the database directory
    - the "Codes" directory that contains updated *.m files to replace their existing 
        versions in the PIPER script codes directory.
   
B) this text file, together with two other text files:
    - Readme_infoEquivalenceCCTanthro_ANSUR.txt, provides information about the 
      CCTanthro data that cannot be put in correspondance or can only be put in 
      approximate correspondance with the ANSUR data.
    - supportCCTlandmarks.txt, provides information about the changes made to the 
      scripts and how the input files generated from the PIPER app GUI could be
      updated to apply the anthropometric tools to the CCTanthro data.

these three text files shouldn't be saved in the PIPER codes/data structures.  They
are just for sharing the data and providing additional info...

Furthermore,
============= 
Note that a table of equivalence between the ANSUR and CCTanthro data is saved in
the "Dataset_CCTanthro_2017/equivalenceAnthro_ANSUR_CCTc.csv" file.

In that file, the CCTanthro anthropometric measurements, stored in the first column
"Anthro_CCTc", whose names are preceded 
- by "o" do not really have a correspondance in ANSUR
- by "*" have an estimated approximate equivalence in ANSUR
- by "**" have an estimated inacurate equivalence in ANSUR.

Note also that the length units are different and that the 
ANSUR measurement names are those used in the PIPER ANSUR dataset. 
(See "Dataset_CCTanthro_2017/equivalenceAnthro_ANSUR_CCTc.csv")

Note finally that some CCTanthro measurements are a sum or difference
that can themselves be approximated by sum or difference of ANSUR 
measurements. 

C.Lecomte, April 2017
University of Southampton
Work funded by the EU FP7 PIPER project. 
