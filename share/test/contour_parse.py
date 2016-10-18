# to run the script
# piper -b contour_parse.py
#ALso please make sure that the the contourCL.xml is present in the install/bin

import piper.app
import piper.hbm

piper.app.logInfo("Starting example 01")

project = piper.app.Project("data/piperv6.ppj")

piper.app.readContourCL(project.model().fem(),project.model().metadata())

