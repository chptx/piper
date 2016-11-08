function node_out = ChildScaling_compute(nodes,Source_Age,AnthropometricLength, Age, TargetAnthropometricLength);


%========== Functions =====================================================
function [ABC,D,R,ptsP]=LeastSquaresPlane(pts)
% Least-squares Plane : Ax + By + Cz + D = 0

% least-squares plane passes through the centroid
ptsC=pts-ones(size(pts,1),1)*mean(pts,1);

[U,S,V]=svd(ptsC,0); %[V,S]=spec(ptsC'*ptsC);

[S,i]=min(diag(S));

% ABC coefficients = coordinates of the unit vector normal to the plane
ABC=V(:,i);
D=-mean(pts,1)*ABC;
R=norm(U(:,i)*S);
ptsP=pts-(pts*ABC+D)*ABC';
endfunction

function W=NaturalCubicSpline(n,V)
% natural cubic spline interpolation
% parametric functions : x=f(t), y=f(t), z=f(t)
% estimated t values (based on distances between successive points)
d=sqrt(sum((V(2:end,:)-V(1:end-1,:)).^2,2));
t=[0;cumsum(d)]/sum(d);
tt = reshape((d*ones(1,n+1)/(n+1))',numel(d*ones(1,n+1)/(n+1)),1);
tt=[0;cumsum(tt)]/sum(tt);

%tt=linspace(0,1,n)';

% derivative of the spline at each point
% ('natural' for derivative equal to zero at first and last points)
    for k=1:size(V,2)
        W(:,k)=interp1(t,V(:,k),tt,'spline');
    end
endfunction


%== GEBOD data ============================================================
Head_Length_Source = AnthropometricLength.('HEAD_LENGTH');
Head_Breadth_Source = AnthropometricLength.('HEAD_BREADTH');
Seated_Height_Source = AnthropometricLength.('SEATED_HEIGHT');
Head_to_Chin_Height_Source = AnthropometricLength.('HEAD_TO_CHIN_HEIGHT');
Buttock_Depth_Source = AnthropometricLength.('BUTTOCK_DEPTH')
Hipp_Breadth_Source = AnthropometricLength.('HIP_BREADTH_STANDING');
Waist_Depth_Source = AnthropometricLength.('WAIST_DEPTH');
Waist_Breadth_Source = AnthropometricLength.('WAIST_BREADTH');
Chest_Depth_Source = AnthropometricLength.('CHEST_DEPTH');
Chest_Breadth_Source = AnthropometricLength.('CHEST_BREADTH');
Shoulder_Breadth_Source = AnthropometricLength.('SHOULDER_BREADTH');
Shoulder_To_Elbow_Length_Source = AnthropometricLength.('SHOULDER_TO_ELBOW_LENGTH');
Forearm_Hand_Length_Source = AnthropometricLength.('FOREARM-HAND_LENGTH');
Elbow_Circumference_Source = AnthropometricLength.('ELBOW_CIRCUMFERENCE');
Biceps_Circumference_Source = AnthropometricLength.('BICEPS_CIRCUMFERENCE');
Forearm_Circumference_Source = AnthropometricLength.('FOREARM_CIRCUMFERENCE');
Wrist_Circumference_Source = AnthropometricLength.('WRIST_CIRCUMFERENCE');
Knee_Heigth_Source = AnthropometricLength.('KNEE_HEIGHT_SEATED');
Knee_Circumference_Source = AnthropometricLength.('KNEE_CIRCUMFERENCE');
Thigh_Circumference_Source = AnthropometricLength.('THIGH_CIRCUMFERENCE');
Upper_Leg_Circumference_Source = AnthropometricLength.('UPPER_LEG_CIRCUMFERENCE');
Calf_Circumference_Source = AnthropometricLength.('CALF_CIRCUMFERENCE');
Ankle_Circumference_Source = AnthropometricLength.('ANKLE_CIRCUMFERENCE');
Foot_Breadth_Source = AnthropometricLength.('FOOT_BREADTH');
Foot_Length_Source = AnthropometricLength.('FOOT_LENGTH');
Neck_Circumference_Source = AnthropometricLength.('NECK_CIRCUMFERENCE');

%------------------------------
Head_Length = TargetAnthropometricLength.('HEAD_LENGTH');
Head_Breadth = TargetAnthropometricLength.('HEAD_BREADTH');
Seated_Height = TargetAnthropometricLength.('SEATED_HEIGHT');
Head_to_Chin_Height = TargetAnthropometricLength.('HEAD_TO_CHIN_HEIGHT');
Buttock_Depth = TargetAnthropometricLength.('BUTTOCK_DEPTH');
Hipp_Breadth = TargetAnthropometricLength.('HIP_BREADTH_STANDING');
Waist_Depth = TargetAnthropometricLength.('WAIST_DEPTH');
Waist_Breadth = TargetAnthropometricLength.('WAIST_BREADTH');
Chest_Depth = TargetAnthropometricLength.('CHEST_DEPTH');
Chest_Breadth = TargetAnthropometricLength.('CHEST_BREADTH');
Shoulder_Breadth = TargetAnthropometricLength.('SHOULDER_BREADTH');
Shoulder_To_Elbow_Length = TargetAnthropometricLength.('SHOULDER_TO_ELBOW_LENGTH');
Forearm_Hand_Length = TargetAnthropometricLength.('FOREARM-HAND_LENGTH');
Elbow_Circumference = TargetAnthropometricLength.('ELBOW_CIRCUMFERENCE');
Biceps_Circumference = TargetAnthropometricLength.('BICEPS_CIRCUMFERENCE');
Forearm_Circumference = TargetAnthropometricLength.('FOREARM_CIRCUMFERENCE');
Wrist_Circumference = TargetAnthropometricLength.('WRIST_CIRCUMFERENCE');
Knee_Heigth = TargetAnthropometricLength.('KNEE_HEIGHT_SEATED');
Knee_Circumference = TargetAnthropometricLength.('KNEE_CIRCUMFERENCE');
Thigh_Circumference = TargetAnthropometricLength.('THIGH_CIRCUMFERENCE');
Upper_Leg_Circumference = TargetAnthropometricLength.('UPPER_LEG_CIRCUMFERENCE');
Calf_Circumference = TargetAnthropometricLength.('CALF_CIRCUMFERENCE');
Ankle_Circumference = TargetAnthropometricLength.('ANKLE_CIRCUMFERENCE');
Foot_Breadth = TargetAnthropometricLength.('FOOT_BREADTH');
Foot_Length = TargetAnthropometricLength.('FOOT_LENGTH');
Neck_Circumference = TargetAnthropometricLength.('NECK_CIRCUMFERENCE');

%%== GEBOD data ============================================================
%Head_Length_Source = interp1([1.5 3 6],[169.5 178 182],Source_Age);
%Head_Breadth_Source = interp1([1.5 3 6],[129 136 139.5],Source_Age);
%Seated_Height_Source = interp1([1.5 3 6],[505 552 631],Source_Age);
%Head_to_Chin_Height_Source = interp1([1.5 3 6],[158.9 170.2 183.6],Source_Age);
%Buttock_Depth_Source = interp1([1.5 3 6],[127.5 143.6 171.6],Source_Age);
%Hipp_Breadth_Source = interp1([1.5 3 6],[169 191 216.5],Source_Age);
%Waist_Depth_Source = interp1([1.5 3 6],[138 146.5 150.7],Source_Age);
%Waist_Breadth_Source = interp1([1.5 3 6],[145 156.5 176.5],Source_Age);
%Chest_Depth_Source = interp1([1.5 3 6],[120.5 129 144],Source_Age);
%Chest_Breadth_Source = interp1([1.5 3 6],[154.5 167 186.5],Source_Age);
%Shoulder_Breadth_Source = interp1([1.5 3 6],[217 236.5 269.5],Source_Age);
%Shoulder_To_Elbow_Length_Source = interp1([1.5 3 6],[162.5 193 235],Source_Age);
%Forearm_Hand_Length_Source = interp1([1.5 3 6],[215.5 253 302.5],Source_Age);
%Elbow_Circumference_Source = interp1([1.5 3 6],[132.4 147.6 171.6],Source_Age);
%Biceps_Circumference_Source = interp1([1.5 3 6],[131.5 146.6 174.6],Source_Age);
%Forearm_Circumference_Source = interp1([1.5 3 6],[138.3 151.5 170.6],Source_Age);
%Wrist_Circumference_Source = interp1([1.5 3 6],[102 110.2 121.7],Source_Age);
%Knee_Heigth_Source = interp1([1.5 3 6],[230 281.5 349.5],Source_Age);
%Knee_Circumference_Source = interp1([1.5 3 6],[212.9 241 290.4],Source_Age);
%Thigh_Circumference_Source = interp1([1.5 3 6],[251.1 284.3 346.3],Source_Age);
%Upper_Leg_Circumference_Source = interp1([1.5 3 6],[226 258.2 307.4],Source_Age);
%Calf_Circumference_Source = interp1([1.5 3 6],[178.5 200.7 231.5],Source_Age);
%Ankle_Circumference_Source = interp1([1.5 3 6],[130.5 144.6 160.7],Source_Age);
%Foot_Breadth_Source = interp1([1.5 3 6],[53 62 72.8],Source_Age);
%Foot_Length_Source = interp1([1.5 3 6],[126.5 151.5 181.6],Source_Age);
%Neck_Circumference_Source = interp1([1.5 3 6],[219.5 238.5 260],Source_Age);
%
%%------------------------------
%Head_Length = interp1([1.5 3 6],[169.5 178 182],Age);
%Head_Breadth = interp1([1.5 3 6],[129 136 139.5],Age);
%Seated_Height = interp1([1.5 3 6],[505 552 631],Age);
%Head_to_Chin_Height = interp1([1.5 3 6],[158.9 170.2 183.6],Age);
%Buttock_Depth = interp1([1.5 3 6],[127.5 143.6 171.6],Age);
%Hipp_Breadth = interp1([1.5 3 6],[169 191 216.5],Age);
%Waist_Depth = interp1([1.5 3 6],[138 146.5 150.7],Age);
%Waist_Breadth = interp1([1.5 3 6],[145 156.5 176.5],Age);
%Chest_Depth = interp1([1.5 3 6],[120.5 129 144],Age);
%Chest_Breadth = interp1([1.5 3 6],[154.5 167 186.5],Age);
%Shoulder_Breadth = interp1([1.5 3 6],[217 236.5 269.5],Age);
%Shoulder_To_Elbow_Length = interp1([1.5 3 6],[162.5 193 235],Age);
%Forearm_Hand_Length = interp1([1.5 3 6],[215.5 253 302.5],Age);
%Elbow_Circumference = interp1([1.5 3 6],[132.4 147.6 171.6],Age);
%Biceps_Circumference = interp1([1.5 3 6],[131.5 146.6 174.6],Age);
%Forearm_Circumference = interp1([1.5 3 6],[138.3 151.5 170.6],Age);
%Wrist_Circumference = interp1([1.5 3 6],[102 110.2 121.7],Age);
%Knee_Heigth = interp1([1.5 3 6],[230 281.5 349.5],Age);
%Knee_Circumference = interp1([1.5 3 6],[212.9 241 290.4],Age);
%Thigh_Circumference = interp1([1.5 3 6],[251.1 284.3 346.3],Age);
%Upper_Leg_Circumference = interp1([1.5 3 6],[226 258.2 307.4],Age);
%Calf_Circumference = interp1([1.5 3 6],[178.5 200.7 231.5],Age);
%Ankle_Circumference = interp1([1.5 3 6],[130.5 144.6 160.7],Age);
%Foot_Breadth = interp1([1.5 3 6],[53 62 72.8],Age);
%Foot_Length = interp1([1.5 3 6],[126.5 151.5 181.6],Age);
%Neck_Circumference = interp1([1.5 3 6],[219.5 238.5 260],Age);

ID = nodes(:,1); %Node number ID
Lower_Body_ID = [find(ID==23):find(ID==58),find(ID==60):find(ID==67),...
    find(ID==71):find(ID==87),find(ID==92):find(ID==196),find(ID==198):find(ID==202)];
Lower_Body_ID = ID;
node =  nodes(Lower_Body_ID,:);
node_out = node; 
node_out(:,2:end) = 0;



%======== Scaling Upper body (not neck-head) ==============================
% Script translated from original LBMC SciLab script
% %----- HEAD -----------------------------------------------------
% %node_head = [1:6 59]; % For Original "LineModel_NODES.k"
% % node : 59 (origin) 2 3 4 5 (sym)  1 6
% %[vy,k,e,ptsP]=LeastSquaresPlane(nodes([find(ID==59),find(ID==2):find(ID==5)],2:4));
% %[vz,k,e,ptsP]=LeastSquaresPlane(nodes([find(ID==1),find(ID==4):find(ID==6)],2:4));
% 
%node_head = [find(ID==203):find(ID==216)]; % For "CTRLPT_PIPER_NODES.k"

% % node : 301013 (origin) 203 204 207 208 209 210 211 212 (sym) (206 213 215):(205 214 216)
%   
% [vy,k,e,ptsP]=LeastSquaresPlane(nodes([find(ID==301013),find(ID==203):find(ID==4),find(ID==207):find(ID==212)],2:4));
% vy = sign(vy(2))*vy;
% [vz,k,e,ptsP]=LeastSquaresPlane(nodes([find(ID==205),find(ID==206),find(ID==213),find(ID==214),find(ID==215),find(ID==216)],2:4));
% vz = sign(vz(3))*vz;
% vx = cross(vy',vz')';
% R = [vx,vy,vz];
% 
% % data : head Length & breadth, head to chin height (8 9 10)
% [Head_Length;Head_Breadth;Head_to_Chin_Height]./[Head_Length_Source;Head_Breadth_Source;Head_to_Chin_Height_Source];
% scale_factor = [Head_Length;Head_Breadth;Head_to_Chin_Height]./[Head_Length_Source;Head_Breadth_Source;Head_to_Chin_Height_Source];
% S = diag(scale_factor);
% 
% 
% %D = ones(size(node_head))'*nodes(ID==59,2:4);
% D = ones(size(node_head))'*nodes(ID==301013,2:4);
% node_out(node_head,2:4) = (nodes(node_head,2:4)-D)*(R*S/R) + D;
% clear ptsP k e vx vy vz S;

%----- SPINE -----------------------------------------------------
node_spine = [find(ID==23):find(ID==58),find(ID==71):find(ID==79),find(ID==132)];
%node_spine = [7:59,68:79,132,133]'; % For Original "LineModel_NODES.k"
% node : 132 (origin) -> 301013 (end)
% node : 132 (origin) -> 59 (end) % For Original "LineModel_NODES.k"
% data : seated height - 0.7605 * head to chin height,

spine_height = Seated_Height-0.7605*Head_to_Chin_Height;
spine_height_Source = Seated_Height_Source-0.7605*Head_to_Chin_Height_Source;
scale_factor =  spine_height/spine_height_Source;

D = ones(size(node_spine))'*node(ID==132,2:4);
d_head = nodes(ID==301017,2:4);
node_out(node_spine,2:4) = (node(node_spine,2:4)-D)*scale_factor + D;

%----- TRUNK -----------------------------------------------------
node_trunk = [find(ID==60):find(ID==67),find(ID==80):find(ID==87)];

D = ones(size(node_trunk,2),1)*node(ID==132,2:4);
S72 = scale_factor;
node_out(node_trunk,2:4) = (node(node_trunk,2:4)-D)*S72 + D;

%... and leg ---------------
temp_leg = [find(ID==174),find(ID==166)];

D = ones(size(temp_leg,2),1)*node(ID==132,2:4);
node_out(temp_leg(1),2:4) = (node(temp_leg(1),2:4)-D(1,:))*S72 + D(1,:);
node_out(temp_leg(2),2:4) = (node(temp_leg(2),2:4)-D(1,:))*S72 + D(1,:);

%----- Pelvis : 80 82 (breadth) 81 83 (depth) 79-132 (origin) ----
%pelvis : 80 82 (breadth) 81 83 (depth) 79-132 (origin)
%pelvis : BUTTOCK DEPTH & HIP BREADTH,STANDING
scale_factor = [Buttock_Depth ; Hipp_Breadth]./[Buttock_Depth_Source ; Hipp_Breadth_Source];
vy = [0 1 0]';

[vz,k,e,ptsP]=LeastSquaresPlane(node_out([find(ID==80):find(ID==83)],2:4));

O72 = mean(node_out([find(ID==79),find(ID==132)],2:4),1);
O72 = O72-(O72*vz+k)*vz';
O72 = ones(size(node_out([find(ID==80):find(ID==83)],2:4),1),1)*O72;
vz = sign(vz(3))*vz;
vx = cross(vy',vz')';
R = [vx,vy,vz];

S72b = diag([scale_factor/S72;1]);
node_out([find(ID==80):find(ID==83)],2:4) = (node_out([find(ID==80):find(ID==83)],2:4)-O72)*(R*S72b/R) + O72;
node_out(find(ID==temp_leg(1)),2:4) = (node_out(find(ID==temp_leg(1)),2:4)-O72(1,:))*(R*S72b/R) + O72(1,:);
node_out(find(ID==temp_leg(2)),2:4) = (node_out(find(ID==temp_leg(2)),2:4)-O72(2,:))*(R*S72b/R) + O72(2,:);

% abdo : 62 64 (breadth) 61 63 (depth) 77 (origin)
%  MODIF 63 (origin)
% abdomen : WAIST DEPTH & WAIST BREADTH
scale_factor = [Waist_Depth;Waist_Breadth]./[Waist_Depth_Source;Waist_Breadth_Source];
vy = [0 1 0]';
 
[vz,k,e,ptsP]=LeastSquaresPlane(node_out([find(ID==61):find(ID==64)],2:4));
O72 = node_out(ID==63,2:4);
O72 = O72-(O72*vz+k)*vz';
O72 = ones(size(node_out([find(ID==61):find(ID==64)],2:4),1),1)*O72;
vz = sign(vz(3))*vz;
vx = cross(vy',vz')';
R = [vx,vy,vz];

S72b = diag([scale_factor/S72;1]);
node_out([find(ID==61):find(ID==64)],2:4) = (node_out([find(ID==61):find(ID==64)],2:4)-O72)*(R*S72b/R) + O72; 
% thorax : 65 67 (breadth) 60 66 (depth) 73 (origin)
% MODIF 66 (origin)
% thorax : CHEST DEPTH & CHEST BREADTH
scale_factor = [Chest_Depth;Chest_Breadth]./[Chest_Depth_Source;Chest_Breadth_Source];
vy = [0 1 0]';

[vz,k,e,ptsP]=LeastSquaresPlane(node_out([find(ID==60),find(ID==65):find(ID==67)],2:4));
O72 = node_out(ID==66,2:4);
O72 = O72-(O72*vz+k)*vz';
O72 = ones(size(node_out([find(ID==60),find(ID==65):find(ID==67)],2:4),1),1)*O72;
vz = sign(vz(3))*vz;
vx = cross(vy',vz')';
R = [vx,vy,vz];
 
S72b = diag([scale_factor/S72;1]);
node_out([find(ID==60),find(ID==65):find(ID==67)],2:4) = (node_out([find(ID==60),find(ID==65):find(ID==67)],2:4)-O72)*(R*S72b/R) + O72;

% shoulder : 84 86 (breadth) 85 87 () 70 (origin)
% MODIF 87 (origin)
% shoulder : SHOULDER BREADTH

scale_factor = Shoulder_Breadth./Shoulder_Breadth_Source;
vy = [0 1 0]';

[vz,k,e,ptsP]=LeastSquaresPlane(node_out([find(ID==84):find(ID==87)],2:4));
O72 = node_out(ID==87,2:4);
O72 = O72-(O72*vz+k)*vz';
O72 = ones(size(node_out([find(ID==84):find(ID==87)],2:4),1),1)*O72;
vz = sign(vz(3))*vz;
vx = cross(vy',vz')';
R = [vx,vy,vz];
 
S72b = diag([scale_factor/S72;scale_factor/S72;1]);
node_out([find(ID==84):find(ID==87)],2:4) = (node_out([find(ID==84):find(ID==87)],2:4)-O72)*(R*S72b/R) + O72;

% %---- ONLY WITH ORIGINAL LineModel_NODE.k ---------------
% %neck : 88 89 90 91 (circumference) 68 (origin) 197 (nu)
% %neck : NECK CIRCUMFERENCE
% scale_factor = Neck_Circumference./Neck_Circumference_Source;
% vy = [0 1 0]';
% 
% [vz,k,e,ptsP]=LeastSquaresPlane(node_out([find(ID==88):find(ID==91)],2:4));
% O72 = node_out(ID==68,2:4);
% O72 = O72-(O72*vz+k)*vz';
% O72 = ones(size(node_out([find(ID==88):find(ID==91),find(ID==197)],2:4),1),1)*O72;
% vz = sign(vz(3))*vz;
% vx = cross(vy',vz')';
% R = [vx,vy,vz];
% 
% S72b = diag([scale_factor/S72;scale_factor/S72;1]);
%node_out([find(ID==88):find(ID==91),find(ID==197)],2:4) = (node_out([find(ID==88):find(ID==91),find(ID==197)],2:4)-O72)*(R*S72b/R) + O72;

%---- ARMS -----------------------------------------------------
%right arm : 
%   origin - 84
%   length - 84 99 102 (shoulder to elbow) ; 102 107 108 93 92 (forearm-hand)
%   circumference - 84 65 94 95 196 (shoulder) ; 99 96 97 98 195 (biceps) ; 102 100 101 103 194 (elbow) ;
%   circumference - 107 104 105 106 193 (forearm) ; 108 109 110 111 192 (wrist)

node_arm_right = [find(ID==65),find(ID==84),find(ID==92):find(ID==111),find(ID==192):find(ID==196)];
node_arm_left = [find(ID==67),find(ID==86),find(ID==112):find(ID==131),find(ID==198):find(ID==202)];

% 84 65 already scaled -> shoulder circumference
scale_factor = norm(node_out(ID==65,2:4)-node_out(ID==84,2:4))./norm(node(ID==65,2:4)-node(ID==84,2:4));

[vy,k,e,ptsP]=LeastSquaresPlane(node([find(ID==84),find(ID==65),find(ID==94),find(ID==95)],2:4));
vy = sign(vy(2))*vy;
vz = ptsP(1,:)-ptsP(2,:);
vz = sign(vz(3))*vz'/norm(vz);
vx = cross(vy',vz')';
R = [vx,vy,vz];

D = ones(size(node([find(ID==94),find(ID==95),find(ID==196)],2:4),1),1)*node(ID==84,2:4);
O72 = ones(size(node_out([find(ID==94),find(ID==95),find(ID==196)],2:4),1),1)*node_out(ID==84,2:4);

S72 = diag([scale_factor;1;scale_factor]);
node_out([find(ID==94),find(ID==95),find(ID==196)],2:4)=(node([find(ID==94),find(ID==95),find(ID==196)],2:4)-D)*(R*S72/R) + O72;

% arm lengths
scale_factor = [Shoulder_To_Elbow_Length; Forearm_Hand_Length]./[Shoulder_To_Elbow_Length_Source; Forearm_Hand_Length_Source];

D = ones(size(node([find(ID==99),find(ID==102)],2:4),1),1)*node(ID==84,2:4);
O72 = ones(size(node_out([find(ID==99),find(ID==102)],2:4),1),1)*node_out(ID==84,2:4);
node_out([find(ID==99),find(ID==102)],2:4)=(node([find(ID==99),find(ID==102)],2:4)-D)*scale_factor(1) + O72;

D = ones(size(node([find(ID==107),find(ID==108),find(ID==93),find(ID==92)],2:4),1),1)*node(ID==102,2:4);
O72 = ones(size(node_out([find(ID==107),find(ID==108),find(ID==93),find(ID==92)],2:4),1),1)*node_out(ID==102,2:4);
node_out([find(ID==107),find(ID==108),find(ID==93),find(ID==92)],2:4)=(node([find(ID==107),find(ID==108),find(ID==93),find(ID==92)],2:4)-D)*scale_factor(2) + O72;

% biceps circumference : 99 (origin) 96 97 98 195
scale_factor = Biceps_Circumference/Biceps_Circumference_Source;
 
D = ones(size(node([find(ID==96):find(ID==98),find(ID==195)],2:4),1),1)*node(ID==99,2:4);
O72 = ones(size(node_out([find(ID==96):find(ID==98),find(ID==195)],2:4),1),1)*node_out(ID==99,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==99):find(ID==96),find(ID==97),find(ID==98)],2:4));
vx = sign(vx(1))*vx;
vz = ptsP(1,:)-ptsP(2,:);
vz = sign(vz(3))*vz'/norm(vz);
vy = cross(vz',vx')';
R = [vx,vy,vz];
 
