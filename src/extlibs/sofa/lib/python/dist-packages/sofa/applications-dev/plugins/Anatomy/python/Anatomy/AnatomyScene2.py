
import Compliant.StructuralAPI
import SofaPython.Quaternion as quat
import SofaPython.mass
import Flexible.IO
import math
import Sofa
import sys

__file = __file__.replace('\\', '/')  # windows compatible filename 



def tostr(L):
	return str(L).replace('[', '').replace("]", '').replace(",", ' ')


def getObjFirstVertex(objFile):
    with open(objFile,'r') as f:
        for line in f:
            if "v " in line:
                return map(float,line[1:-1].strip().split())[0:3]


class AbstractScene:
	""" Describes an anatomy scene, including bone, skin, muscles, ligaments, joints
	"""

	def __init__(self,node):

		self.__file = __file__.replace('\\', '/')  # windows compatible filename 

		self.node = node

		# global transformation applied to all loaders 
		# TODO: for rigids,  handle rotations
		# WARNING: density, youngmodulus and gravity are scaled by the user
		self.translation=[0, 0, 0]
		self.rotation=[0, 0, 0]
		self.scale=[1, 1, 1]

		# bones : {'name':
		#  {
		#	'mesh':'/path/to/mesh.obj'
		#  	('texture':'/path/to/texture.png')
		#   	('useLDI':True/False)
		#	} }
		self.bones = {}

		# boneGroups : {'name':
		#  {
		#	'parts':['bone1','bone2',...] 
		#	'mass': m 
		# 	'inertia':[i1,i2,i3]
		#	'offset':[x,y,z, qx,qy,qz,qw]
		#	('isFixed':True/False)
		#	} }
		self.boneGroups = {}

		#  List of Compliant.StructuralApi rigid bodies corresponding to 'boneGroups'
		self.rigids = []
		# where rigid bodies are stored
		self.boneNode = None

		# joints : {name:
		# body1, body2, type, offset1, offset2, limits
		#
		self.joints = {}
		# where compliant joints are stored
#		self.jointsNode = None

		#  List of Compliant.StructuralApi joints corresponding to 'joints'
		self.compliantJoints = []


		# skin : {
		#	'mesh':'/path/to/mesh.obj'
		#   	('texture':'/path/to/texture.png')
		#   	('numFrames':'nb')
		#       ('samplingMethod':'volume'/'surface') volume per default
		#   	('numGP':'nb')
		#	 }
		self.skin = None

		# where rigid/affine frame dofs are stored
		self.rigidNode = None
		self.affineNode = None

		# where shape function and mapped dofs are stored
		self.simNode = None

		# connectives/muscles : {name:
		#  {
		#   'mesh':/path/to/mesh.obj
		#   ('texture':/path/to/texture.png)
		#   ('connectedTo':[Entity1, Entity2])
		#   ('connectionROI':'holes'/'all'/'1 2 4 .. (list of vertices)' ) holes per default
		#   ('numFrames':'nb')
		#   ('samplingMethod':'volume'/'surface') volume per default
		#   ('numGP':'nb')
		#   ('line':/path/to/mesh.obj)
		#   ('fibers':/path/to/mesh.obj)
		#	} }
		self.connectives = {}

		self.muscles = {}

		# mappedEntity: {name:
		#  {mesh:/path/to/mesh.obj,
		#   (texture:/path/to/texture.png) 
		#	} }
		self.mappedEntity = {}

		# to label objects
		self.currentLab=1
		self.connectLab=''

		# where images are stored
		self.imageNode = None

	def __transform_pos(self,pos):
		return [self.translation[0]+self.scale[0]*pos[0], self.translation[1]+self.scale[1]*pos[1], self.translation[2]+self.scale[2]*pos[2]]

	def __transform_offset(self,offset):
		return [self.translation[0]+self.scale[0]*offset[0], self.translation[1]+self.scale[1]*offset[1], self.translation[2]+self.scale[2]*offset[2], offset[3],offset[4],offset[5],offset[6]]

	def __transform_inertia(self,i):
		return [self.scale[0]*self.scale[0]*i[0], self.scale[1]*self.scale[1]*i[1], self.scale[2]*self.scale[2]*i[2]]

	def addRigidBones(self, drawMass=False):
		""" add a node 'bones' and fill rigid bodies from 'boneGroups'
		""" 
		self.boneNode = self.node.createChild('bones')	

		for gname,g in self.boneGroups.iteritems():
			r = Compliant.StructuralAPI.RigidBody( self.boneNode, gname )

			g['node']=r.node
                        transformed_offset = self.__transform_offset(g['offset'])

                        mi = SofaPython.mass.RigidMassInfo()
                        mi.mass = g['mass']
                        mi.com = [transformed_offset[0],transformed_offset[1],transformed_offset[2]]
                        mi.diagonal_inertia=self.__transform_inertia(g['inertia'])
                        mi.inertia_rotation= [transformed_offset[3],transformed_offset[4],transformed_offset[5],transformed_offset[6]]
                        r.setFromRigidInfo(mi,  inertia_forces = False )

#                        r.setManually( transformed_offset , g['mass'] , self.__transform_inertia(g['inertia']) )
#                        r.framecom.translation = [transformed_offset[0],transformed_offset[1],transformed_offset[2]]
#                        r.framecom.rotation = [transformed_offset[3],transformed_offset[4],transformed_offset[5],transformed_offset[6]]
			if drawMass is True:
				r.mass.findData('draw').value=1

#			r.mass.findData('rayleighMass').value=1

			if 'isFixed' in g:
				if g['isFixed']==True:
					r.node.createObject('FixedConstraint', indices = '0' )
	
			for b in g['parts']:
				if b in self.bones :		
					col = r.addCollisionMesh( self.bones[b]['mesh'], self.scale )
					self.bones[b]['collision']=col
					if 'useLDI' in self.bones[b]:
						if self.bones[b]['useLDI']==True:
							col.topology.tags='LDI'
					if 'contactStiffness' in self.bones[b]:
						col.triangles.contactStiffness=self.bones[b]['contactStiffness']

					col.node.name = b
					# vis = col.addVisualModel()
			   		vis = col.node.createChild( 'visual' ) 
					if 'texture' in self.bones[b] :
						text=self.bones[b]['texture']
					else:
						text=''
					if 'color' in self.bones[b]:
						col = self.bones[b]['color']
					else:
						col = '1 1 1 1'
			   		vis.createObject('VisualModel', name = 'VisualModel', fileMesh = self.bones[b]['mesh'], texturename=text,color=col, scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation) )
			   		vis.createObject('IdentityMapping', name='mapping')
			self.rigids.append(r)
		return True

	
	def mapRigidBodies(self):
		""" map rigid dofs in a single mechanical state
		""" 
		if self.boneNode is None:
			print 'insert rigid bodies first'
			return False

		self.rigidNode = self.boneNode.createChild('dofRigid')

		dofpos=''
		for g in self.boneGroups:
			dofpos += tostr( self.__transform_offset(self.boneGroups[g]['offset']) ) + ' '
		self.rigidNode.createObject('MechanicalObject', template='Rigid', name='dof', showObject='false' , position=dofpos)
		input = ''
		indexPairs = ''
		for i,r in enumerate(self.rigids):
			input = input + '@../'+r.node.name+'/ '
			indexPairs = indexPairs + str(i) + ' 0 '
		self.rigidNode.createObject('SubsetMultiMapping', name='mapping', template = 'Rigid,Rigid', input = input ,output = '@./', indexPairs=indexPairs )
		return True

	def __findGroup(self,boneName):
		""" return group name containing a given bone
		"""
		for g in self.boneGroups:
			if boneName in self.boneGroups[g]['parts']:
				return g
		return None


	def __findRigid(self,boneName):
		""" return rigid body containing a given bone
		"""
		for r in self.rigids:
			if boneName in self.boneGroups[r.node.name]['parts']:
				return r
		return None


	def addJoints(self, showJointScale=0):
		""" add a node 'joints' and fill compliant joints from 'joints'
		""" 

