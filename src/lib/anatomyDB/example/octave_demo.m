# copy bin/anatomyDB.sqlite and lib/anatomyDB.oct from the build tree
# start with octave octave_demo.m

anatomyDB
anatomyDB.init("anatomyDB.sqlite")
printf "C1 synonyms:\n"
anatomyDB.getSynonymList("C1")
printf "Bony parts of pelvis:\n"
anatomyDB.getSubPartOfList("Pelvic_skeleton","Bone")
