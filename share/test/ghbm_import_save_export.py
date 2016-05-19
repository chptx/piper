import os.path

import piper.test
import piper.app
import piper.hbm

project = piper.app.Project()

# import GHBM
project.importModel("Formatrules_LSDyna_Fixed.pfr", 
                    "GHBM/lsdyna/GHBM_FixedFormat/GHBMC_M50-O_v4-1-1_2013-09-01/GHBMC_M50_v4-1-1_description_LSDyna.pmr", 
                    "GHBM/lsdyna/GHBM_FixedFormat/GHBMC_M50-O_v4-1-1_2013-09-01/GHBMC_M50-O_Main.dyn", 
                    piper.hbm.Length_mm);

# save GHBM
ghbmProjectFile = os.path.join(piper.app.tempDirectoryPath(), "ghbm.ppj")
project.write(ghbmProjectFile)
piper.test.expect_true(os.path.exists(ghbmProjectFile), "GHBM project was not saved in {0}".format(ghbmProjectFile))

# export Child
ghbmExportDir = os.path.join(piper.app.tempDirectoryPath(), "ghbmExport")
project.exportModel(ghbmExportDir)
piper.test.expect_true(os.path.exists(ghbmExportDir+"/GHBMC_M50-O_Main.dyn"), "GHBM model was not exported in {0}".format(ghbmExportDir))
