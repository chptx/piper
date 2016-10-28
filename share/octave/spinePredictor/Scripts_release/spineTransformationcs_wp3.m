function []=spineTransformationcs_wp3(sourcePosture, targetPosture, alpha, systemRef, systemRefSacr, systemRefC0, splineRef, splineParameters, outdirusr, gravVectorPath, alignChoice, latFlexTL, latFlexC)


%% Constants
% For the spline fitting
N = 1000; % Number of points composing the splines (the higher the better).
err = 1/100; % Relative max error wanted (the lower the better). Not always respected if it cannot be achieved.

%% Path to the main files
currentdir = pwd;
if ~exist('gravVectorPath','var')
    gravVectorPath = [currentdir '\..\tmp\gravity.dat']; % Default spine coordinate system path.
end
% gravVector = load(gravVectorPath,'ascii');
A = openfile(gravVectorPath,' ');
gravVector = [str2double(A{2}{1}),str2double(A{2}{2}),str2double(A{2}{3})];

% For the output directory
currentdir = pwd;
if ~exist('outdirusr','var')
    currentdir = pwd;
    outdir = [currentdir '\..\TransformedSpine\']; % Default output directory.
else
    outdir = outdirusr;
end

% For the transformation parameters
TransformationParamPath = [currentdir '\..\Datas\TransformationParameters.xlsx']; % Path to the transformation parameters xls file.


%% Reference, initial (WIP) and final posture for regression
% Parameters used to define the final posture.
STANDING_ERECT = 1;         % Numbers must be the same as in the transformation parameters file.
STANDING_SLOUCH = 2;        % Since the released version 1.5, six postures are available. The user can
SEATED_ERECT = 3;           % modify/create new postures by modifying the transformation parameters file.
SUPINE = 4;                 % Be careful that posture's number must be the same in the file and in this script.
FWDFLEX = 5;
SEATED_DRIVING = 6;

posture_ref = STANDING_ERECT; % Choose the reference posture (the original
% spine's posture, you can obtain one by using positioning_spineOnly.m script).
% STANDING_ERECT is the default reference posture obtained.

posture_ini = sourcePosture;  % Choose the initial target posture here.

posture_target = targetPosture;  % Choose the final target posture here.

weight = alpha;     % Define the weight (in %) of the output posture compared to the reference (standing) and chosen one
% (for example : if posture = SEATED and weight = 20/100, the final spine will be at 20%
% between the STANDING (reference) and SEATED posture).
% If lower than 0 or higher than 100 --> extrapolation
% is possible


%% Choose the mode and smoothing for the spline's coordinate system
MODE = 0; % For spline2vert function in positioningTest_v3_spineOnly.
% Useless to modify for sagittal transformation.
% 0 to forbid axial rotation of the vertebrae along the
% transformation of the spline due to Frenet's coordinate system.
% 1 to allow them.

SMOOTH = 0; % For spline2vert function in positioningTest_v3_spineOnly.
% Useless to modify for sagittal transformation.
% Number of smothing loops (useful if MODE = 1).


%% Choose the sight vector (direction of the head) (NOT USED ANYMORE)
if exist('sightVectorusr','var')
    sightVector = sightVectorusr;
end
if ~exist('IKMODE','var')
    IKMODE = 2; % Mode of the inverse kinematics tool (1 : quick search/cervicals only (not precise), 2 : quick search/thoraco-lumbar and cervicals, 3 : precise (long calculations))
end


%% Reading the reference spine's CS file
system0 = systemRef;


%% Creation of the spline for the original posture
Q = splineRef;
sL5 = splineParameters{1};
tL5 = splineParameters{2};
sC7 = splineParameters{3};
tC7 = splineParameters{4};
sC1 = splineParameters{5};
tC1 = splineParameters{6};
htl = splineParameters{7};
hc = splineParameters{8};
thetac = splineParameters{9};
orig = system0{1}(1,:); % Location of L5.
l = lengthcurve(Q); % Total length of the spline.

%% Account for user-chosen default alignment
switch alignChoice
    case 0
        R = splineParameters{10};
    case 1
        R0 = [0 0 -1; 0 1 0; 1 0 0]; % back to default sagittal plane
        systemGlob{1} = systemRef{1};
        systemGlob{1}(2,:) = [1 0 0]; systemGlob{1}(3,:) = [0 1 0]; systemGlob{1}(4,:) = [0 0 1];
        systemGrav{1} = systemRef{1};
        systemGrav{1}(4,:) = - gravVector/norm(gravVector); % global Z is aligned to - gravity vector
        if dot(systemGlob{1}(4,:),systemGrav{1}(4,:)) == 0
            systemGrav{1}(4,:) = systemGrav{1}(4,:) + [0 -0.001 0.001]; % if issue with 90° rotation
        end
        systemGrav{1}(2,:) = cross([0 1 0],systemGrav{1}(4,:)); % global X
        if dot(systemGrav{1}(2,:),systemGlob{1}(2,:))<0 % if issue with neg. X cross-product result
            systemGrav{1}(2,:)=-systemGrav{1}(2,:);
        end
        systemGrav{1}(2,:) = systemGrav{1}(2,:)/norm(systemGrav{1}(2,:));        
        systemGrav{1}(3,:) = cross(systemGrav{1}(4,:),systemGrav{1}(2,:)); % local Y
        systemGrav{1}(3,:) = systemGrav{1}(3,:)/norm(systemGrav{1}(3,:));
        R = rotMatrix(systemGlob{1},systemGrav{1})*R0;
    otherwise
        R = splineParameters{10};
end

%% Transformation of the original spine and rotation/translation of the created spline (or else,
% the first and last point of the spline are aligned with x axis)
% The spline is created so that L5 and C7 are on the x-axis. Then it is
% rotated in function of the original spine and finally it is translated so
% that the transformed spline's origin is the same as the original spline's.
TransformationParam = readTransfoParamxls(TransformationParamPath); % All the parameters needed for the spline transformation from one posture to another.

Qt1 = splineTransfo(sL5,sC7,sC1,tL5,tC7,tC1,htl,hc,l,thetac,weight,posture_ref,posture_ini,posture_target,TransformationParam);
if exist('latFlexTL','var') || exist('latFlexC','var')
    Qt = splineLatFlex(Qt1,latFlexTL,latFlexC);
else
    Qt = Qt1;
end

Qtransf = translation((R*Qt')',orig); 

%% Creation of the vertebrae location on the spline
% The vertebrae location are created in function of the original distance
% between each vertebrae. This distance is conserved by the transformation.
% The local systems are bound to the spline (these are not the local system
% of the vertebrae), to ensure continuity of the spine.
[systemS,] = spline2vert(systemOrig(system0),Q);
if exist('latFlexTL','var') || exist('latFlexC','var')
    [~,inflexpoint] = spline2vert(systemOrig(system0),Qt1); % Detection of inflexion points in the lateral flexion free spline.
    [systemStransf,] = spline2vert(systemOrig(system0),Qtransf,0,0,inflexpoint);
else
    [systemStransf,] = spline2vert(systemOrig(system0),Qtransf,0,0);
end

%% Creation of the transformed vertebrae local systems.
% Based on the spline's local systems. The rotation between the spline's
% and the vertebrae's local systems are the same as the reference posture's
% ones.
Rstand = cell(size(systemS));
for i=1:size(systemS,1)
    Rstand{i} = rotMatrix(systemS{i},system0{i});    % Rotation matrix between the standing spline's local systems
    % and the standing vertebrae local systems.
end

systemOrig1 = system0; % Backup of the original system.
system0 = vert2system (system0,systemS,Rstand);
systemTransf = vert2system(system0,systemStransf,Rstand);

%% Y axis rotation correction (For a sagittal plane rotation only) (NOT USED ANYMORE)
% If this is not done, there will probably be some unrealistic rotation
% applied to the vertebrae if the original spine is not aligned perfectly
% in a plane.
system1 = system0;
systemTransf1 = systemTransf;
% for i=1:size(system0,1)
%     system1{i}(4,:) = system{1}(4,:);
%     system1{i}(2,:) = cross(system1{i}(3,:),system1{i}(4,:))/norm(cross(system1{i}(3,:),system1{i}(4,:)));
%     system1{i}(3,:) = cross(system1{i}(4,:),system1{i}(2,:))/norm(cross(system1{i}(4,:),system1{i}(2,:)));
%     systemTransf1{i}(4,:) = system{1}(4,:);
%     systemTransf1{i}(2,:) = cross(systemTransf1{i}(3,:),systemTransf1{i}(4,:))/norm(cross(systemTransf1{i}(3,:),systemTransf1{i}(4,:)));
%     systemTransf1{i}(3,:) = cross(systemTransf1{i}(4,:),systemTransf1{i}(2,:))/norm(cross(systemTransf1{i}(4,:),systemTransf1{i}(2,:)));
% end


%% Axial rotation and lateral flexion with Inverse Kinematics (NOT USED ANYMORE)
if exist('sightVectorusr','var')
    systemTransf1 = pelvisHeadIK(systemTransf1,sightVector,IKMODE);
end

%% Case of Sacrum and Skull(C0)
if  isempty(systemRefSacr{1}) == false
    RL5_ini2trgt = rotMatrix(systemRef{1},systemTransf1{1});
    vectL52Sacr_ini = systemRefSacr{1}(1,:) - systemRef{1}(1,:);
    systemSacr = rotSystem(systemRefSacr,RL5_ini2trgt);
    systemSacr{1}(1,:) = systemTransf1{1}(1,:) + (RL5_ini2trgt*vectL52Sacr_ini')';
else systemSacr = systemRefSacr;
end

if  isempty(systemRefC0{1}) == false
    RC1_ini2trgt = rotMatrix(systemRef{end},systemTransf1{end});
    vectC12C0_ini = systemRefC0{1}(1,:) - systemRef{end}(1,:);
    systemC0 = rotSystem(systemRefC0,RC1_ini2trgt);
    systemC0{1}(1,:) = systemTransf1{end}(1,:) + (RC1_ini2trgt*vectC12C0_ini')' ;
else systemC0 = systemRefC0;
end

%% Vertebrae, landmarks, etc. writing
systemwrite([outdir 'CS.dat'], systemTransf1, systemSacr, systemC0); % Writing the local CS.

dlmwrite([outdir 'splinePoints.dat'], sampleDist(Qtransf,lengthcurve(Qtransf)/1000)); % Writing of the spline's points to a file.

end