S72 = diag([1;scale_factor;scale_factor]);
node_out([find(ID==96):find(ID==98),find(ID==195)],2:4)=(node([find(ID==96):find(ID==98),find(ID==195)],2:4)-D)*(R*S72/R) + O72;
 
% elbow circumference : 102 (origin) 100 101 103 194
scale_factor = Elbow_Circumference/Elbow_Circumference_Source;

D = ones(size(node([find(ID==100),find(ID==101),find(ID==103),find(ID==194)],2:4),1),1)*node(ID==102,2:4);
O72 = ones(size(node_out([find(ID==100),find(ID==101),find(ID==103),find(ID==194)],2:4),1),1)*node_out(ID==102,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==102),find(ID==100),find(ID==101),find(ID==103)],2:4));
vx = sign(vx(1))*vx;
vz = ptsP(1,:)-ptsP(2,:);
vz = sign(vz(3))*vz'/norm(vz);
vy = cross(vz',vx')';
R = [vx,vy,vz];
 
S72 = diag([1;scale_factor;scale_factor]);
node_out([find(ID==100),find(ID==101),find(ID==103),find(ID==194)],2:4)=(node([find(ID==100),find(ID==101),find(ID==103),find(ID==194)],2:4)-D)*(R*S72/R) + O72;

% forearm circumference : 107 (origin) 104 105 106 193
scale_factor = Forearm_Circumference/Forearm_Circumference_Source;
%pos = [find(ID==104):find(ID==106),find(ID==193)];
%D = ones(size(node(pos,2:4),1),1)*node(ID==107,2:4);
%O72 = ones(size(node_out(pos,2:4),1),1)*node_out(107,2:4);
D = ones(size(node([find(ID==104),find(ID==105),find(ID==106),find(ID==193)],2:4),1),1)*node(ID==107,2:4);
O72 = ones(size(node_out([find(ID==104),find(ID==105),find(ID==106),find(ID==193)],2:4),1),1)*node_out(ID==107,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==107),find(ID==105),find(ID==104),find(ID==106)],2:4));
vx = sign(vx(1))*vx;
vz = ptsP(1,:)-ptsP(2,:);
vz = sign(vz(3))*vz'/norm(vz);
vy = cross(vz',vx')';
R = [vx,vy,vz];
S72 = diag([1;scale_factor(1);scale_factor(1)]);
%node_out(pos,2:4)=(node(pos,2:4)-D)*(R*S72/R) + O72;
node_out([find(ID==104),find(ID==105),find(ID==106),find(ID==193)],2:4)=(node([find(ID==104),find(ID==105),find(ID==106),find(ID==193)],2:4)-D)*(R*S72/R) + O72;


