import piper.anatomyDB
import numpy as np

ff = piper.anatomyDB.FrameFactory.instance()

## add landmarks
ff.addLandmark("Right_acetabular_center", np.array([0.1, -0.3, 0]))
ff.addLandmark("RASIS",[0.2, -0.4, 0.1])
ff.addLandmark("LASIS",[0.2, 0.4, 0.1])
ff.addLandmark("RPSIS",[-0.6, -0.4, 0.1])
ff.addLandmark("LPSIS",[-0.6, 0.4, 0.1])

print "RASIS", ff.landmark("RASIS")

print "Pelvis_Right_hip", ff.computeFrame("Pelvis_Right_hip")


