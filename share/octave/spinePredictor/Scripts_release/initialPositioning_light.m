function []=initialPositioning_light(systemPath, outdirusr)
%%
% Transforms a spine from a random postion in a positioned spine based on a
% spline. The reference spline's default parameters are the ones that makes
% a standing erect posture (reference posture used by the
% TransformationParameters.m and spineTransformationcs.m script).
% It works with only the local coordinate systems file of the spine and 
% creates only a coordinate systems file of the reference spine to be used 
% with spineTransformationcs.m.
%
% systemPath = Path to the initial spine's Coordinate System file.
% outdirusr = Path to the output directory.


%% Path to the main files
currentdir = pwd;
outdir = [currentdir '\..\ReferenceSpine\']; % Default output directory path.
if ~exist('systemPath','var')
    systemPath = [currentdir '\..\Datas\CS.dat']; % Default spine coordinate system path.
end
if ~exist('outdirusr','var')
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
systemVert = csfile2system(systemPath);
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


%% Creation of the transformed spine's CS
[systemTarget,] = spline2vert(systemOrig(systemVert),splineRef,0,0);
R = rotMatrix(systemTarget{1},systemVert{1});
systemTarget = rotSystem(systemTarget,R);
systemTarget = transSystem(systemTarget,systemVert{1}(1,:));


%% Writing the CS and spline's points files
systemwrite([outdir 'CS.dat'], systemTarget); % Writing the local CS file.

splineRef1 = translation((R*splineRef')',systemVert{1}(1,:));
dlmwrite([outdir 'splinePoints.dat'], sampleDist(splineRef1,lengthcurve(splineRef1)/100)); % Writing of the spline's points to a file.

%% Writing the xml CS file (for WP3), based on the python script txtToPtt.py
system(['python txtToPtt.py ' outdir 'CS.dat']);

end