% wrist circumference : 108 (origin) 109 110 111 192 
scale_factor = Wrist_Circumference/Wrist_Circumference_Source;

pos = [find(ID==109),find(ID==110),find(ID==111),find(ID==192)];
D = ones(size(node([find(ID==109),find(ID==110),find(ID==111),find(ID==192)],2:4),1),1)*node(ID==108,2:4);
O72 = ones(size(node_out([find(ID==109),find(ID==110),find(ID==111),find(ID==192)],2:4),1),1)*node_out(ID==108,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==108),find(ID==110),find(ID==109),find(ID==111)],2:4));
vx = sign(vx(1))*vx;
vz = ptsP(1,:)-ptsP(2,:);
vz = sign(vz(3))*vz'/norm(vz);
vy = cross(vz',vx')';
R = [vx,vy,vz];
 
S72 = diag([1;scale_factor;scale_factor]);
node_out([find(ID==109),find(ID==110),find(ID==111),find(ID==192)],2:4)=(node([find(ID==109),find(ID==110),find(ID==111),find(ID==192)],2:4)-D)*(R*S72/R) + O72;

% left arm (symetry): 
node_out(node_arm_left(3:end),2:4) = node_out(node_arm_right(3:end),2:4);
node_out(node_arm_left(3:end),3) = -node_out(node_arm_left(3:end),3);
 
