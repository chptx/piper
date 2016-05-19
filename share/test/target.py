import math

import piper.app
import piper.hbm
import piper.test

target = piper.hbm.TargetList()

target.add(piper.hbm.FixedBoneTarget("Pelvic_skeleton"))

hipTarget = piper.hbm.JointTarget()
hipTarget.setName("Hip_position")
hipTarget.joint="Left_hip_joint"
hipTarget.setValue({4:math.radians(45)})
target.add(hipTarget)

headTarget = piper.hbm.FrameToFrameTarget()
hipTarget.setName("Head_position")
hipTarget.frameSource = "W_Origin"
hipTarget.frameTarget = "B_Skull"
hipTarget.lengthUnit = piper.hbm.Length_mm
hipTarget.setValue({0:200})
target.add(headTarget)

piper.test.expect_eq(3, target.size(), "Error during target creation")