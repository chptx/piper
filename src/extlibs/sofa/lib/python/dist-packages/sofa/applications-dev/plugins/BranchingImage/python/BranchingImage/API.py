import SofaPython.Tools
import SofaImage.API

class Image(SofaImage.API.Image):
    def __init__(self, parentNode, name='', imageType="ImageUC"):
        SofaImage.API.Image.__init__(self, parentNode, name, imageType)
        self.branchingImage = None
        self.converter = None

    @staticmethod
    def createMergeBranchingImages(parentNode, name, images, connectLabels=""):
        """ Merge the input regular images using the MergeImagesIntoBranching component, returns the corresponding BranchingImage.API.Image
        """
        args=dict()
        i=1
        for im in images:
            biPath = SofaPython.Tools.getObjectPath(im.image)
            args["image"+str(i)]="@"+biPath+".image"
            args["transform"+str(i)]="@"+biPath+".transform"
            i+=1
        bi = Image(parentNode, name, imageType=images[0].imageType)
        bi.branchingImage = bi.node.createObject("MergeImagesIntoBranching", template=bi.imageType+",Branching"+bi.imageType, name="branchingImage", nbImages=len(images), connectLabels=connectLabels, connectivity="7", **args )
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

    def subsampleImage(self,coarseningFactor):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no branchingImage"
            return
        imagePath = SofaPython.Tools.getObjectPath(self.branchingImage)
        self.branchingImage = self.node.createObject("BranchingImageSubsampler", template="Branching"+self.imageType, name ="subsampled", inputImage="@"+imagePath+".image", inputTransform="@"+imagePath+".transform", coarseningFactor=coarseningFactor, splitLabels="true")

    def addImageToBranching(self):
        if self.image is None:
            print "[BranchingImage.API.Image] ERROR: no image"
            return
        imagePath = SofaPython.Tools.getObjectPath(self.image)
        self.branchingImage = self.node.createObject("ImageToBranchingImageConverter", template=self.imageType+",Branching"+self.imageType, name ="branchingImage", inputImage="@"+imagePath+".image", inputTransform="@"+imagePath+".transform", coarseningLevels="0", superimpositionType="0")

    def addBranchingToImage(self, conversionType=0):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no branchingImage"
            return
        biPath = SofaPython.Tools.getObjectPath(self.branchingImage)
        self.converter = self.node.createObject("BranchingImageToImageConverter", template="Branching"+self.imageType+","+self.imageType, name="converter", inputBranchingImage="@"+biPath+".branchingImage", conversionType=conversionType)
        # using 'image' variable allows comatibility with SofaImage.API
        self.image = self.node.createObject("ImageContainer", template=self.imageType, name="image", image="@converter.image", transform="@"+SofaPython.Tools.getObjectPath(self.branchingImage)+".transform", drawBB="false")

    def addViewer(self):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no branchingImage"
            return
        if self.converter is None:
            self.addBranchingToImage()
        SofaImage.API.Image.addViewer(self)
#        self.viewer = self.node.createObject("ImageViewer", name="biViewer", template=self.imageType, src="@"+SofaPython.Tools.getObjectPath(self.image))
    
    def addContainer(self, filename=None, directory="", name=''):
        self.branchingImage = self.node.createObject("ImageContainer", template="Branching"+self.imageType, name='branchingImage' if name=='' else name, filename=self.getFilename(filename, directory), drawBB=False)

    def addExporter(self, filename=None, directory=""):
        if self.branchingImage is None:
            print "[BranchingImage.API.Image] ERROR: no image"
            return
        imagePath = SofaPython.Tools.getObjectPath(self.branchingImage)
        self.exporter = self.node.createObject("ImageExporter", template="Branching"+self.imageType, name="exporter", image="@"+imagePath+".image", transform="@"+imagePath+".transform", filename=self.getFilename(filename, directory), exportAtBegin=True, printLog=True)


class Sampler(SofaImage.API.Sampler):

    def __init__(self, parentNode, name=''):
        SofaImage.API.Sampler.__init__(self, parentNode, name)

    def addImageSampler(self, image, nbSamples, fixedPosition=list(), **kwargs):
        return self._addImageSampler("Branching"+image.imageType, nbSamples, "@"+SofaPython.Tools.getObjectPath(image.branchingImage), fixedPosition, **kwargs)

    def addImageRegularSampler(self, image, **kwargs):
        return self._addImageRegularSampler("Branching"+image.imageType, "@"+SofaPython.Tools.getObjectPath(image.branchingImage), **kwargs)