#		self.jointsNode = self.boneNode.createChild('joints')

		self.compliantJoints = []
	        for jname,joint in self.joints.iteritems():

			p= self.__findRigid(joint['body1'])
			c= self.__findRigid(joint['body2'])
			if p!=None and c!=None:
				op = p.addOffset( jname, self.__transform_offset(joint['offset1']) )
				oc = c.addOffset( jname, self.__transform_offset(joint['offset2']) )

				if showJointScale != 0 :
					op.dofs.findData('showObject').value=1
					op.dofs.findData('showObjectScale').value=showJointScale
					oc.dofs.findData('showObject').value=1
					oc.dofs.findData('showObjectScale').value=showJointScale
				compliance =0
				if 'compliance' in joint:
					compliance = joint['compliance']

				#TODO: handle all joint types and limits
				if joint['type'] == 'none':
					cj = Compliant.StructuralAPI.BallAndSocketRigidJoint ( jname, op.node, oc.node, compliance )
					cj.node.removeChild(cj.constraint.node)

				if joint['type'] == 'hinge':
					cj = Compliant.StructuralAPI.HingeRigidJoint (joint['axis'], jname, op.node, oc.node, compliance )
					if 'limits' in joint:
						cj.addLimits( joint['limits'][0],joint['limits'][1] )

				if joint['type'] == 'spherical':
					cj = Compliant.StructuralAPI.BallAndSocketRigidJoint (jname, op.node, oc.node, compliance )
		      
		      		self.compliantJoints.append( cj )
				joint['compliantJoint']=cj

		return True


	def checkConnections(self):
		for name,connective in self.connectives.iteritems():
			for ct in connective['connectedTo']:
				if not ct in self.bones and not ct in self.connectives:
					print name,'connected to undefined structure',ct
					return False
		return True


	def __fillLabel(self,item):
		item['label']=str(self.currentLab)
		item['attachLabel']=str(self.currentLab)
		self.currentLab+=1
		# assign different label for attachement ?
		if 'connectedTo' in item:
			if len(item['connectedTo'])!=0:
				if 'connectionROI' in item:
					if item['connectionROI']!='all':
						item['attachLabel']=str(self.currentLab)
						self.currentLab+=1
				else:
					item['attachLabel']=str(self.currentLab)
					self.currentLab+=1

	def fillLabels(self):
		""" give unique labels to all defined entities and attachements
		"""
		self.currentLab=1
		for i in self.boneGroups.values():
			for b in i['parts']:
				if b in self.bones :		
					self.__fillLabel(self.bones[b])
					self.currentLab-=1 # keep same label for all bones of the group
			self.__fillLabel(i)
		for i in self.connectives.values():
			self.__fillLabel(i)
		for i in self.muscles.values():
			self.__fillLabel(i)
		if self.skin is not None :
			self.__fillLabel(self.skin)
			self.skin['surfaceLabel']=str(self.currentLab)
			self.currentLab+=1


	def __getLabels(self,item):
		labels=None		
		if 'label' in item : 
			labels=str(item['label'])
		if 'attachLabel' in item :
			labels+=' '+str(item['attachLabel'])
		if 'surfaceLabel' in item :
			labels+=' '+str(item['surfaceLabel'])
		return labels

	def __computeConnectionLabel(self,item):
		if 'connectedTo' in item:
			for i in item['connectedTo']:
				if i in self.bones:
					self.connectLab+= item['attachLabel'] + ' ' + self.bones[i]['label'] + ' '
				if i in self.connectives:
					self.connectLab+= item['attachLabel'] + ' ' + self.connectives[i]['label'] + ' '
				if i in self.muscles:
					self.connectLab+= item['attachLabel'] + ' ' + self.muscles[i]['label'] + ' '

	def computeConnectionLabels(self):
		""" return a string with the juxtaposed connected labels
		this is the string expected by MergeBranchingImages
		"""
		self.connectLab=''

		# attach all tissues to fat
		if self.skin is not None :			
			for i in xrange(1,int(self.skin['label']) ):
				self.connectLab+= str(i)+' '+self.skin['label']+' '
		# attach other tissues based on 'connectedTo' List
		for i in self.connectives.values():
			self.__computeConnectionLabel(i)
		for i in self.muscles.values():
			self.__computeConnectionLabel(i)


	def __branchingImageFromMesh(self,name,item,scaled_voxelSize,padSize,bis,meshes):
			self.imageNode.createObject('MeshObjLoader', filename=item['mesh'], triangulate='1', name='loader_'+name, scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
                        self.imageNode.createObject('MeshClosingEngine', name='closing_'+name, inputPosition='@loader_'+name+'.position', inputTriangles='@loader_'+name+'.triangles')
                        meshes.append('closing_'+name)
                        roiIndices=''
			if 'connectionROI' in item:
				if item['connectionROI']!='all' and item['connectionROI']!='holes':
                                        roiIndices=str(item['connectionROI'].split()).replace('\'','')
                        if roiIndices=='':
                            roiIndices='@closing_'+name+'.indices'

                        self.imageNode.createObject('MeshToImageEngine', template='ImageUC', name='rasterizer_'+name, position='@closing_'+name+'.position', triangles='@closing_'+name+'.triangles', voxelSize=tostr(scaled_voxelSize), padSize=padSize, rotateImage='false', value=item['label'], insideValue=item['label'], roiValue=item['attachLabel'],roiIndices=roiIndices, connectivity='6', gridSnap='1')
	  		self.imageNode.createObject('ImageToBranchingImageConverter', name ='bi_'+name, inputImage='@rasterizer_'+name+'.image', inputTransform='@rasterizer_'+name+'.transform', coarseningLevels='0', superimpositionType='0')
			bis.append('bi_'+name)

	def computeLabelImage(self,voxelSize,padSize=1):
		""" add a node 'image', generate a branching image for each entity, and merge them based on ConnectionLabels
		    output: branchingImage of labels
		""" 
		self.imageNode = self.node.createChild('image')
		bis=[]
		meshesNotFat=[]

		scaled_voxelSize = [float(i)*float(voxelSize) for i in self.scale]

		for gname,g in self.boneGroups.iteritems():
			loaders=[]
			for b in g['parts']:
				if b in self.bones :		
					self.imageNode.createObject('MeshObjLoader', filename=self.bones[b]['mesh'], triangulate='1', name='loader_'+b, scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
					loaders.append('loader_'+b)
			self.imageNode.createObject('MergeMeshes', name='mesh_'+gname, nbMeshes=len(loaders), **dict( { 'position'+str(i+1): '@./'+item+'.position' for i,item in enumerate(loaders) }, **{ 'triangles'+str(i+1): '@./'+item+'.triangles' for i,item in enumerate(loaders) } ) )
                        self.imageNode.createObject('MeshClosingEngine', name='closing_'+gname, inputPosition='@mesh_'+gname+'.position', inputTriangles='@mesh_'+gname+'.triangles')
                        meshesNotFat.append('closing_'+gname)
#			self.imageNode.createObject('VisualModel', position='@mesh_'+gname+'.position', triangles='@mesh_'+gname+'.triangles')
                        self.imageNode.createObject('MeshToImageEngine', template='ImageUC', name='rasterizer_'+gname, position='@closing_'+gname+'.position', triangles='@closing_'+gname+'.triangles', voxelSize=tostr(scaled_voxelSize), padSize=padSize, rotateImage='false', value=g['label'], insideValue=g['label'], connectivity='6', gridSnap='1')
	  		self.imageNode.createObject('ImageToBranchingImageConverter', name ='bi_'+gname, inputImage='@rasterizer_'+gname+'.image', inputTransform='@rasterizer_'+gname+'.transform', coarseningLevels='0', superimpositionType='0')
			bis.append('bi_'+gname)
#			self.imageNode.createObject('ImageViewer', image='@rasterizer_'+gname+'.image', transform='@rasterizer_'+gname+'.transform')

		for name,i in self.connectives.iteritems():
			self.__branchingImageFromMesh(name,i,scaled_voxelSize,padSize,bis,meshesNotFat)

		for name,i in self.muscles.iteritems():
			self.__branchingImageFromMesh(name,i,scaled_voxelSize,padSize,bis,meshesNotFat)

		if self.skin is not None :
			self.imageNode.createObject('MeshObjLoader', filename=self.skin['mesh'], triangulate='1', name='loader_skin', scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
                        self.imageNode.createObject('MeshClosingEngine', name='closing_skin', inputPosition='@loader_skin.position', inputTriangles='@loader_skin.triangles')
                        # draw bones as empty space in fat
                        dictFat = dict(dict(dict({ 'position'+str(i+2): '@./'+item+'.position' for i,item in enumerate(meshesNotFat) },**{ 'triangles'+str(i+2): '@./'+item+'.triangles' for i,item in enumerate(meshesNotFat) }),**{ 'value'+str(i+2): 0 for i,item in enumerate(meshesNotFat) } ),**{'insideValue'+str(i+2): 0 for i,item in enumerate(meshesNotFat)})
			# add skin surface at the end 
			indexSkin= str(2+len(meshesNotFat))
                        dictFat.update(dict(dict(dict({'position'+indexSkin : '@closing_skin.position'},**{'triangles'+indexSkin : '@closing_skin.triangles'}),**{'value'+indexSkin : self.skin['surfaceLabel']}),**{'insideValue'+indexSkin : 0}))
			# rasterize fat then bones then skin
                        self.imageNode.createObject('MeshToImageEngine', template='ImageUC', name='rasterizer_skin', voxelSize=tostr(scaled_voxelSize), padSize=padSize, rotateImage='false', closingValue=self.skin['label'], position='@closing_skin.position', triangles='@closing_skin.triangles', value=self.skin['label'], insideValue=self.skin['label'], nbMeshes=2+len(meshesNotFat), connectivity='6', gridSnap='1', **dictFat)
			self.imageNode.createObject('ImageToBranchingImageConverter', name ='bi_skin', inputImage='@rasterizer_skin.image', inputTransform='@rasterizer_skin.transform', coarseningLevels='0', superimpositionType='0')
			bis.append('bi_skin')

#			self.imageNode.createObject('ImageViewer', image='@rasterizer_skin.image', transform='@rasterizer_skin.transform')

		# Merge branching images based on connections
		label = self.imageNode.createObject('MergeBranchingImages', name='label', nbImages=len(bis), connectLabels=self.connectLab, connectivity='7', **dict({ 'image'+str(i+1): '@./'+item+'.outputBranchingImage' for i,item in enumerate(bis) },**{ 'transform'+str(i+1): '@./'+item+'.outputTransform' for i,item in enumerate(bis) }) )

		return label

	def visuLabelImage(self):
		""" visualize label image
		""" 
		self.imageNode.createObject('BranchingImageToImageConverter', name='biconverter', inputBranchingImage='@label.branchingImage', conversionType='3')
		self.imageNode.createObject('ImageViewer', image='@biconverter.image', transform='@label.transform')

	def exportLabelImage(self,folder):
		""" export label image
		""" 
		self.imageNode.createObject('ImageExporter', template="BranchingImageUC", image="@label.branchingImage", transform="@label.transform", filename=folder+"/label.mhd", exportAtEnd="1", printLog="1")

	def importLabelImage(self,folder):
		""" import label image
		""" 
		if self.imageNode == None:
			self.imageNode = self.node.createChild('image')
		self.imageNode.createObject('ImageContainer',template='BranchingImageUC',name='label',filename=folder+'/label.mhd',drawBB='0')


	def convertLabelImage(self,name,value_bone,value_connective,value_muscle,value_fat,value_skin,visualize=False):
		""" create an image from labels given values of the transfer function
		""" 
		Map='0 0 '
		for i in self.boneGroups.values():
			Map+= i['label']+' '+str(value_bone)+' '
			Map+= i['attachLabel']+' '+str(value_bone)+' '
		for i in self.connectives.values():
			Map+= i['label']+' '+str(value_connective)+' '
			Map+= i['attachLabel']+' '+str(value_connective)+' '
		for i in self.muscles.values():
			Map+= i['label']+' '+str(value_muscle)+' '
			Map+= i['attachLabel']+' '+str(value_muscle)+' '
		if self.skin is not None:
			Map+= ' '+str(self.skin['label'])+' '+str(value_fat)+' '
			Map+= ' '+str(self.skin['surfaceLabel'])+' '+str(value_skin)+' '
		self.imageNode.createObject('TransferFunction', name='TF_'+name, template='BranchingImageUC,BranchingImageD', inputImage='@label.branchingImage', param=Map)
		img = self.imageNode.createObject('ImageContainer', template='BranchingImageD', name=name, branchingImage='@TF_'+name+'.outputImage', transform='@label.transform', drawBB='false')

		if visualize==True:
			self.imageNode.createObject('BranchingImageToImageConverter', name='biconv_'+name, template='BranchingImageD,ImageD', inputBranchingImage='@'+name+'.branchingImage', conversionType='3')
			self.imageNode.createObject('ImageViewer', template='ImageD', image='@biconv_'+name+'.image', transform='@label.transform')
		return img



	# hack to have a point inside each rigid, so that shape functions and sampling can be done correctly 
	# WARNING:  these points may be superimposed on other meshes.
	def __getPositionsInRigids(self):
		rigid_pos=''
		for g in self.boneGroups.values():
			rigid_pos += tostr(self.__transform_pos(getObjFirstVertex(self.bones[g['parts'][0]]['mesh'])))+' '  
		return rigid_pos

	def sampleAffineFrames(self,numFrames,imageName='stiffness',showObjectScale='0.01'):
		""" sample new frames in soft tissues, given the rigid ones 
		    imageName is an input BranchingImageD to bias the distances
		    and merge Affine/rigid samples
		""" 
		self.affineNode = self.node.createChild('dofAffine')
		self.affineNode.createObject('ImageSampler', template='BranchingImageD', name='sampler', src='@../image/'+imageName, method='1', param=str(numFrames)+' 1', fixedPosition=self.__getPositionsInRigids())
		self.affineNode.createObject('MechanicalObject', template='Affine', name='dof', showObject='true', showObjectScale=showObjectScale, position='@sampler.position' )
		self.affineNode.createObject('MergeMeshes', name='mergedDofs', nbMeshes='2', position1='@sampler.fixedPosition',  position2='@sampler.position' )


	def __sampleObject(self,name,numFrames,samplers,samplingMethod):
		if samplingMethod=='surface':
			self.imageNode.createObject('MeshSampler', name='sampler_'+name, position='@loader_'+name+'.position', number=str(numFrames))
			samplers.append('@sampler_'+name+'.outputPosition')
		else :
			self.imageNode.createObject('ImageSampler', template='ImageUC', name='sampler_'+name, image='@rasterizer_'+name+'.image', transform='@rasterizer_'+name+'.transform', method='1', param=str(numFrames)+' 1')
			samplers.append('@sampler_'+name+'.position')

	def sampleAffineFrames_PerObject(self,showObjectScale='0.01'):
		""" sample new frames in soft tissues, organ per organ,
		    merge them in a single mechanical object  
		    and merge Affine/rigid samples
		""" 
		samplers=[]
		for name,i in self.connectives.iteritems():
			if 'numFrames' in i:
				samplingMethod = 'volume'
				if 'samplingMethod' in i:
					samplingMethod = i['samplingMethod']
				self.__sampleObject(name,i['numFrames'],samplers,samplingMethod)

		for name,i in self.muscles.iteritems():
			if 'numFrames' in i:
				samplingMethod = 'volume'
				if 'samplingMethod' in i:
					samplingMethod = i['samplingMethod']
				self.__sampleObject(name,i['numFrames'],samplers,samplingMethod)
		if self.skin is not None :
			if 'numFrames' in self.skin:
				samplingMethod = 'volume'
				if 'samplingMethod' in self.skin:
					samplingMethod = self.skin['samplingMethod']
				self.__sampleObject('skin',self.skin['numFrames'],samplers,samplingMethod)

		self.imageNode.createObject('MergeMeshes', name='mergedSamples', nbMeshes=len(samplers), **dict({ 'position'+str(i+1): item for i,item in enumerate(samplers) }) )

		self.affineNode = self.node.createChild('dofAffine')
		self.affineNode.createObject('MechanicalObject', template='Affine', name='dof', showObject='true', showObjectScale=showObjectScale, position='@../image/mergedSamples.position' )
		self.affineNode.createObject('MergeMeshes', name='mergedDofs', nbMeshes='2', position1=self.__getPositionsInRigids(),  position2='@../image/mergedSamples.position' )



	def __apply(self,node):
		""" propagate changes of dof position to children
		""" 
		for n in node.getChildren():
			m = n.getObject('mapping')
			if m is not None:
				m.reinit()
			m = n.getObject('VisualModel')
			if m is not None:
				m.init()
			self.__apply(n)
		return 0


	def transformFrames(self,translation,rotation):
		""" compute new frame position as rotated and translated rest_position
		"""
		q = quat.from_euler( [rotation[i]*math.pi/180. for i in xrange(3)] )
		
		if self.affineNode != None :
			dof = self.affineNode.getObject('dof')
			M = quat.to_matrix(q)
			pos_Str = ''		
			for pos0 in dof.rest_position:
				for i in xrange(3):
					val = translation[i]
					for j in xrange(3):
						val +=M[i][j]*pos0[j]
					pos_Str += str(val) + ' '
				pos_Str += '['
				for i in xrange(3):
					for j in xrange(3):
						val = 0
						for k in xrange(3):
							val += M[i][k]*pos0[3+3*k+j]
						pos_Str += str(val) + ' '
				pos_Str += ']'
			dof.position = pos_Str

		for r in self.rigids:
			t2 = quat.rotate(q, r.dofs.rest_position[0][:3])
			q2 = quat.prod(q,r.dofs.rest_position[0][3:7])
			pos_Str = ''	
			for i in xrange(3):
				pos_Str += str(t2[i]+translation[i]) + ' '
			for i in xrange(4):
				pos_Str += str(q2[i]) + ' '
			r.dofs.position = pos_Str

		# propagate change
		self.__apply(self.node)
		return 0

	def __computeNodeOffset(self):
		if self.rigidNode != None: # identify bone cell offset from rigid positions
			count=0
			for g in self.boneGroups.values():
				self.simNode.createObject('BranchingCellOffsetsFromPositions', name='cell_'+str(count), template='BranchingImageUC', position =tostr(self.__transform_pos(getObjFirstVertex(self.bones[g['parts'][0]]['mesh']))), src='@../../../image/label', labels=self.__getLabels(g))
				count+=1
			self.simNode.createObject('MergeVectors',name='cell_rigid',nbInputs=count,**dict( { 'input'+str(i+1): '@cell_'+str(i)+'.cell' for i in xrange(count) }))
		# TODO: check this
#		if self.affineNode != None: # identify soft tissue cell offset from affine positions
#			softLabels=''
#			if self.connectives is not None:
#				for i in self.connectives:
#					lab = self.__getLabels(i)
#					if lab is not None:
#						softLabels+=' '+lab
#			if self.muscles is not None:
#				for i in self.muscles:
#					lab = self.__getLabels(i)
#					if lab is not None:
#						softLabels+=' '+lab
#			if self.skin is not None:
#				lab = self.__getLabels(self.skin)
#				if lab is not None:
#					softLabels+=' '+lab
#			self.simNode.createObject('BranchingCellOffsetsFromPositions', name='cell_affine', template='BranchingImageUC', position='@../../../dofAffine/mergedDofs.position2', src='@../../../image/label', labels=softLabels)
#			if self.rigidNode != None: 
#				self.simNode.createObject('MergeVectors',name='cell',nbInputs='2',input1='@cell_rigid.output',input2='@cell_affine.cell')
		

	def computeShapeFunction(self,imageName='stiffness',nbRef='8'):
		""" compute voronoi shape function
		    imageName is an input BranchingImageD to bias the distances
		""" 

		if self.affineNode == None and self.rigidNode != None: # rigid dofs only 
			self.simNode = self.rigidNode.createChild('simu')
			self.__computeNodeOffset()
			self.simNode.createObject('VoronoiShapeFunction', name='SF', template='ShapeFunctiond,BranchingImageD', position=self.__getPositionsInRigids(), src='@../../../image/'+imageName, method='0', nbRef=nbRef, bias='true' , cell='@cell_rigid.output')
			self.imageNode.addChild(self.simNode)
		elif self.affineNode != None and self.rigidNode == None: # affine dofs only 
			self.simNode = self.affineNode.createChild('simu')
			self.simNode.createObject('VoronoiShapeFunction', name='SF', template='ShapeFunctiond,BranchingImageD', position='@../mergedDofs.position', src='@../../../image/'+imageName, method='0', nbRef=nbRef, bias='true' )
#			self.imageNode.addChild(self.simNode)
		else :	# rigid and affine dofs   
			self.simNode = self.rigidNode.createChild('simu')
			self.__computeNodeOffset()
			self.simNode.createObject('VoronoiShapeFunction', name='SF', template='ShapeFunctiond,BranchingImageD', position='@../../../dofAffine/mergedDofs.position', src='@../../../image/'+imageName, method='0', nbRef=nbRef, bias='true', cell='@cell_rigid.output')
			self.affineNode.addChild(self.simNode)


	def visuShapeFunction_weights(self):
		""" visualize ShapeFunction weights
		""" 
		self.simNode.createObject('BranchingImageToImageConverter', name='biconv_w', template='BranchingImageD,ImageD', inputBranchingImage='@SF.weights', conversionType='0' )
		self.simNode.createObject('ImageViewer', template='ImageD', image='@biconv_w.image', transform='@SF.transform')

	def visuShapeFunction_indices(self):
		""" visualize ShapeFunction indices
		""" 
		self.simNode.createObject('BranchingImageToImageConverter', name='biconv_ind', template='BranchingImageUI,ImageUI', inputBranchingImage='@SF.indices', conversionType='0' )
		self.simNode.createObject('ImageViewer', template='ImageUI', image='@biconv_ind.image', transform='@SF.transform')


	def exportShapeFunction(self,folder):
		""" export Shape Function images
		""" 
		self.simNode.createObject('ImageExporter', template="BranchingImageUI", image="@SF.indices", transform="@SF.transform", filename=folder+"/SF_indices.mhd", exportAtEnd="1", printLog="1")
		self.simNode.createObject('ImageExporter', template="BranchingImageD", image="@SF.weights", transform="@SF.transform", filename=folder+"/SF_weights.mhd", exportAtEnd="1", printLog="1")

	def importShapeFunction(self,folder):
		""" import Shape Function images
		""" 
		if self.simNode == None:
			if self.rigidNode != None :
				self.simNode = self.rigidNode.createChild('simu')
			else:
				self.simNode = self.affineNode.createChild('simu')
	
		self.simNode.createObject('ImageContainer',template='BranchingImageUI',name='SF_indices',filename=folder+'/SF_indices.mhd',drawBB='0')
		self.simNode.createObject('ImageContainer',template='BranchingImageD',name='SF_weights',filename=folder+'/SF_weights.mhd',drawBB='0')

		if self.affineNode == None : # rigid dofs only 
			self.simNode.createObject('ImageShapeFunctionContainer', name='SF', template='ShapeFunctiond,BranchingImageUC', transform='@SF_weights.transform', weights='@SF_weights.image', indices='@SF_indices.image')
			self.imageNode.addChild(self.simNode)
		else :	# rigid and affine dofs 
#			self.simNode.createObject('MergeMeshes', name='mergedSamples', nbMeshes='2', position1='@../../../dofAffine/sampler.fixedPosition',  position2='@../../../dofAffine/sampler.position' )
			self.simNode.createObject('ImageShapeFunctionContainer', name='SF', template='ShapeFunctiond,BranchingImageUC', transform='@SF_weights.transform', weights='@SF_weights.image', indices='@SF_indices.image')
			self.affineNode.addChild(self.simNode)


	def createAffineMass(self,densityImage='density',lumping='0'):
		if self.affineNode != None and self.imageNode != None  : 
			imagepath = '@../../../image/' if self.rigidNode is None else '@../../../../image/'
			node = self.simNode.createChild('Mass')
			node.createObject('MechanicalObject', template='Vec3d')
			self.__createmapping(node,'Vec3d','','0')
			node.createObject('BranchingImageToImageConverter', name='biconv_density', template='BranchingImageD,ImageD', inputBranchingImage=imagepath+densityImage+'.branchingImage', conversionType='0') # MassFromDensity on branching images does not exist yet 
			node.createObject('MassFromDensity',  name="MassFromDensity",  template="Affine,ImageD", image="@biconv_density.image", transform=imagepath+densityImage+'.transform', lumping=lumping)
			self.affineNode.createObject('AffineMass', massMatrix="@simu/Mass/MassFromDensity.massMatrix")



	def __createmapping(self,node,outType,cell,assemble):
		if self.affineNode == None and self.rigidNode != None :   # rigid dofs only
                        node.createObject('LinearMapping', name='mapping', template='Rigid,'+outType, shapeFunction='SF', cell=cell, input='@../../../../bones/dofRigid', output='@.',assemble=assemble,geometricStiffness=2)
		elif self.affineNode != None and self.rigidNode == None :   # affine dofs only
                        node.createObject('LinearMapping', name='mapping', template='Affine,'+outType, shapeFunction='SF', cell=cell, input='@../../../dofAffine', output='@.',assemble=assemble,geometricStiffness=2)
		else :	# rigid and affine dofs
                        node.createObject('LinearMultiMapping', name='mapping', template='Rigid,Affine,'+outType, shapeFunction='SF',  cell=cell, input1='@../../../../bones/dofRigid', input2='@../../../../dofAffine', output='@.', assemble=assemble,geometricStiffness=2)

	def __mapMesh(self,name,mesh,assemble,labels=None):		
		node = self.simNode.createChild(name)
		node.createObject('MeshObjLoader', filename=mesh, triangulate='1', name='loader', scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
		node.createObject('Mesh', name='mesh', src='@loader' )
		node.createObject('MechanicalObject',  useMask='0' )
#		node.createObject('UniformMass', totalMass='0.1') 
		cell=''
		if labels!=None : # mask shape functions using label
			node.createObject('BranchingCellOffsetsFromPositions', name='cell', template='BranchingImageUC', position ='@mesh.position', src='@../../../../image/label', labels=labels)
			cell='@cell.cell'
		self.__createmapping(node,'Vec3d',cell,assemble)
		return node

	def __mapVisual(self,name,item,displayFlags,color):		
		node = self.simNode.createChild(name)
		node.createObject('VisualStyle', displayFlags=displayFlags )
		if 'texture' in item :
			text=item['texture']
		else:
			text=''
		node.createObject('VisualModel', name='VisualModel', fileMesh=item['mesh'],  texturename=text, color=color, scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
		cell=''
		labels=self.__getLabels(item)
		if labels!=None :
			node.createObject('BranchingCellOffsetsFromPositions', name='cell', template='BranchingImageUC', position ='@VisualModel.position', src='@../../../../image/label', labels=labels)
			cell='@cell.cell'
		self.__createmapping(node,'ExtVec3f',cell,'0')
		return node

	def __mapCollision(self,name,item,assemble):
		node=self.__mapMesh(name,item['mesh'],assemble, self.__getLabels(item))
		if 'useLDI' in item:
			if item['useLDI']==True:		
				node.getObject('mesh').tags='LDI'
		if 'contactStiffness' in item:
			node.createObject('TriangleModel', name='triangles', contactStiffness=item['contactStiffness'])
		return node

	def __mapCollisionAndVisual(self,name,item,assemble,displayFlags,color):
		colnode = self.__mapCollision(name,item,assemble)
		visunode = colnode.createChild('visual')
		visunode.createObject('VisualStyle', displayFlags=displayFlags )
		if 'texture' in item :
			text=item['texture']
		else:
			text=''
		visunode.createObject('VisualModel', name='VisualModel', fileMesh=item['mesh'],  texturename=text, color=color, scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
		visunode.createObject('IdentityMapping', name='mapping')


	def addMesh_connectives(self,visualOnly=True,assemble='0',displayFlags='',color='1 1 1 1'):
		for name,i in self.connectives.iteritems():
			if 'color' in i:
				col = i['color']
			else:
				col = color
			if visualOnly==True:
				self.__mapVisual(name,i,displayFlags,col)
			elif 'hideVisual' in displayFlags:	
				self.__mapCollision(name,i,assemble)
			else :
				self.__mapCollisionAndVisual(name,i,assemble,displayFlags,col)

	def addMesh_muscles(self,visualOnly=True,assemble='0',displayFlags='',color='1 1 1 1'):
		for name,i in self.muscles.iteritems():
			if 'color' in i:
				col = i['color']
			else:
				col = color
			if visualOnly==True:
				self.__mapVisual(name,i,displayFlags,col)
			elif 'hideVisual' in displayFlags:	
				self.__mapCollision(name,i,assemble)
			else :
				self.__mapCollisionAndVisual(name,i,assemble,displayFlags,col)

	def addMesh_entities(self,visualOnly=True,assemble='0',displayFlags='',color='1 1 1 1'):
		for name,i in self.mappedEntity.iteritems():
			if 'color' in i:
				col = i['color']
			else:
				col = color
			if visualOnly==True:
				self.__mapVisual(name,i,displayFlags,col)
			elif 'hideVisual' in displayFlags:	
				self.__mapCollision(name,i,assemble)
			else :
				self.__mapCollisionAndVisual(name,i,assemble,displayFlags,col)

	def addMesh_skin(self,visualOnly=True,assemble='0',displayFlags='showWireframe',color='1 1 1 1'):
		if self.skin is not None:
			if 'color' in self.skin:
				col = self.skin['color']
			else:
				col = color
			if visualOnly==True:
				self.__mapVisual('skin',self.skin,displayFlags,col)
			elif 'hideVisual' in displayFlags:	
				self.__mapCollision('skin',i,assemble)
			else :
				self.__mapCollisionAndVisual('skin',self.skin,assemble,displayFlags,col)



	def __addBehavior_volume(self,name,numGP, labels,youngM,poissonRatio,order='1',assemble='0',showSamplesScale='0', projective=False, importGP=False, folder=''):
		node= self.simNode.createChild('behavior_'+name)
		if importGP is True and folder!='':
			if folder not in sys.path:
				sys.path.insert(0, folder)
			__import__('gausspoints_'+name).loadGPs(node)
		else:
			node.createObject('ImageGaussPointSampler', name='sampler', template='BranchingImageD,BranchingImageUC',  indices='@../SF.indices', weights='@../SF.weights', transform='@../SF.transform', method='2', order=order, targetNumber=numGP, mask='@image/label.image', maskLabels=labels,  clearData='true', showSamplesScale=showSamplesScale)
			if folder!='':
				node.createObject('PythonScriptController', filename=self.__file, classname='exportGP', variables=folder+'/gausspoints_'+name)
				
		node.createObject('MechanicalObject', template='F33'+order)
		self.__createmapping(node,'F33'+order,'',assemble)
		if projective is True:
			node.createObject('ProjectiveForceField',  template='F33'+order, youngModulus=youngM, viscosity='0', assemble=assemble, isCompliance='0') 
		else:
			ENode= node.createChild('E')
			ENode.createObject('MechanicalObject',  template='E33'+order, name='E')
			ENode.createObject('CorotationalStrainMapping', name='mapping', template='F33'+order+',E33'+order, assemble=assemble)
			ENode.createObject('HookeForceField',  name='ff', template='E33'+order, youngModulus=youngM, poissonRatio=poissonRatio, viscosity='0', assemble=assemble, isCompliance='0') 
	#		ENode.createObject('PythonScriptController', filename='VonMisesStressFrames', classname='ColorMap', variables=showStress)


	def addBehavior_fat(self,youngM,poissonRatio,order='1',assemble='0',showSamplesScale='0', projective=False, importGP=False, folder=''):
		if self.skin is not None:
			if 'numGP' in self.skin or importGP is True:
				self.__addBehavior_volume('fat',self.skin['numGP'],self.__getLabels(self.skin), youngM, poissonRatio,order,assemble,showSamplesScale,projective, importGP,folder)

	def addBehavior_skin(self,youngM,poissonRatio,order='1',assemble='0',showSamplesScale='0', projective=False, importGP=False, folder=''):
		if self.skin is not None:
			if 'numGP' in self.skin or importGP is True:
				self.__addBehavior_volume('skin',self.skin['numGP'],str(self.skin['surfaceLabel']), youngM, poissonRatio,order,assemble,showSamplesScale,projective, importGP,folder)

	def addBehavior_connective(self,youngM,poissonRatio,order='1',assemble='0',showSamplesScale='0', projective=False, importGP=False, folder=''):
		for name,item in self.connectives.iteritems():
			if 'numGP' in item or importGP is True:
				self.__addBehavior_volume(name,item['numGP'],self.__getLabels(item), youngM, poissonRatio,order,assemble,showSamplesScale,projective, importGP,folder)

	def addBehavior_muscle(self,youngM,poissonRatio,order='1',assemble='0',showSamplesScale='0', projective=False, importGP=False, folder=''):
		for name,item in self.muscles.iteritems():
			if 'numGP' in item or importGP is True:
				self.__addBehavior_volume(name,item['numGP'],self.__getLabels(item), youngM, poissonRatio,order,assemble,showSamplesScale,projective, importGP,folder)


	def __addBehavior_springs(self,name,item,stiffness1,strainlimit=0,stiffness2=0,viscosity=0,radius=0,color='auto',assemble='0'):
			colnode = self.__mapMesh('line_'+name,item['line'],assemble, self.__getLabels(item))
#			colnode.createObject('VisualStyle', displayFlags="showCollisionModels" )

#			extensionsNode = colnode.createChild('extensionsNode')
#			extensionsNode.createObject('MechanicalObject', template="Vec1d")
#			extensionsNode.createObject('EdgeSetTopologyContainer', edges="@../mesh.edges")
#			extensionsNode.createObject('DistanceMapping', name='mapping', template="Vec3d,Vec1d", input="@../", output="@./")
#			extensionsNode.createObject('UniformCompliance', template="Vec1d", compliance=1./stiffness, dampingRatio="0", isCompliance='0')
#			limitsNode = extensionsNode.createChild('limits')
#			limitsNode.createObject('MechanicalObject', template="Vec1d")
#			limitsNode.createObject('OffsetMapping', name='mapping', offsets="0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5 0.5", inverted="1")
#			limitsNode.createObject('UniformCompliance',template="Vec1d", compliance=1./young_connective, isCompliance=isCompliance)
#			limitsNode.createObject('ConstraintValue')
#			limitsNode.createObject('UnilateralConstraint')

			colnode.createObject('BarycentricShapeFunction', template="ShapeFunctiond")
			fnode = colnode.createChild('F')
			fnode.createObject('TopologyGaussPointSampler', name="sampler", inPosition="@../mesh.position", showSamplesScale="0", method="0", order="1")
			fnode.createObject('MechanicalObject', template="F311")
			fnode.createObject('LinearMapping', template="Vec3d,F311", assemble=assemble)
			enode = fnode.createChild('E')
			enode.createObject('MechanicalObject', name='strain',template="E311")
			enode.createObject('CorotationalStrainMapping', template="F311,E311", geometricStiffness="true", assemble=assemble)
			if stiffness1!=0:
				enode.createObject('HookeForceField', template="E311", youngModulus=stiffness1, poissonRatio="0", viscosity=viscosity, isCompliance='0', assemble=assemble) # suppose small stiffness 
			if strainlimit!=0:
				enode2 = enode.createChild('limits')
				enode2.createObject('MechanicalObject', template="E311")
				enode2.createObject('RelativeStrainMapping', template="E311,E311", offset=strainlimit,  inverted="1", assemble=assemble)
				enode2.createObject('HookeForceField', template="E311", youngModulus=stiffness2, poissonRatio="0", viscosity=viscosity, isCompliance='1', assemble=assemble) # suppose high stiffness -> compliance
				enode2.createObject('UnilateralConstraint')
				enode2.createObject('ConstraintValue')

			if radius!=0:
				if color=='auto':
					colnode.createObject('OglCylinderModel',name='VisualModel',radius=radius,color='red')
					colnode.createObject('PythonScriptController', filename=self.__file, classname="ColorMap_Lines",variables=str(2.*strainlimit)) 
				else :
					colnode.createObject('OglCylinderModel',name='VisualModel',radius=radius,color=color)
					


	def addBehavior_connective_springs(self,stiffness1,strainlimit=0,stiffness2=0,viscosity=0,radius=0,color='auto',assemble='0'):
		for name,item in self.connectives.iteritems():
			if 'line' in item:
				if 'strainlimit' in item:
					self.__addBehavior_springs(name,item,stiffness1,item['strainlimit'],stiffness2,viscosity,radius,color,assemble)
				else:
					self.__addBehavior_springs(name,item,stiffness1,strainlimit,stiffness2,viscosity,radius,color,assemble)

	def addBehavior_muscle_springs(self,stiffness1,strainlimit=0,stiffness2=0,viscosity=0,radius=0,color='auto',assemble='0'):
		for name,item in self.muscles.iteritems():
			if 'line' in item:
				if 'strainlimit' in item:
					self.__addBehavior_springs(name,item,stiffness1,item['strainlimit'],stiffness2,viscosity,radius,color,assemble)
				else:
					self.__addBehavior_springs(name,item,stiffness1,strainlimit,stiffness2,viscosity,radius,color,assemble)


	def addVisual_connective_extensionsAlongfibers(self,maxdispvalue=2.0):
		for name,item in self.connectives.iteritems():
			if 'fibers' in item:
				colnode = self.__mapMesh('fibers_'+name,item['fibers'],'0', self.__getLabels(item))
				colnode.getObject('mapping').mapForces=False
				colnode.createObject('VisualStyle', displayFlags="hideCollisionModels" )
				extensionsNode = colnode.createChild('extensionsNode')
				extensionsNode.createObject('MechanicalObject', name='dofs', template="Vec1d")
				extensionsNode.createObject('EdgeSetTopologyContainer', name='edges', edges="@../mesh.edges")
				extensionsNode.createObject('DistanceMapping', name='mapping', template="Vec3d,Vec1d", input="@../", output="@./")
				visNode = colnode.createChild('ColorMap')
				visNode.createObject('MeshObjLoader', filename=item['mesh'], triangulate='1', name='loader', scale3d=tostr(self.scale), translation=tostr(self.translation),rotation=tostr(self.rotation))
				visNode.createObject('TriangleSetTopologyContainer',name='topo', src='@loader')
				visNode.createObject('DataDisplay',name='DataDisplay',maximalRange="true")
				visNode.createObject('ColorMap',colorScheme='Blue to Red', showLegend="1")
				visNode.createObject('IdentityMapping', name='mapping',input='@..', output='@.')
				colnode.createObject('PythonScriptController', filename=self.__file, classname="ColorMap_Fibers",variables=str(maxdispvalue)) 


def hsv_to_rgb(h, s, v):
        if s == 0.0: return [v, v, v]
        i = int(h/60.) # XXX assume int() truncates!
        f = (h/60.)-i; p,q,t = v*(1.-s), v*(1.-s*f), v*(1.-s*(1.-f)); i%=6
        if i == 0: return [v, t, p]
        if i == 1: return [q, v, p]
        if i == 2: return [p, v, t]
        if i == 3: return [p, q, v]
        if i == 4: return [t, p, v]
        if i == 5: return [v, p, q]
	

class ColorMap_Lines(Sofa.PythonScriptController):
	def createGraph(self,node):
		self.max = float(self.variables[0][0])
		if self.max <0:
			self.max=0
			self.min = self.max-1.0
		else:
			self.min = 0

		self.strain = node.getObject('F/E/strain')
		self.visual = node.getObject('VisualModel')
		
		return 0

	def onEndAnimationStep(self,dt):
		maxStrain = 0.0
		for s in self.strain.position:
			if s[0]>maxStrain:
				maxStrain= s[0]
#			averageStrain+= s[0]
#		averageStrain/= len(self.strain.position)
		if maxStrain>self.max:
			maxStrain=self.max
		if maxStrain<self.min:
			maxStrain=self.min
		val = (maxStrain-self.min)/(self.max-self.min)
#		color = hsv_to_rgb((1.-val)*240., 1, 0.8)
		color=[val,0,(1.-val)*0.5]		
		self.visual.color=str(color[0])+' '+str(color[1])+' '+str(color[2])+' 1'
		self.visual.reinit()
		return 0



class ColorMap_Fibers(Sofa.PythonScriptController):
	def createGraph(self,node):
		self.max = float(self.variables[0][0])

		self.dist = node.getChild('extensionsNode').getObject('dofs')
		self.mapping = node.getChild('extensionsNode').getObject('mapping')
		self.disp = node.getChild('ColorMap').getObject('DataDisplay')
		nbp = len(node.getObject('mesh').position)
		self.disp.pointData= tostr([self.max]*nbp)
		
		# points to edges map 		
		edges = node.getChild('extensionsNode').getObject('edges').edges
		self.ptoe = [[] for i in xrange(nbp) ]
		for i,e in enumerate(edges):
			self.ptoe[e[0]].append(i)
			self.ptoe[e[1]].append(i)
		return 0

	def onEndAnimationStep(self,dt):
		lengths = self.dist.position
		restLengths = self.mapping.restLengths
		pext = [0 for i in xrange(len(self.ptoe)) ]
		for i,el in enumerate(self.ptoe):
			for e in el:
				ext = float(lengths[e][0])/float(restLengths[e][0])+1   # d/d0
				pext[i]+= ext
			if len(el)!=0:
				pext[i]/=len(el)
			else :
				pext[i]=1.0
			if pext[i]>self.max :
				pext[i] = self.max  # clamp
		self.disp.pointData= tostr(pext)
		return 0


class exportGP(Sofa.PythonScriptController):
	def bwdInitGraph(self,node):
		filename = str(self.variables[0][0])+'.py'
		Flexible.IO.export_GaussPoints(node.getObject('sampler'), filename)
		print 'Exported gauss points in '+filename;
		return 0

# TODO: update this..

#class Scene(AbstractScene):
#    """ Fill a scene from files
#    """

#    def __init__(self):
#        AbstractScene.__init__(self)
#        self.modelPath = None

#    def setModelPath(self, path):
#        self.modelPath = path

#    def setSkin(self, skin, texture=None):
#        print "Add skin: ", skin
#        self.skin={}
#        self.skin["mesh"]=os.path.join(self.modelPath, skin)
#        if texture is not None:
#            self.skin["texture"]=os.path.join(self.modelPath, texture)
#        else:
#            self.skin["texture"]=None
#        self.fillLabels(self.skin, hasAttachedLabel=False)

#    def addBone(self, bone, texture=None, isFixed=False):
#        boneId = os.path.splitext(os.path.basename(bone))[0]
#        print "Add bone: ", boneId
#        self.bones[boneId]={}
#        self.bones[boneId]["mesh"]=os.path.join(self.modelPath, bone)
#        if texture is not None:
#            self.bones[boneId]["texture"]=os.path.join(self.modelPath, texture)
#        else:
#            self.bones[boneId]["texture"]=None
#        self.fillLabels(self.bones[boneId], hasAttachedLabel=False)
#        self.bones[boneId]["isFixed"]=isFixed
#        # TODO improve this to be the center of mass of the mesh
#        # have a look at generateRigid
#        self.bones[boneId]["fixedPosition"]=Anatomy.Tools.getObjFirstVertex(self.bones[boneId]["mesh"])

#    def addRightHipJoint(self, pelvisBone, Right_femur, Right_ASIS, Left_ASIS, Right_PSIS, Left_PSIS, HJC, FE_L, FE_M):
#        self.joints["Right_hip"]={}
#        rhj=self.joints["Right_hip"] # alias for Right Hip Joint
#        rhj["body1"]=pelvisBone
#        rhj["body2"]=Right_femur
#        rhj["type"]=Compliant.Rigid.SphericalJoint()
##        rhj["type"]=Compliant.Rigid.RevoluteJoint(2)
#        rhj["offset1"]=Anatomy.Joints.CS_Pelvis_Hip(HJC,Right_ASIS,Left_ASIS,Right_PSIS,Left_PSIS)
#        rhj["offset2"]=Anatomy.Joints.CS_Femur_Hip(HJC, FE_L, FE_M,"right")

#    def setRightHipJointTargetPose(self, flexion, adduction, internalRot):
#        axisAngle = Quaternion.quatToAxis(Anatomy.Joints.eulerZXYToQuat(flexion, adduction, internalRot))
#        self.joints["Right_hip"]["targetPose"] = [0, 0, 0] + Compliant.Vec.scal(axisAngle[1],axisAngle[0])

#    def addMappedEntity(self, mesh, texture=None):
#        objId = os.path.splitext(os.path.basename(mesh))[0]
#        self.mappedEntity[objId]={}
#        self.mappedEntity[objId]["mesh"]=os.path.join(self.modelPath, mesh)
#        if texture is not None:
#            self.mappedEntity[objId]["texture"]=os.path.join(self.modelPath, texture)
#        else:
#            self.mappedEntity[objId]["texture"]=None

#class SceneFMA(AbstractScene):
#    """ Fill a scene from elements stored in an anatomyModel xml file using Foundation Model of Anatomy naming
#    """

#    def __init__(self):
#        AbstractScene.__init__(self)
#        self.amr = None

#    def setAnatomyModel(self,anatomyModelFile, anatomyModelXsd):
#        self.amr = Anatomy.AnatomyModelReader.AnatomyModelReader()
#        self.amr.setAnatomyModel(anatomyModelFile, anatomyModelXsd)

#    def addFMABones(self, bones, isFixed=False):
#        for b in bones:
#            self.addFMABone(b, isFixed)

#    def addFMABone(self, bone, isFixed=False):
#        assert self.amr is not None, "setAnatomyModel first"
#        assert self.amr.hasEntity(bone), "invalid entity " + bone
#        self.bones[bone]={}
#        self.bones[bone]["mesh"]=self.amr.getMesh(bone)
#        self.bones[bone]["texture"]=self.amr.getTexture(bone)
#        self.fillLabels(self.bones[bone], hasAttachedLabel=False)
#        self.bones[bone]["isFixed"]=isFixed
#        # TODO improve this to be the center of mass of the mesh
#        # have a look at generateRigid
#        self.bones[bone]["fixedPosition"]=Anatomy.Tools.getObjFirstVertex(self.bones[bone]["mesh"])

#    def addFMAConnective(self, connective, connectedTo=None):
#        assert self.amr is not None, "setAnatomyModel first"
#        assert self.amr.hasEntity(connective), "invalid entity " + connective
#        self.connectives[connective]={}
#        self.connectives[connective]["mesh"]=self.amr.getMesh(connective)
#        self.connectives[connective]["texture"]=self.amr.getTexture(connective)
#        self.fillLabels(self.connectives[connective], hasAttachedLabel=True)
#        self.connectives[connective]["connectedTo"]=connectedTo
#        self.connectives[connective]["attachRoi"]=self.amr.getRoi(connective,"attach")

##    def addFMAMuscle(self, connective, connectedTo=None):
##        assert self.amr is not None, "setAnatomyModel first"
##        assert self.amr.hasEntity(connective), "invalid entity " + connective

#    def setFMASkin(self, skin):
#        print "Add skin: ", skin
#        self.skin={}
#        self.skin["mesh"]=self.amr.getMesh(skin)
#        self.skin["texture"]=self.amr.getTexture(connective)
#        self.fillLabels(self.skin, hasAttachedLabel=False)



