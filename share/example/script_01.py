# to run the script
# piper --batch script_01.py

import piper.common
import piper.hbm

context = piper.common.Context.instance()
context.openModel("data/model_01.xml")
model = context.model()
metadata = context.model().metadata()
print "Entities: ", metadata.entities().keys()
for entity in metadata.entities().values():
    print entity.name()
