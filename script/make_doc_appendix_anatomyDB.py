import os
import os.path
import piper.anatomyDB

piper.anatomyDB.init("anatomyDB.sqlite")

entityList = [entity for entity in piper.anatomyDB.getAnatomicalEntityList()]
entityList.sort()

genDocDir = "../generatedDoc"
if not os.path.exists(genDocDir):
    os.mkdir(genDocDir)

with open(os.path.join(genDocDir,"appendix_anatomyDB.md"), 'w') as file:
    file.write("Appendix: List of entities     {#pageAppendixEntity}\n")
    file.write("==========\n")
    
    file.write("| Reference name | Synonyms | Classes | PartOf |\n")
    file.write("|----------------|----------|---------|--------|\n")
    for entity in entityList:
        entityClasses = [subClass for subClass in piper.anatomyDB.getParentClassList(entity)]
        if "Joint" in entityClasses: # for now, skip joints
            continue
        entityClasses.remove("Anatomical_entity") # do not print "Anatomical_entity" for each entity
        file.write("| {0} | {1} | {2} | {3} |\n".format(
            entity, 
            ", ".join(piper.anatomyDB.getSynonymList(entity)),
            ", ".join(entityClasses),
            ", ".join(piper.anatomyDB.getPartOfList(entity)) ))
        