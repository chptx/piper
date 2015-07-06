import SofaPython.Tools
import SofaImage.API

class Image(SofaImage.API.Image):
    def __init__(self, parentNode, name, imageType="ImageUC"):
        SofaImage.API.Image.__init__(self, parentNode, name, imageType)
        self.branchingImage = None
        self.converter = None

    @staticmethod
    def createMergeBranchingImages(parentNode, name, images, connectLabels=""):
        """ Merge the input images using the MergeBranchingImages component, returns the corresponding BranchingImage.API.Image
        """
        args=dict()
        i=1
        for im in images:
            biPath = SofaPython.Tools.getObjectPath(im.branchingImage)
            args["image"+str(i)]="@"+biPath+".branchingImage"
            args["transform"+str(i)]="@"+biPath+".transform"
            i+=1
        bi = Image(parentNode, name, imageType=images[0].imageType)
        bi.branchingImage = bi.node.createObject("MergeBranchingImages", template="Branching"+im.imageType, name="branchingImage", nbImages=len(images), connectLabels=connectLabels, connectivity="7", **args )
        return bi

    @staticmethod
    def createTransferFunction(parentNode, name, inputImage, param, resultTemplateTypeSuffix="R"):
        """ create a TransferFunction component, returns the corresponding BranchingImage.API.Image
        """
        inputImagePath = SofaPython.Tools.getObjectPath(inputImage.branchingImage)
        bi = Image(parentNode, name, imageType="Image"+resultTemplateTypeSuffix)
        bi.node.createObject("TransferFunction", template="Branching"+inputImage.imageType+",Branching"+bi.imageType, name="transferFunction", inputImage="@"+inputImagePath+".branchingImage", param=param)
        bi.branchingImage = bi.node.createObject("ImageContainer", template="Branching"+bi.imageType, name="branchingImage", branchingImage="@transferFunction.outputImage", transform="@"+inputImagePath+".transform", drawBB="false")
        return bi

    def addImageToBranching(self):
        if self.image is None:
            print "[BranchingImage.API.Image] ERROR: no image"
        imagePath = SofaPython.Tools.getObjectPath(self.image)
        self.branchingImage = self.node.createObject("ImageToBranchingImageConverter", template=self.imageType+",Branching"+self.imageType, name ="branchingImage", inputImage="@"+imagePath+".image", inputTransform="@"+imagePath+".transform", coarseningLevels="0", superimpositionType="0")

    def addBranchingToImage(self, conversionType=3):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no branchingImage"
        biPath = SofaPython.Tools.getObjectPath(self.branchingImage)
        self.node.createObject("BranchingImageToImageConverter", template="Branching"+self.imageType+","+self.imageType, name="converter", inputBranchingImage="@"+biPath+".branchingImage", conversionType=conversionType)
        # TODO: storing in a container is required here, otherwise there is a crash..  fix bug in BranchingImageToImageConverter (multiple calls to conversion when interacting with viewer gui)
        self.converter = self.node.createObject("ImageContainer", template=self.imageType, name="converted", image="@converter.image", transform="@"+SofaPython.Tools.getObjectPath(self.branchingImage)+".transform", drawBB="false")

    def addViewer(self):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no branchingImage"
        if self.converter is None:
            self.addBranchingToImage()
        self.viewer = self.node.createObject("ImageViewer", name="biViewer", template=self.imageType, src="@"+SofaPython.Tools.getObjectPath(self.converter))
    
    def addContainer(self, filename=None, directory=""):
        self.branchingImage = self.node.createObject(
            "ImageContainer", template="Branching"+self.imageType, name="branchingImage", 
            filename=self.getFilename(filename, directory),
            drawBB=False)

    def addExporter(self, filename=None, directory=""):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no image"
        imagePath = SofaPython.Tools.getObjectPath(self.branchingImage)
        self.exporter = self.node.createObject("ImageExporter", template="Branching"+self.imageType, name="exporter", image="@"+imagePath+".image", transform="@"+imagePath+".transform", filename=self.getFilename(filename, directory), exportAtBegin=True, printLog=True)


class Sampler(SofaImage.API.Sampler):

    def __init__(self, parentNode, name=''):
        SofaImage.API.Sampler.__init__(self, parentNode, name)

    def addImageSampler(self, image, nbSamples, fixedPosition=list(), **kwargs):
        return self._addImageSampler("Branching"+image.imageType, nbSamples, "@"+SofaPython.Tools.getObjectPath(image.branchingImage), fixedPosition, **kwargs)
