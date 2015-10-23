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
    
    file.write("| Reference name | Synonyms |\n")
    file.write("|----------------|----------|\n")
    for entity in entityList:
        file.write("| {0} | {1} |\n".format(entity, ", ".join(piper.anatomyDB.getSynonymList(entity))))
        