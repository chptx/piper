# copy bin/anatomyDB.sqlite and lib/anatomyDB.oct from the build tree
# start with octave octave_demo.m

anatomyDB
anatomyDB.init(".") # anatomyDB install directory
printf "C1 synonyms:\n"
anatomyDB.getSynonymList("C1")
printf "Bony parts of pelvis:\n"
anatomyDB.getSubPartOfList("Pelvic_skeleton","Bone")
printf "Right_anterior_superior_iliac_spine in Kepple1997:\n"
anatomyDB.getSynonymFromBibliography("Right_anterior_superior_iliac_spine", "Kepple1997")
printf "Landmarks defined in Kepple1997:\n"
anatomyDB.getSubClassOfFromBibliographyList("Landmark","Kepple1997")

printf "Bone frames defined in ISB:\n"
anatomyDB.getSubClassOfFromBibliographyList("Frame","ISB_BCS")

printf "Fill landmarks coordinates:\n"
ff = anatomyDB.FrameFactory_instance()
printf "Available frames in factory:\n"
ff.registeredFrameList()
ff.landmark().add("Head_center_of_left_humerus", [1,2,3])
printf "Left_scapula_glenohumeral frame:\n"
ff.computeFrame("Left_scapula_glenohumeral_frame")
printf "Left_femur_hip frame cannot be computed (missing landmarks):\n"
ff.computeFrame("Left_femur_hip_frame")

