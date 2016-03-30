import piper.anatomyDB
import numpy as np

piper.anatomyDB.init("/local2/build/piper-release/bin/anatomyDB.sqlite") # your mileage may vary here

#print piper.anatomyDB.getSubClassOfList("Landmark")

ff = piper.anatomyDB.FrameFactory.instance()

## add landmarks
ff.landmark().clear()
ff.landmark().add("Right_acetabular_center", np.array([0.1, -0.3, 0]))
ff.landmark().add("Right_anterior_superior_iliac_spine",[0.2, -0.4, 0.1])
ff.landmark().add("LASIS",[0.2, 0.4, 0.1])
ff.landmark().add("RPSIS",[-0.6, -0.4, 0.1])
ff.landmark().add("LPSIS",[-0.6, 0.4, 0.1])

print "RASIS", ff.landmark().get("RASIS")

frame = piper.anatomyDB.Frame()

ff.computeFrame("Pelvis_Right_hip", frame)
print "Pelvis_Right_hip:", ff.computeFrameNoThrow("Pelvis_Right_hip", frame), " - unknown frame: ", ff.computeFrameNoThrow("lksjhdfjsdf", frame)
print "Pelvis_Right_hip", frame.toVec().flatten().tolist()

print piper.anatomyDB.getSubClassOfList("Anatomical_frame")
print ff.registeredFrameList()