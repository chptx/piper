import os.path
import math

import piper.app
import piper.hbm

project = piper.app.Project()

# open Child
chilpProjectFile = os.path.join(piper.app.tempDirectoryPath(), "child.ppj")
#chilpProjectFile = os.path.join("/local2/build/piper-release/child.ppj")
project.read(chilpProjectFile)

piper.app.definesTargetScalingParameter(target, 'skull_cortical_modulus', 2)
piper.app.definesTargetScalingParameter(target, 'skull_suture_modulus', 3)
piper.app.applyTargetScalingParameter(project, target)
