# to run the script
# piper --batch script_01.py

import piper.common
import piper.hbm

context = piper.common.Context.instance()
context.openModel("data/model_01.xml")
model = context.model()
metadata = context.model().metadata()
fem = context.model().fem()
print "Entities: ", metadata.entities().keys()
for entity in metadata.entities().values():
    print "groupElement2D", len(entity.groupElement2D)
    for id in entity.groupElement2D:
        print id
    print "groupElement3D", len(entity.groupElement3D)
    for id in entity.groupElement3D:
        print id 
    #print entity.name(), entity.groupElement2D
