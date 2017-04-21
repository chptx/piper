Change Log     {#pageChangelog}
==========



v0.99.0 - 04/2017
----------------

- [phys-shape] new module to shape HBM skin (beta quality)
- [phys-posi-inter] spine predictor have two lateral flexion angles
- [phys-posi] voxel size can be scaled with HBM height
- [phys-posi] custom affine frames can be defined in the metadata
- [phys-posi] add simulation of articular capsules, ligaments, cartilage, when appropriate entities are defined
- [phys-posi] add a distance constraint between tibia and patella
- [phys-posi] add relative motion in the frame controller
- [phys-posi] bone and capsule collisions can be enabled/disabled directly in the module, disabling it speeds up the simulation
- [application] ability to interrupt lengthy process (like Position modules loading)
- [anatomyDB] add some articular capsules, ligaments and meniscus
- [phys-posi] FIX wrong bone collision in rare cases
- [phys-posi] FIX update of some nodes in bone entities
- [application] Environment can now be visualized and transformed (scale, translation and rotation)
- [framework] metadata can be exported and imported.
- [framework] only pmr file is now required to imported HBM from FE file or graphic mesh format (obj).
- [bodysection] refactoring module: anthropometric model can be edited. Handlaes of type of dimension with relative or absolute taget value
- [kriging] skin transformation now possible using surface distance instead of euclidean
- [kriging] kriging with intermediate bone and skin target

v0.8.0 - 01/2017
----------------
- [phys-posi] improve stability of the spine controller and the spine predictor
- [phys-posi] add control on the user target stiffness
- [phys-posi] add a clipping plane to inspect the 3D model
- [phys-posi] fix flesh attachment bug
- [framework] add generic tooltip
- [framework] the application remembers your last used folders
- [framework] python scripts can be run at any time in the workflow

v0.7.0 - 11/2016
----------------
- [application] add landmarks and nodes exporter to simple ascii files
- [phys-posi-inter] lazy simulation loading, do not reload simulation if it is already ready
- [phys-posi-inter] updated spine predictor, with or without pelvis orientation
- [phys-posi-inter] spine target is reached progressively to improve simulation stability
- [phys-posi-inter] let the user control more simulation parameters (timestep, number of vertices for bone collision)
- [smoothing] allowed selecting multiple entities as targets for optimization by all smoothing techniques
- [3D viewer] Element blanking to allow exploration of inside of the model
- [3D viewer] Display settings: setting camera focal point, resetting camera, switching projection type
- [3D viewer] Highlighting element edges and normals
- [3D viewer] Camera and display settings are now persistent across all modules
- [3D viewer] Improved stability (due to safer handling of interaction between "computational" and rendering threads)

v0.6 - 10/2016 - alpha version
------------------------------
- [phys-posi-inter] new limited mouse interaction with the model
- [phys-posi-inter] new spine predictor
- [phys-posi-inter] new spine controller
- [phys-posi-inter] new anatomical landmark controllers
- [phys-posi-deform] slightly better affine frame spreading in the model
- [phys-posi] soft and hard joint simulation
- [phys-posi-inter] loading of targets
- [phys-posi] bone collision
- [phys-posi] automatic stop of the positioning process
- [app] model-modifying actions now create a history of node coordinates to which the user can roll-back
- [bodysection] new module for scaling the model based on body section dimension targets
- [anthropo-perso] new module for generating anthropometric measurement targets based on statistical regression analysis of a specified database
- [smoothing] crease detection on surfaces
- [smoothing] transformation smoothing using kriging in a box
- [smoothing] surface smoothing using windowed sinc FIR filter
- [smoothing] mechanism for loading baseline models either from file or from history
- [3D viewer] VTK-based 3D viewer - model exploration, visualization of metadata
- [3D viewer] Picking tools: rubber band, box and single-object picking
- [3D viewer] Coloring elements based on quality
- [app] uniform module layout, use of tool windows to gather specific parts of the GUI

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
