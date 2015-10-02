import os
import shutil
import csv
import myCF
        
shutil.rmtree("data", ignore_errors=True)
os.mkdir("data")

print "Query..."
boneList=myCF.listBone()
setOfBoneList=myCF.listSetOfBone()

## FIX ##
boneList+=["Skeleton_of_left_hand", "Skeleton_of_right_hand", "Skeleton_of_left_forearm", "Skeleton_of_right_forearm", "Skeleton_of_rib_cage"]

## write entity.csv
print "entity.csv..."
with open('data/entity.csv', 'wb') as csvfile:
    csvWriter = csv.writer(csvfile, delimiter=',', quotechar='"', quoting=csv.QUOTE_ALL)
    csvWriter.writerow(["name", "description"])
    for e in boneList:
        csvWriter.writerow([e,""])
    for e in setOfBoneList:
        csvWriter.writerow([e,""])

        
## write subClassOf.csv
print "subClassOf.csv..."
with open('data/subClassOf.csv', 'wb') as csvfile:
    csvWriter = csv.writer(csvfile, delimiter=',', quotechar='"', quoting=csv.QUOTE_ALL)
    csvWriter.writerow(["entity", "subClassOf"])
    for e in boneList:
        csvWriter.writerow([e, "Bone"])
    for e in setOfBoneList:
        csvWriter.writerow([e, "Bone"])

## write partOf
print "partOf.csv..."
with open('data/partOf.csv', 'wb') as csvfile:
    csvWriter = csv.writer(csvfile, delimiter=',', quotechar='"', quoting=csv.QUOTE_ALL)
    csvWriter.writerow(["entity", "partOf"])
    for setOfBone in setOfBoneList:
        for bone in myCF.listBonePartOf(setOfBone):
            csvWriter.writerow([bone, setOfBone])
## FIX ##
    for vertebra in myCF.listSubClassOf("Vertebra"):
        csvWriter.writerow([vertebra, "Vertebral_column"])
    for rib in myCF.listSubClassOf("Rib"):
        csvWriter.writerow([rib, "Skeleton_of_rib_cage"])
    csvWriter.writerow(["Sternum", "Skeleton_of_rib_cage"])
    csvWriter.writerow(["Left_ulna", "Skeleton_of_left_forearm"])
    csvWriter.writerow(["Left_radius", "Skeleton_of_left_forearm"])
    csvWriter.writerow(["Right_ulna", "Skeleton_of_right_forearm"])
    csvWriter.writerow(["Right_radius", "Skeleton_of_right_forearm"])
    csvWriter.writerow(["Left_hip_bone", "Pelvic_skeleton"])
    csvWriter.writerow(["Right_hip_bone", "Pelvic_skeleton"])
    
    
        
        
        
        