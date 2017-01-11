readme

Tools for creating xml files:
- body strudcture (piper_BodyStructure.xml)
- piper kinematic model (piper_model.xml)
- IK commande table
- targets for IK
- list of IK reconstructions 


Three main WP2 positionning tools

1) CreatePiperModelFromScanData.m: Create an articulated multi-segment kinematic model from 3D full body scan data
Inputs: 3D scan data (+ body stucture, kinematic model)
Outputs: 
- dimensions of the personalized articulated model (dim) including the bone surface meshes in their respective segment LCS
- angles of the scan posture (*.rmr)

2) RepositionSkeletonByDK: reposition the skeleton by Direct Kinematics (DK)
Inputs: 
- dimensions of the personalized articulated model (dim) (+ body stucture, kinematic model)
- angles corresponding to the desired posture (*.rmr)
Outputs:
- no output but just the visualization of the new posture compared with the scan posture

3) RepositionSkeletonByIK: reposition the skeleton by Inverse Kinematics (IK)
Inputs: 
- dimensions of the personalized articulated model (dim) (+ body stucture, kinematic model)
- target positions of a set of ALs corresponding to the desired posture (*.rmr)
Outputs:
- angles of the desired posture
- visualization of the new posture compared with the scan posture
