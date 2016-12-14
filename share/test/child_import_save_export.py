import os.path

import piper.test
import piper.app
import piper.hbm

modelPath = os.getenv("PIPER_MODEL_PATH")

project = piper.app.Project()

# import Child
project.importModel("Formatrules_LSDyna_Fixed.pfr", 
                    os.path.join(modelPath, "LBMC_6YO_Ref_Model_v1.1/LBMC6YO_description_LSDyna.pmr"),
                    os.path.join(modelPath, "LBMC_6YO_Ref_Model_v1.1/LBMC.dyn"),
                    piper.hbm.Length_mm);

# save Child
chilpProjectFile = os.path.join(piper.app.tempDirectoryPath(), "child.ppj")
project.write(chilpProjectFile)
piper.test.expect_true(os.path.exists(chilpProjectFile), "Child project was not saved in {0}".format(chilpProjectFile))

# export Child
chilpExportDir = os.path.join(piper.app.tempDirectoryPath(), "childExport")
project.exportModel(chilpExportDir)
piper.test.expect_true(os.path.exists(chilpExportDir+"/LBMC.dyn"), "Child model was not exported in {0}".format(chilpExportDir))