%---- LEGS -----------------------------------------------------
%right leg : 
%   origin - 174
%   length - 174 175 164 (hip to knee) ; 164 151 136 141 (knee to foot)
%   length - 141 139 (foot length) ; 140 138 (foot breadth)
%   circumference - 174 181 180 179 186 (thigh) ; 175 178 177 176 185 (upper leg) ; 164 162 163 165 184 (knee) ;
%   circumference - 151 152 142 153 182 (calf) ; 136 134 135 137 183 (ankle)
node_leg_right = [find(ID==134):find(ID==142),find(ID==151):find(ID==153),find(ID==162):find(ID==165),find(ID==174):find(ID==186)];
node_leg_left = [find(ID==143):find(ID==150),find(ID==156),find(ID==155),find(ID==157),find(ID==154),find(ID==158),find(ID==159),...
    find(ID==160),find(ID==161),find(ID==166):find(ID==173),find(ID==191),find(ID==190),find(ID==189),find(ID==188),find(ID==187)];


% leg lengths : KNEE HEIGHT,SEATED - BUTTOCK DEPTH ; KNEE HEIGHT,SEATED
leg_length = [Knee_Heigth - Buttock_Depth; Knee_Heigth];
leg_length_Source = [Knee_Heigth_Source - Buttock_Depth_Source; Knee_Heigth_Source];
scale_factor = leg_length./leg_length_Source;

