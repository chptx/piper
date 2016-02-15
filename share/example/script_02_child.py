# to run the script
# piper --batch script_01.py

import os.path

import piper.common
import piper.hbm

# your path to the child model
childModelPath = "/local/piper/model/LBMC_6YO_Ref_Model_v1.1"

print "Importing model..."
project = piper.common.Project()
project.importModel("Formatrules_LSDyna_Fixed.pfr", os.path.join(childModelPath, "LBMC6YO_description_LSDyna.pmr"), os.path.join(childModelPath, "LBMC.dyn"), piper.hbm.mm);
print "DONE"