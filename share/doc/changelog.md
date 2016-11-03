Change Log     {#pageChangelog}
==========

v0.7.0 - 11/2016
----------------
- [phys-posi-inter] updated spine predictor, with pelvis orientation
- [phys-posi-inter] spine target is reached progressively to improve simulation stability
- [phys-posi-inter] let the user access more parameters (timestep)

v0.6 - 10/2016 - alpha version
------------------------------
- [phys-posi-inter] mouse interaction with the model
- [phys-posi-inter] new spine predictor
- [phys-posi-inter] new spine controller
- [phys-posi-inter] new anatomical landmark controllers
- [phys-posi-deform] slightly better affine frame spreading in the model
- [phys-posi] soft and hard joint simulation
- [phys-posi-inter] loading of targets
- [phys-posi] bone collision
- [phys-posi] automatic stop of the positioning process

v0.5 - 12/2015
--------------
- [smoothing] new smoothing module based on the Mesquite library
- [phys-posi-deform] new physics based module for positioned module deformation, it is based on the [phys-posi-inter]
- [phys-posi-inter] control over frame orientation, ability to remove controllers
- [phys-posi-inter] save some targets
- [laplacian-smoothing] this module is removed
- [app] modules can have parameters
- [framework] target data structure as an input/output for modules, can be saved/loaded to/from an xml file
- [framework] environment can be loaded from FE code files
- [framework] piper application save/load project files which contain the FEModel, targets and environment.
- [iitd] new module to define contours metadata and position hip and knee, personalize the hbm.
- [mesh-optim] new module to analyze mesh quality and improve mesh quality for 3D elements meshes.

v0.4 - 09/2015
--------------

- [phys-posi-inter] positioning of the frames, more display options
- [phys-posi-inter] support contact
- [libhbm] support contact
- [libhbm] split parser files in a format specific file and a model specific file

v0.3 - 07/2015
--------------

- same functionalities as 0.2 but using double precision for floating point numbers: it consumes more memory but sofa-positioning is more stable.

v0.2 - 07/2015
--------------

- package for both windows and linux
- new module physics-positioning

v0.1 - 05/2015
--------------

- initial version of the PIPER application for windows
- it includes the following modules: check, 3d-display, krigging, sofa-smoothing, scaling parameter
