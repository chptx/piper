import math

import piper.app
import piper.hbm
import piper.test

target = piper.hbm.TargetList()

target.add(piper.hbm.FixedBoneTarget("Pelvic_skeleton"))

leftASISTarget = piper.hbm.LandmarkTarget()
leftASISTarget.setName("Pelvis_position_1")
leftASISTarget.landmark = "Left_ASIS"
leftASISTarget.setValue({0:0.3, 1:1.2, 2:-0.25})
target.add(leftASISTarget)

hipTarget = piper.hbm.JointTarget()
hipTarget.setName("Hip_position")
hipTarget.joint="Left_hip_joint"
hipTarget.setValue({4:math.radians(45)})
target.add(hipTarget)

headTarget = piper.hbm.FrameToFrameTarget()
headTarget.setName("Head_position")
headTarget.frameSource = "W_Origin"
headTarget.frameTarget = "B_Skull"
headTarget.lengthUnit = piper.hbm.Length_mm
headTarget.setValue({0:200})
target.add(headTarget)

piper.test.expect_eq(4, target.size(), "Error during target creation")