import piper.hbm
import piper.app

model = piper.app.Context.instance().project().model()

# if the model is empty, we can do nothing
if (model.empty()):
    piper.app.logWarning("Model is empty")
else :
    modelVTK = model.fem().getFEModelVTK()
    piper.app.logInfo("nb selected elements: {0}".format(len(modelVTK.getSelectedElements())))
    piper.app.logInfo("nb selected nodes: {0}".format(len(modelVTK.getSelectedNodes())))
    