pos = [find(ID==175),find(ID==164)];
D = ones(size(node(pos,2:4),1),1)*node(ID==174,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==174,2:4);
node_out(pos,2:4)=(node(pos,2:4)-D)*scale_factor(1) + O72;
 
pos = [find(ID==151),find(ID==136),find(ID==141)];
D = ones(size(node(pos,2:4),1),1)*node(ID==164,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==164,2:4);
node_out(pos,2:4)=(node(pos,2:4)-D)*scale_factor(2) + O72;

% thigh circumference : 174 (origin) 181 180 179 186
scale_factor = Thigh_Circumference/Thigh_Circumference_Source;

pos = [find(ID==181),find(ID==180),find(ID==179),find(ID==186)];
D = ones(size(node(pos,2:4),1),1)*node(ID==174,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==174,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==174),find(ID==181),find(ID==180),find(ID==179)],2:4));
vx = sign(vx(1))*vx;
vy = ptsP(1,:)-ptsP(2,:);
vy = sign(vy(2))*vy'/norm(vy);
vz = cross(vx',vy')';
R = [vx,vy,vz];
 
S72 = diag([1;scale_factor;scale_factor]);
node_out(pos,2:4)=(node(pos,2:4)-D)*(R*S72/R) + O72;

% upper leg circumference : 175 (origin) 178 177 176 185
scale_factor = Upper_Leg_Circumference/Upper_Leg_Circumference_Source;

pos = [find(ID==178),find(ID==177),find(ID==176),find(ID==185)];
D = ones(size(node(pos,2:4),1),1)*node(ID==175,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==175,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==175),find(ID==178),find(ID==177),find(ID==176)],2:4));
vx = sign(vx(1))*vx;
vy = ptsP(1,:)-ptsP(2,:);
vy = sign(vy(2))*vy'/norm(vy);
vz = cross(vx',vy')';
R = [vx,vy,vz];
 
S72 = diag([1;scale_factor;scale_factor]);
node_out(pos,2:4)=(node(pos,2:4)-D)*(R*S72/R) + O72;
 
% knee circumference : 164 (origin) 162 163 165 184
scale_factor = Knee_Circumference/Knee_Circumference_Source;

pos = [find(ID==162),find(ID==163),find(ID==165),find(ID==184)];
D = ones(size(node(pos,2:4),1),1)*node(ID==164,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==164,2:4);

[vx,k,e,ptsP]=LeastSquaresPlane(node([find(ID==164),find(ID==162),find(ID==163),find(ID==165)],2:4));
vx = sign(vx(1))*vx;
vy = ptsP(1,:)-ptsP(2,:);
vy = sign(vy(2))*vy'/norm(vy);
vz = cross(vx',vy')';
R = [vx,vy,vz];
 
S72 = diag([1;scale_factor;scale_factor]);
node_out(pos,2:4)=(node(pos,2:4)-D)*(R*S72/R) + O72;

% calf circumference : 151 (origin) 152 142 153 182
scale_factor = Calf_Circumference/Calf_Circumference_Source;

pos = [find(ID==152),find(ID==142),find(ID==153),find(ID==182)];
D = ones(size(node(pos,2:4),1),1)*node(ID==151,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==151,2:4);
 
[vz,k,e,ptsP]=LeastSquaresPlane(node([find(ID==151),find(ID==152),find(ID==142),find(ID==153)],2:4));
vz = sign(vz(3))*vz;
vy = ptsP(1,:)-ptsP(2,:);
vy = sign(vy(2))*vy'/norm(vy);
vx = cross(vy',vz')';
R = [vx,vy,vz];
 
S72 = diag([scale_factor;scale_factor;1]);
node_out(pos,2:4)=(node(pos,2:4)-D)*(R*S72/R) + O72;

% ankle circumference : 136 (origin) 134 135 137 183
scale_factor = Ankle_Circumference/Ankle_Circumference_Source;

pos = [find(ID==134),find(ID==135),find(ID==137),find(ID==183)];
D = ones(size(node(pos,2:4),1),1)*node(ID==136,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==136,2:4);

[vz,k,e,ptsP]=LeastSquaresPlane(node([find(ID==136),find(ID==134),find(ID==135),find(ID==137)],2:4));
vz = sign(vz(3))*vz;
vy = ptsP(1,:)-ptsP(2,:);
vy = sign(vy(2))*vy'/norm(vy);
vx = cross(vy',vz')';
R = [vx,vy,vz];
 
S72 = diag([scale_factor;scale_factor;1]);
node_out(pos,2:4)=(node(pos,2:4)-D)*(R*S72/R) + O72;

% foot : 141 139 (length) ; 140 138 (breadth)
scale_factor = [Foot_Breadth;Foot_Length]./[Foot_Breadth_Source;Foot_Length_Source];

pos = [find(ID==139),find(ID==140),find(ID==138)];
D = ones(size(node(pos,2:4),1),1)*node(ID==141,2:4);
O72 = ones(size(node_out(pos,2:4),1),1)*node_out(ID==141,2:4);

[vz,k,e,ptsP]=LeastSquaresPlane(node([find(ID==141),find(ID==139),find(ID==140),find(ID==138)],2:4));
vz = sign(vz(3))*vz;
vx = ptsP(1,:)-ptsP(2,:);
vx = sign(vx(1))*vx'/norm(vx);
vy = cross(vz',vx')';
R = [vx,vy,vz];
 
S72 = diag([scale_factor(2);scale_factor(1);1]);
node_out(pos,2:4)=(nodes(pos,2:4)-D)*(R*S72/R) + O72;

% left leg (symetry) : 
node_out(node_leg_left,2:4) = node_out(node_leg_right,2:4);
node_out(node_leg_left,3) = -node_out(node_leg_left,3);

clear i pos vx vy vz k e ptsP D R scale_factor S72;
clear O72 R72 S72b temp leg;
 
nodes(Lower_Body_ID,:) = node_out;

