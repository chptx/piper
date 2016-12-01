function []=InitialPositioning(initialfilepathusr,outdirusr)
% Transforms a spine from a random postion in a positioned spine based on a
% spline. The reference spline's default parameters are the ones that makes
% a standing erect posture (reference posture used by the
% TransformationParameters.m and spineTransformationcs.m script).
% A 'bodyspine' structure object (based on a 'body' structure object) 
% is created in wich you can find all the informations needed for the spine
% (vertebrae, pelvis and skull). More information on what a body structure
% is can be found in the readme file at the root of the software directory.
%
% initialfilepathusr = Path to the initial spine's master file.
% outdirusr = Path to the output directory.


%% Parameters for spine systems based on the spline
MODE = 0; % For spline2vert function in positioningTest_v3_spineOnly. 
          % Useless to modify for sagittal transformation.
          % 0 to forbid axial rotation of the vertebrae along the
          % transformation of the spline due to Frenet's coordinate system.
          % 1 to allow them.
          
SMOOTH = 0; % Define the number of smoothing loops. Try values between 1 
            % and 5 (more will deform the shape significantly).
            % Useless if MODE = 0.


%% Path to the main files
currentdir = pwd;
if ~exist('initialfilepathusr','var')
    initialfilepath = [currentdir '\..\Datas\InitialSpine.xlsx']; % Default spine master file path.
else
    initialfilepath = initialfilepathusr;
end
if ~exist('outdir','var')
    outdir = [currentdir '\..\ReferenceSpine\']; % Default output directory path.
else
    outdir = outdirusr;
end


%% Reference spline parameters
N = 1000; % Number of points in each spline (thoraco-lumbar and cervical).
sL5 = 15;
tL5 = 1;
sC7 = 29;
tC7 = 0.75;
sC1 = 0;
tC1 = 1;
htl = 4.46E+02;
hc = 97.59;
thetac = 15;


%% Creation of the bodyspine and the coordinate system associated
bodyspine = file2bodyspine(initialfilepath);
systemVert = body2system(bodyspine);
l = lengthcurve(systemOrig(systemVert)); % Length of the spine.


%% Reference spline creation
fprintf('Creating the reference spline...\n');
dh = 1; % Correction for the new spline to be the same length as the original spine.
ltarget = 0;
n = 0; % Number of loop.
delta = 0.5;
cond1 = 0;
cond2 = 0;
while abs(ltarget-l)/l > 0.0001 % 0.01% error tolerated on the spline's length.
    n = n+1;
    Xtl = {{[0,0] sL5 tL5},{[htl*dh 0] sC7 tC7}}; % Spline parameters for the thoraco-lumbar part.
    Xc = {{[htl*dh 0] sC7 tC7},{[(htl+hc*cos(thetac*pi/180))*dh (hc*sin(thetac*pi/180))*dh] sC1 tC1}}; % Spline parameters for the cervical part.
    Qtl = hobbysplines(Xtl,N,'cycle',false); % Thoraco-lumbar spline.
    Qc = hobbysplines(Xc,N,'cycle',false); % Cervical spline.
    ltarget = lengthcurve([Qtl;Qc(2:end,:)]);
    if ltarget > l
        cond1 = 1;
        if cond2 == 1
            delta = delta/2;
            cond2 = 0;
        end
        dh = dh-delta;
    else
        cond2 = 1;
        if cond1 == 1
            delta = delta/2;
            cond1 = 0;
        end
        dh = dh+delta;
    end
end
splineRef = [Qtl;Qc(2:end,:)];
fprintf('Done.\n');


%% Transformation of the bodyspine
[bodyspine, systemTarget] = positioning_spineOnly(bodyspine, systemVert, splineRef, 0, MODE, SMOOTH);


%% Writing the positioned spine
bodyspine = bodyspinewrite(outdir,bodyspine);
systemwrite([outdir 'CS.dat'], systemTarget); % Writing the local CS.

R = rotMatrix(systemTarget{1},systemVert{1});
splineRef1 = translation((R*splineRef')',systemVert{1}(1,:));
dlmwrite([outdir 'splinePoints.dat'], sampleDist(splineRef1,lengthcurve(splineRef1)/100)); % Writing of the spline's points to a file.


%% Writing the master xls file 
bodyspine2xls(bodyspine, outdir, 'masterReferenceSpine.xlsx');

%% Writing the csv file of spine's landmarks needed for WP2
positioningLandmarks([outdir 'positioningLandmarks.csv'], bodyspine);

%% Writing the xml CS file (for WP3), based on the python script txtToPtt.py
system(['python txtToPtt.py ' outdir 'CS.dat']);

end