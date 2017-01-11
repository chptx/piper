function [rep,art]=reconst_art(model,dim,angrmr,TargetJoint,repini)
% [rep,art]=reconst_art(model,dim,angrmr,[TargetJoint],[repini])
% 

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			rx
%				ry
%				rz
%   Historique des revisions majeures:
%       Rev 1.0 29/03/2006 : creation
%       Mod TR pour autoriser plusieur frames sur art.

nframe=angrmr.nFrames;
kinematic=model.kinematic;

%si un body est spécifié, on ne calcul que les repères entre ce body et la
%racine, sinon, on calcule tout
if nargin==4,
  if isstr(TargetJoint),
    joints{1}=TargetJoint;
    ref_joint=kinematic.(TargetJoint).ref_joint;
    while ~isequal(ref_joint,''),
      joints{end+1,1}=ref_joint;
      ref_joint=kinematic.(ref_joint).ref_joint;
    end,
    joints=joints(end:-1:1);
  else,
    joints=TargetJoint;
  end,
elseif nargin==5, joints={TargetJoint};
else,
  joints=fieldnames(kinematic);
end,

njoint=size(joints,1);

%initialisation
if nargin<5,
  for ijt=1:njoint, rep.(joints{ijt})=zeros(4,4,nframe); end,
else, rep=repini;
end,

for ijt=1:njoint,
	%%%%%%%%%%%%%%%%%%%systeme de coordonne du body precedent
	if isempty(kinematic.(joints{ijt}).ref_joint)
		for ifr=1:nframe, prev(:,:,ifr)=eye(3); end,
	else,
		prev=rep.(kinematic.(joints{ijt}).ref_joint)(1:3,1:3,:);
	end,
	
	%%%%%%%%%%%%%%%%%%%première permutation entre le body precedent et le
	%%%%%%%%%%%%%%%%%%%systeme d'axe de rotation
	perm1=kinematic.(joints{ijt}).perm1;
	Mperm1=eye(3); Mperm1=Mperm1(:,abs(perm1));
	Mperm1=Mperm1.*(ones(3,1)*sign(perm1));
	
	%%%%%%%%%%%%%%%%%offset
	offset=pi/180*kinematic.(joints{ijt}).offset;
  Moffset=eye(3);
  if ~isequal(offset,[0 0 0]),
  	Moffset=rz(offset(3))*ry(offset(2))*rx(offset(1));
  end,
	
	%%%%%%%%%%%%%%%%%%%rotation des angles articulaires
	angtmp=angrmr.(joints{ijt});
	rot=kinematic.(joints{ijt}).rotation;
	
	%%%%%%%%%%%%%%%%%%%deuxième permutation entre le systeme d'axe de rotation
	%%%%%%%%%%%%%%%%%%%et le body correspondant
	perm2=kinematic.(joints{ijt}).perm2;
	Mperm2=eye(3); Mperm2=Mperm2(:,abs(perm2));
	Mperm2=Mperm2.*(ones(3,1)*sign(perm2));
	
	for ifr=1:nframe,
		mdp=eye(3); MDP=struct('rx',mdp,'ry',mdp,'rz',mdp);
		for ir=1:length(rot)/3,
      switch rot(3*ir-2:3*ir),
        case '+rx'; tmp=rx(+pi/180*angtmp.rx(ifr)); tmp2=tmp;
        case '-rx'; tmp=rx(-pi/180*angtmp.rx(ifr)); tmp2=tmp; tmp2(1,1)=-1;
        case '+ry'; tmp=ry(+pi/180*angtmp.ry(ifr)); tmp2=tmp;
        case '-ry'; tmp=ry(-pi/180*angtmp.ry(ifr)); tmp2=tmp; tmp2(2,2)=-1;
        case '+rz'; tmp=rz(+pi/180*angtmp.rz(ifr)); tmp2=tmp;
        case '-rz'; tmp=rz(-pi/180*angtmp.rz(ifr)); tmp2=tmp; tmp2(3,3)=-1;
      end,
      MDP.(rot(3*ir-1:3*ir))=mdp*tmp2;
      mdp=mdp*tmp;
		end,
		
		%%%%%%%%%%%%%%%%%%%somme de toutes les rotations
		rep.(joints{ijt})(1:3,1:3,ifr)=prev(1:3,1:3,ifr)*Mperm1*Moffset*mdp*Mperm2;
		art.(joints{ijt}).rx(1:3,1:3,ifr)=prev(1:3,1:3,ifr)*Mperm1*Moffset*(MDP.rx);
		art.(joints{ijt}).ry(1:3,1:3,ifr)=prev(1:3,1:3,ifr)*Mperm1*Moffset*(MDP.ry);
		art.(joints{ijt}).rz(1:3,1:3,ifr)=prev(1:3,1:3,ifr)*Mperm1*Moffset*(MDP.rz);
		
		%%%%%%%%%%%%%%%%%%%calcul des trajectoires
		if isempty(kinematic.(joints{ijt}).ref_joint),
			tmp=angrmr.(joints{ijt});
			trj=[tmp.x(ifr) tmp.y(ifr) tmp.z(ifr)];
		else,
			trj=rep.(kinematic.(joints{ijt}).ref_joint)(1:3,4,ifr)'+...
				(prev(1:3,1:3,ifr)*dim.(joints{ijt})')';
		end,
		
		%%%%%%%%%%%%%on remet tout en 4*4
		reptmp=rep.(joints{ijt});
		rep.(joints{ijt})(1:4,1:4,ifr)=[reptmp(1:3,1:3,ifr) trj' ;[0 0 0 1]];
		
	end, %ifr
end, %ijt

