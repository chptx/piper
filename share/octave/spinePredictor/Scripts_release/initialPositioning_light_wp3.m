function [systemTarget,splineRef1, splineParameters, systemTSacr, systemTC0]=initialPositioning_light_wp3(systemPath)


%% Path to the main files
currentdir = pwd;
if ~exist('systemPath','var')
    systemPath = [currentdir '\..\Datas\CS.dat']; % Default spine coordinate system path.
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
[systemVert, systemVSacr, systemVC0] = csfile2system(systemPath);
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
splineRef1 = translation((R*splineRef')',systemVert{1}(1,:));
splineParameters = {sL5, tL5, sC7, tC7, sC1, tC1, htl, hc, thetac, R};

%% Specific case of C0 and Sacrum/Hip bones
if  isempty(systemVC0{1}) == false
    RC1_ini2trgt = rotMatrix(systemVert{end},systemTarget{end});
    vectC12C0_ini = systemVC0{1}(1,:) - systemVert{end}(1,:);
    systemTC0 = rotSystem(systemVC0,RC1_ini2trgt);
    systemTC0{1}(1,:) = systemTarget{end}(1,:) + (RC1_ini2trgt*vectC12C0_ini')' ;
else systemTC0 = systemVC0;
end

systemTSacr = systemVSacr;

end