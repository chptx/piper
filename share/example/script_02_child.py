# to run the script
# piper --batch script_01.py

import os.path
import math

import piper.common
import piper.hbm

# your path to the child model
childModelPath = "/local/piper/model/LBMC_6YO_Ref_Model_v1.1"

print "Importing model..."
project = piper.common.Project()
project.importModel("Formatrules_LSDyna_Fixed.pfr", os.path.join(childModelPath, "LBMC6YO_description_LSDyna.pmr"), os.path.join(childModelPath, "LBMC.dyn"), piper.hbm.mm);
print "DONE"

target = piper.hbm.TargetList()
target.fixedBone.push_back(piper.hbm.FixedBoneTarget("Pelvic_skeleton"))
target.joint.push_back(piper.hbm.JointTarget("Left_hip",{4:math.radians(45)}))

print "nb targets:", target.size()
