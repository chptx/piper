import piper.anatomyDB
import numpy as np

piper.anatomyDB.init("/local2/build/piper-release/bin/anatomyDB.sqlite") # your mileage may vary here

#print piper.anatomyDB.getSubClassOfList("Landmark")

ff = piper.anatomyDB.FrameFactory.instance()

## add landmarks
ff.landmark().add("Right_acetabular_center", np.array([0.1, -0.3, 0]))
ff.landmark().add("Right_anterior_superior_iliac_spine",[0.2, -0.4, 0.1])
ff.landmark().add("LASIS",[0.2, 0.4, 0.1])
ff.landmark().add("RPSIS",[-0.6, -0.4, 0.1])
ff.landmark().add("LPSIS",[-0.6, 0.4, 0.1])

print "RASIS", ff.landmark().get("RASIS")

print "Pelvis_Right_hip", ff.computeFrame("Pelvis_Right_hip")