%
%%=========== Scaling Neck =================================================
%%--- Vertebral Body diameter [mm] (Kasai et al. 1996) (male) -------
%Body_diameter_M =[
%    8.79 0.86
%    9.77 1.08
%    10.95 0.45
%    11.32 1.12
%    12.05 0.58
%    12.33 0.74
%    12.83 0.88
%    13.30 0.67
%    13.78 0.53
%    14.13 0.66
%    14.68 0.49
%    15.70 0.70
%    16.56 0.82
%    17.60 0.90
%    17.73 0.85
%    17.77 0.77
%    18.01 0.58
%    18.23 0.45];
%
%x = 1:18;
%Mean_D_Age = interp1(x,Body_diameter_M(:,1),Age);
%
%%--- Vertebral Body cevical length [mm] (Kasai et al. 1996) (male) --
%Cervical_length_M =[
%19.5 1.8
%28.2 2.1
%34.4 2.3
%39.3 1.7
%42.9 2.2
%45.2 1.4
%47.0 1.7
%49.1 1.3
%50.9 2.3
%53.1 1.9
%55.0 2.2
%57.0 2.0
%61.1 1.5
%65.9 2.4
%68.2 1.5
%68.9 1.8
%70.2 1.9
%70.7 2.7];
%
%Mean_L_Age = interp1(x,Cervical_length_M(:,1),Age);
%
%%--- Facet angels [deg] (Kasai et al. 1996) [c7 c6 c5 c4 c3] --------
%Facet_Angles_M =[
%    66.9 4.2 63.8 3.9 57.1 3.6 53.2 3.0 42.1 2.6
%    59.0 4.0 55.9 5.3 53.2 3.2 49.4 3.1 38.3 3.2
%    51.9 4.3 50.2 2.1 50.1 3.8 44.9 4.5 34.8 2.6
%    48.9 4.9 47.9 3.6 48.3 3.1 42.5 2.0 32.6 2.9
%    46.1 2.4 45.4 3.1 46.2 3.8 39.9 2.0 30.4 2.5
%    45.0 2.9 43.9 3.4 44.0 3.7 39.1 2.8 29.8 2.3
%    43.8 2.8 43.1 3.9 42.9 4.0 38.2 2.3 29.5 3.0
%    42.7 2.8 43.2 3.4 43.0 2.3 37.7 2.3 29.1 3.7
%    42.0 3.7 42.0 3.9 42.8 3.1 37.4 2.9 28.6 2.8
%    41.0 3.1 42.0 3.4 42.0 3.7 37.3 2.8 27.6 3.1
%    39.6 3.5 41.1 3.3 42.0 3.6 36.6 3.3 27.3 2.8
%    40.8 3.8 40.1 2.2 42.0 3.3 36.8 3.7 26.6 2.8
%    39.8 3.0 40.4 2.2 42.1 2.8 37.2 2.8 27.1 3.5
%    40.3 4.1 40.8 3.6 42.1 4.9 36.7 3.2 27.3 3.4
%    39.9 4.0 41.0 3.5 40.6 3.2 35.1 1.9 27.3 4.0
%    40.1 3.5 41.1 3.5 41.2 3.4 35.3 2.0 28.2 3.7
%    39.2 3.4 41.2 2.4 40.8 3.1 36.2 3.7 27.4 4.3
%    39.5 4.2 41.2 4.1 42.3 2.5 36.1 4.5 27.4 4.0];
%
%Mean_F_Age = interp1(x,Facet_Angles_M(:,1:2:end),Age);
%
%%--- NECK HEIGHT GEBOD (from old Kriging points) --------------------
%Neck_Height_Age = interp1([1.5 3 6],[83.6746 92.04 107.028],Age);
%Neck_Height_Source = interp1([1.5 3 6],[83.6746 92.04 107.028],Source_Age);
%
%%--- NECK CIRCUMFERENCE GEBOD ---------------------------------------
%Neck_Circ_Age = interp1([1.5 3 6],[219.5 238.5 260],Age);
%
%%--- C2 Canal Diameter [mm] (Wang et al. 2001) (male) ---------------
%Mean_C2_Canal_Age = interp1([1.5 3 6],[13.6 14.2 15.4],Age);
%Mean_C2_Canal_Source = interp1([1.5 3 6],[13.6 14.2 15.4],Source_Age);
%
%%===== Scale Control points ===============================================
%%--------------------------------------------------------------------
%neck_nodes = [301080 301081 301082 301083 301084 301085 301086 301087];
%% _b -> bottow, _t -> topp of vertebrae
%% _a -> anterior, _p -> posterior
%b_nodes = [301111; 301107; 301103; 301099; 301095; 301091];
%t_nodes = [301110; 301106; 301102; 301098; 301094; 301090];
%p_nodes = [301108; 301104; 301100; 301096; 301092; 301088];
%a_nodes = [301109; 301105; 301101; 301097; 301093; 301089];
%at_nodes = [301052; 301056; 301060; 301064; 301068; 301074];
%pt_nodes = [301053; 301057; 301061; 301065; 301069; 301071];
%ab_nodes = [301050; 301055; 301059; 301063; 301067; 301073];
%pb_nodes = [301051; 301054; 301058; 301062; 301066; 301070];
%C2_b_Nodes = [301075 301072];
%Extra_nodes = [301001 301077 301076 301020 301078 301079 301021 301002
%    301003 301004 301022 301023 301024 301025 0 0
%    301005 301006 301026 301027 301028 301029 0 0
%    301007 301008 301030 301031 301032 301033 0 0
%    301009 301010 301034 301035 301036 301037 0 0
%    301011 301012 301038 301039 301040 301041 0 0
%    301014 301015 301042 301043 301044 301045 0 0];
%
%Extra_nodes2 = [301013 301016 301017 301018 301019 301046 301047 301048 301049];
%
%r_nodes = [301022 301025; 301027 301028; 301030 301031; 301034 301035; 301038 301039];
%l_nodes = [301023 301024; 301026 301029; 301032 301033; 301036 301037; 301041 301040];
%
%%--- Rigid Translation [dx dz] --------------------------------------
%Origo_Source = nodes(find(ID==301050),2:4);
%Origo_3YO = [-6.901844 -1.901066e-004 196.57156];
%Origo_1_5YO = [Origo_3YO(1)+7 Origo_3YO(2) Origo_3YO(3)-33];
%Origo_6YO = [Origo_3YO(1)-5.5 Origo_3YO(2) Origo_3YO(3)+56.5];
%Origo_Age = interp1([1.5 3 6],[Origo_1_5YO; Origo_3YO; Origo_6YO],Age);
%Translation_Age = Origo_Age-Origo_Source;
%nodes([find(ID==203):find(ID==216),find(ID==301001):find(ID==301087)],2:4) = nodes([find(ID==203):find(ID==216),find(ID==301001):find(ID==301087)],2:4) + Translation_Age;
%
%%------ Measure length of spine on Source control points ------------
%Spine_length_Source = norm(nodes(find(ID==301051),2:4)-nodes(find(ID==301013),2:4));
%
%%----------- Neck Circumference -------------------------------------
%Neck_F = nodes([find(ID==301080) find(ID==301082)],2:4);
%Neck_B = nodes([find(ID==301081) find(ID==301083)],2:4);
%Neck_R = nodes([find(ID==301084) find(ID==301085)],2:4);
%Neck_L = nodes([find(ID==301086) find(ID==301087)],2:4);
%
%Depth = (norm(Neck_B(1,:)-Neck_F(1,:))+norm(Neck_B(2,:)-Neck_F(2,:)))/2;
%Width = (norm(Neck_R(1,:)-Neck_L(1,:))+norm(Neck_R(2,:)-Neck_L(2,:)))/2;
%a = Width/2;
%b = Depth/2;
%lambda = (a-b)/(a+b);
%Neck_Circ_FE = pi*(a+b)*(1+3*lambda^2/(10+sqrt(4-3*lambda^2)));
%scale_Circ = Neck_Circ_FE/Neck_Circ_Age;
%
%FB_u = (Neck_F(1,:)-Neck_B(1,:));
%n_depth_u = (FB_u)/norm(FB_u);
%scaled_FB_u = norm(FB_u)*scale_Circ;
%d = (scaled_FB_u-norm(FB_u))/2;
%nodes(find(ID==301080),2:4) = nodes(find(ID==301080),2:4)+n_depth_u*d;
%nodes(find(ID==301081),2:4) = nodes(find(ID==301081),2:4)-n_depth_u*d;
%FB_l = (Neck_F(2,:)-Neck_B(2,:));
%n_depth_l = (FB_l)/norm(FB_l);
%scaled_FB_l = norm(FB_l)*scale_Circ;
%d = (scaled_FB_l-norm(FB_l))/2;
%nodes(find(ID==301082),2:4) = nodes(find(ID==301082),2:4)+n_depth_l*d;
%nodes(find(ID==301083),2:4) = nodes(find(ID==301083),2:4)-n_depth_l*d;
%
%RL_u = (Neck_R(1,:)-Neck_L(1,:));
%n_width_u = RL_u/norm(RL_u);
%scaled_RL_u = norm(RL_u)*scale_Circ;
%d = (scaled_RL_u-norm(RL_u))/2;
%nodes(find(ID==301084),2:4) = nodes(find(ID==301084),2:4)+n_width_u*d;
%nodes(find(ID==301086),2:4) = nodes(find(ID==301086),2:4)-n_width_u*d;
%
%RL_l = (Neck_R(2,:)-Neck_L(2,:));
%n_width_l = RL_l/norm(RL_l);
%scaled_RL_l = norm(RL_l)*scale_Circ;
%d = (scaled_RL_l-norm(RL_l))/2;
%nodes(find(ID==301085),2:4) = nodes(find(ID==301085),2:4)+n_width_u*d;
%nodes(find(ID==301087),2:4) = nodes(find(ID==301087),2:4)-n_width_u*d;
%
%%----------- Vertebral diameter -------------------------------------
%for i = 1:6
%    p = nodes([find(ID==p_nodes(i))],2:4);
%    a = nodes([find(ID==a_nodes(i))],2:4);
%    
%    vect_dia = p-a;
%    dist_dia(i) = norm(vect_dia);
%    dir_dia(i,:) = vect_dia/dist_dia(i);
%end
%
%p = nodes([find(ID==C2_b_Nodes(2))],2:4);
%a = nodes([find(ID==C2_b_Nodes(1))],2:4);
%
%vect_dia = p-a;
%dist_dia(7) = norm(vect_dia);
%dir_dia(7,:) = vect_dia/dist_dia(7);
%
%mean_D = sum(dist_dia(2:6))/5;
%scale_D = Mean_D_Age/mean_D;
%dia_Scaled = dist_dia*scale_D;
%
%
%for i = 1:7
%    if i<7
%        nodes(find(ID==p_nodes(i)),2:4) = nodes(find(ID==a_nodes(i)),2:4)+dia_Scaled(i)*dir_dia(i,:);
%        
%        nodes(find(ID==pt_nodes(i)),2:4) = nodes(find(ID==pt_nodes(i)),2:4)+(dia_Scaled(i)-dist_dia(i))*dir_dia(i,:);
%        nodes(find(ID==pb_nodes(i)),2:4) = nodes(find(ID==pb_nodes(i)),2:4)+(dia_Scaled(i)-dist_dia(i))*dir_dia(i,:);
%        
%        nodes(find(ID==b_nodes(i)),2:4) = nodes(find(ID==b_nodes(i)),2:4)+(dia_Scaled(i)-dist_dia(i))/2*dir_dia(i,:);
%        nodes(find(ID==t_nodes(i)),2:4) = nodes(find(ID==t_nodes(i)),2:4)+(dia_Scaled(i)-dist_dia(i))/2*dir_dia(i,:);
%    else
%        nodes(find(ID==C2_b_Nodes(2)),2:4) = nodes(find(ID==C2_b_Nodes(1)),2:4)+dia_Scaled(i)*dir_dia(i,:);
%    end
%    if i==1
%        for t = 1:size(Extra_nodes,2)
%            nodes(find(ID==Extra_nodes(i,t)),2:4) = nodes(find(ID==Extra_nodes(i,t)),2:4)+(dia_Scaled(i)-dist_dia(i))*dir_dia(i,:);
%        end
%    elseif i>1
%        for t = 1:size(Extra_nodes,2)-2
%            nodes(find(ID==Extra_nodes(i,t)),2:4) = nodes(find(ID==Extra_nodes(i,t)),2:4)+(dia_Scaled(i)-dist_dia(i))*dir_dia(i,:);
%        end
%    end
%end
%
%%----------- Vertebral canal diameter -------------------------------
%
%C2_aCanal = nodes([find(ID==C2_b_Nodes(2))],[2 4]);
%C2_pCanal = nodes([find(ID==Extra_nodes(7,1))],[2 4]);
%
%vect_Canal = C2_aCanal-C2_pCanal;
%dist_Canal = norm(vect_Canal);
%dir_Canal = vect_Canal/dist_Canal;
%
%Canal_Scale = Mean_C2_Canal_Age/Mean_C2_Canal_Source;
%Canal_Scaled = dist_Canal*Canal_Scale;
%Offset = Canal_Scaled-dist_Canal;
%
%for i = 1:7
%    if i==1
%        for t = 1:size(Extra_nodes,2)
%            nodes(find(ID==Extra_nodes(i,t)),2:4) = nodes(find(ID==Extra_nodes(i,t)),2:4)+Offset*dir_dia(i,:);
%        end
%    elseif i>1
%        for t = 1:size(Extra_nodes,2)-2
%            nodes(find(ID==Extra_nodes(i,t)),2:4) = nodes(find(ID==Extra_nodes(i,t)),2:4)+Offset*dir_dia(i,:);
%        end
%    end
%end
%
%%----------- Vertebral height ---------------------------------------
%for i = 1:6
%    b = nodes([find(ID==b_nodes(i,1))],2:4);
%    t = nodes([find(ID==t_nodes(i,1))],2:4);
%    
%    vect_height = t-b;
%    length_height(i) = norm(vect_height);
%    dir_height(i,:) = vect_height/length_height(i);
%end
%
%Length = sum(length_height(2:end));
%Scale_L = Mean_L_Age/Length;
%Length_Scaled = length_height*Scale_L;
%
%for i = 1:6
%    nodes(find(ID==t_nodes(i)),2:4) = nodes(find(ID==b_nodes(i)),2:4)+Length_Scaled(i)*dir_height(i,:);
%    nodes(find(ID==at_nodes(i)),2:4) = nodes(find(ID==at_nodes(i)),2:4)+(Length_Scaled(i)-length_height(i))*dir_height(i,:);
%    nodes(find(ID==pt_nodes(i)),2:4) = nodes(find(ID==pt_nodes(i)),2:4)+(Length_Scaled(i)-length_height(i))*dir_height(i,:);
%    nodes(find(ID==a_nodes(i)),2:4) = nodes(find(ID==a_nodes(i)),2:4)+(Length_Scaled(i)-length_height(i))/2*dir_height(i,:);
%    nodes(find(ID==p_nodes(i)),2:4) = nodes(find(ID==p_nodes(i)),2:4)+(Length_Scaled(i)-length_height(i))/2*dir_height(i,:);
%    if i==1
%        for t = 1:size(Extra_nodes,2)
%            nodes(find(ID==Extra_nodes(i,t)),2:4) = nodes(find(ID==Extra_nodes(i,t)),2:4)+(Length_Scaled(i)-length_height(i))*dir_height(i,:);
%        end
%    elseif i>1
%        for t = 1:size(Extra_nodes,2)-2
%            nodes(find(ID==Extra_nodes(i,t)),2:4) = nodes(find(ID==Extra_nodes(i,t)),2:4)+(Length_Scaled(i)-length_height(i))*dir_height(i,:);
%        end
%    end
%end
%
%
%%----------- C2 Vertebral height --------------
%
%%height of the second cervical vertebra was measured from the inferior
%%aspect of of the vertebral body to the tip of the dens
%%nodes(find(ID==Extra_nodes2(1)),2:4) = nodes(find(ID==Extra_nodes2(1)),2:4)+(Dp_Scaled(i)-length_p(i))*Dir_p(i,:);
%
%%----------- Facet angles -------------------------------------------
%clear b t
%for i = 1:5    
%    fb(i,:) = nodes([find(ID==r_nodes(i,2))],2:4);
%    ft = nodes([find(ID==r_nodes(i,1))],2:4);    
%    Facet_vector = fb(i,:)-ft;     
%    alpha_f(i) = atand(Facet_vector(1)/Facet_vector(3));
%        
%    b = nodes([find(ID==b_nodes(i+1,1))],2:4);
%    t = nodes([find(ID==t_nodes(i+1,1))],2:4);    
%    Body_vector = b-t;
%    alpha_body(i) = atand(Body_vector(1)/Body_vector(3));
%       
%    Facet_vector = Facet_vector([1 3]);
%    Body_vector = Body_vector([1 3]); 
%    
%    d_f(i) = norm(Facet_vector);
%    
%    Facet_angle(i) = acosd((dot(Facet_vector,Body_vector))/(norm(Facet_vector)*norm(Body_vector)));            
%end
%
%scale_f = fliplr(Mean_F_Age)./Facet_angle;
%Scaled_facet = Facet_angle.*scale_f;
%Adjust_angle = Facet_angle-Scaled_facet;
%alpha_f_new = alpha_f-Adjust_angle;
%
%x1 = d_f.*sind(alpha_f); 
%z1 = d_f.*cosd(alpha_f);
%x2 = d_f.*sind(alpha_f_new); 
%z2 = d_f.*cosd(alpha_f_new);
%
%x = x1-x2;
%z = z1-z2;
%
%facets_t_scaled = [fb(:,1)+x' fb(:,3)+z'];
%
%for i = 1:5
%    nodes(find(ID==r_nodes(i,2)),2) = facets_t_scaled(i,1);
%    nodes(find(ID==r_nodes(i,2)),4) = facets_t_scaled(i,2);
%    nodes(find(ID==l_nodes(i,2)),2) = facets_t_scaled(i,1);
%    nodes(find(ID==l_nodes(i,2)),4) = facets_t_scaled(i,2);
%end
%
%%----------- Cervical Length ----------------------------------------
%Scale_lit = Neck_Height_Age/Neck_Height_Source;
%Spine_Vector = nodes(find(ID==b_nodes(1)),2:4)-nodes(find(ID==Extra_nodes2(1)),2:4);
%Spine_current_length = norm(Spine_Vector);
%Spine_Direction = -Spine_Vector/Spine_current_length;
%Scaled_baseline_length = Spine_length_Source*Scale_lit;
%Scale_Current = Scaled_baseline_length/Spine_current_length;
%Scaled_Current_length = Scale_Current*Spine_current_length;
%Distribut_offset = (Scaled_Current_length-Spine_current_length)/6;
%
%for i = 1:6
%    for k = 1:7-i
%        if i+k<7
%            nodes(find(ID==b_nodes(i+k)),2:4) = nodes(find(ID==b_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==t_nodes(i+k)),2:4) = nodes(find(ID==t_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==a_nodes(i+k)),2:4) = nodes(find(ID==a_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==p_nodes(i+k)),2:4) = nodes(find(ID==p_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==at_nodes(i+k)),2:4) = nodes(find(ID==at_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==pt_nodes(i+k)),2:4) = nodes(find(ID==pt_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==ab_nodes(i+k)),2:4) = nodes(find(ID==ab_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%            nodes(find(ID==pb_nodes(i+k)),2:4) = nodes(find(ID==pb_nodes(i+k)),2:4)+Distribut_offset*Spine_Direction;
%        end
%        for t = 1:size(Extra_nodes,2)
%            if isempty(nodes(find(ID==Extra_nodes(i+k,t)),2:4))<1
%                nodes(find(ID==Extra_nodes(i+k,t)),2:4) = nodes(find(ID==Extra_nodes(i+k,t)),2:4)+Distribut_offset*Spine_Direction;
%            end
%        end
%    end
%    
%    for m = 1:length(C2_b_Nodes)
%        nodes(find(ID==C2_b_Nodes(m)),2:4) = nodes(find(ID==C2_b_Nodes(m)),2:4)+Distribut_offset*Spine_Direction;
%    end
%    
%    for t = 1:size(Extra_nodes2,2)
%        nodes(find(ID==Extra_nodes2(t)),2:4) = nodes(find(ID==Extra_nodes2(t)),2:4)+Distribut_offset*Spine_Direction;
%    end
%end


%%------ Write to k-file ---------------------------------------------
%asemb = [];
%for x=1:length(nodes)
%    node_line = [sprintf('%8s',num2str(nodes(x,1),6)),sprintf('%16s',num2str(nodes(x,2),6)),...
%        sprintf('%16s',num2str(nodes(x,3),6)),sprintf('%16s',num2str(nodes(x,4),6)),sprintf('%8s','0'),sprintf('%8s','0'),'\n'];
%    
%    asemb = [asemb node_line];
%end
%
%asemb = ['*NODES\n',...
%    '$#   nid               x               y               z      tc      rc\n',...
%    asemb '*END\n'];
%
%fid = fopen(['Scaled_Nodes.k'], 'w');
%fprintf(fid,asemb);
%fclose(fid);



% %------ Write to k-file ---------------------------------------------
% asemb = [];
% for x=1:length(node_out)
%     node_line = [sprintf('%8s',num2str(node_out(x,1))),sprintf('%16s',num2str(node_out(x,2))),...
%         sprintf('%16s',num2str(node_out(x,3))),sprintf('%16s',num2str(node_out(x,4))),sprintf('%8s','0'),sprintf('%8s','0'),'\n'];
%     
%     asemb = [asemb node_line];
% end
% 
% asemb = ['*NODES\n',...
%     '$#   nid               x               y               z      tc      rc\n',...
%     asemb '*END\n'];
% 
% fid = fopen(['Scaled_Nodes.k'], 'w');
% fprintf(fid,asemb);
% fclose(fid);
endfunction
