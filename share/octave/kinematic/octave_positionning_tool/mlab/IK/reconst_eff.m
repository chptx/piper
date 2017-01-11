function Output=reconst_eff(model,dim,ang,rep,eff,cDim,Tgt);
% 
% 
% fonction permettant de calculer la position ou l'orientation d'un organe
% terminal (seule une coordonnée est renvoyée)

%   Gilles Monnier, INRETS, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
%       rx, ry, rz, weuler_xyz
%   Historique des revisions majeures:
%       Rev 1.0 15/10/2004 : creation
%       Rev 2.0 18/01/2004 : possibilité de définir plusieurs eff et prise
%       en compte des angles à atteindre pour calculer rx, ry et rz

if ~iscell(eff), eff={eff}; end,
joints=fieldnames(model.kinematic);

nFr=size(rep.(joints{1}),3);
Pos(length(eff))=struct('x',ones(1,nFr),'y',ones(1,nFr),'z',ones(1,nFr),...
  'xx',ones(1,nFr),'xy',ones(1,nFr),'xz',ones(1,nFr),...
  'yx',ones(1,nFr),'yy',ones(1,nFr),'yz',ones(1,nFr),...
  'zx',ones(1,nFr),'zy',ones(1,nFr),'zz',ones(1,nFr),...
  'rx',ones(1,nFr),'ry',ones(1,nFr),'rz',ones(1,nFr));

for iee=1:length(eff),
  switch lower(eff{iee}.Type),
    case 'joint',
      eff{iee}.BodyName=model.kinematic.(eff{iee}.Name).BodyName;
      eff{iee}.LocalPosition=[0 0 0];
    case 'remarkable',
      eff{iee}.BodyName=model.kinematic.(model.remarkable.(eff{iee}.Name).ref_joint).BodyName;
      eff{iee}.LocalPosition=dim.(eff{iee}.Name);
    case 'skinpoint',
      SBodyName=eff{iee}.Name(1:end-4);
      eff{iee}.BodyName=SBodyName;
      eff{iee}.LocalPosition=[];
    case 'orientation',
      eff{iee}.LocalPosition=[0 0 0];
  end,
  
% 	if isfield(eff{iee},'indexJoint'), idxjt=eff{iee}.indexJoint;
    try, idxjt=eff{iee}.indexJoint;
    catch,
% 	else,
      idxjt=[];
      for ijt=1:length(joints),
        jName=lower(model.kinematic.(joints{ijt}).BodyName);
        if isequal(jName,lower(eff{iee}.BodyName)), idxjt=ijt; break; end,
      end,
      if isempty(idxjt),
        for ijt=1:length(joints),
          jName=lower(model.kinematic.(joints{ijt}).ShortBodyName);
          if isequal(jName,lower(eff{iee}.BodyName)), idxjt=ijt; break; end,
        end,
      end,
      if isempty(idxjt),
        continue, % error(['No such bodyname: ' eff{iee}.BodyName]); 
      end,
	end,
  ref_joint=joints{idxjt};
  
  %%%%%%%%%%%%%%%%%%%systeme de coordonne du body
  rep_body=rep.(ref_joint);
  Pos(iee).xx=reshape(rep_body(1,1,:),1,[]);
  Pos(iee).xy=reshape(rep_body(2,1,:),1,[]);
  Pos(iee).xz=reshape(rep_body(3,1,:),1,[]);
  Pos(iee).yx=reshape(rep_body(1,2,:),1,[]);
  Pos(iee).yy=reshape(rep_body(2,2,:),1,[]);
  Pos(iee).yz=reshape(rep_body(3,2,:),1,[]);
  Pos(iee).zx=reshape(rep_body(1,3,:),1,[]);
  Pos(iee).zy=reshape(rep_body(2,3,:),1,[]);
  Pos(iee).zz=reshape(rep_body(3,3,:),1,[]);
  
  for ifr=1:nFr,
    if ~isempty(eff{iee}.LocalPosition),
      tmp=rep_body(:,:,ifr)*[eff{iee}.LocalPosition 1]';
      Pos(iee).x(ifr)=tmp(1);
      Pos(iee).y(ifr)=tmp(2);
      Pos(iee).z(ifr)=tmp(3);
    else,
      if ~isequal(rep.(joints{1})(:,:,ifr),zeros(4)),
        post=onePosture(ang,ifr);
        %       repfr=reconst_mvt(model,dim,post);
        repfr=onerep(rep,ifr);
        if ~isnan(repfr.(joints{1})(1,1)),
          RecSkin=...
            reconstSkin(model,repfr,post,dim,dim.bodSkin,dim.NextPrev,{eff{iee}.Name});
          
          Pos(iee).x(ifr)=RecSkin.(eff{iee}.Name).x;
          Pos(iee).y(ifr)=RecSkin.(eff{iee}.Name).y;
          Pos(iee).z(ifr)=RecSkin.(eff{iee}.Name).z;
        else,
          Pos(iee).x(ifr)=NaN;
          Pos(iee).y(ifr)=NaN;
          Pos(iee).z(ifr)=NaN;
        end,
      end,
    end,
  end,
  
  Pos(iee).rx=ones(1,nFr); Pos(iee).ry=ones(1,nFr); Pos(iee).rz=ones(1,nFr);
%   if isfield(eff{iee},'kinematic'),
  try,
    if isequal(eff{iee}.kinematic.rotation,'+rx+ry+rz'),
      angini=[0 0 0];
      if (nargin==7),
        if isfield(Tgt{iee},'rx'), angini(1)=Tgt{iee}.rx(1)*pi/180; end,
        if isfield(Tgt{iee},'ry'), angini(2)=Tgt{iee}.ry(1)*pi/180; end,
        if isfield(Tgt{iee},'rz'), angini(3)=Tgt{iee}.rz(1)*pi/180; end,
      end,
      psi=ones(1,nFr); teta=psi; phi=psi;
      R=rep_body(1:3,1:3,:);
      for ifr=1:size(R,3),      
        p1=eff{iee}.kinematic.perm1;
        Mperm1=eye(3); Mperm1=Mperm1(:,abs(p1));
        Mperm1=Mperm1.*(ones(3,1)*sign(p1));
        
        offset=pi/180*eff{iee}.kinematic.offset; Moffset=eye(3);
        if ~isequal(offset,[0 0 0]),
          Moffset=rz(offset(3))*ry(offset(2))*rx(offset(1));
        end,
        
        p2=eff{iee}.kinematic.perm2;
        Mperm2=eye(3); Mperm2=Mperm2(:,abs(p2));
        Mperm2=Mperm2.*(ones(3,1)*sign(p2));
        
        Rt=Moffset'*Mperm1'*R(:,:,ifr)*Mperm2';
        
        [psi(ifr),teta(ifr),phi(ifr)]=weuler_xyz(Rt,angini);
        %verification que l'on prend bien la bonne solution (meme à + ou -2 pi)
        if ifr~=1,
          if abs(teta(ifr)-teta(ifr-1))>pi, teta(ifr)=teta(ifr)-abs(teta(ifr)-teta(ifr-1))/(teta(ifr)-teta(ifr-1))*2*pi; end,
          if abs(psi(ifr)-psi(ifr-1))>pi, psi(ifr)=psi(ifr)-abs(psi(ifr)-psi(ifr-1))/(psi(ifr)-psi(ifr-1))*2*pi; end,
          if abs(phi(ifr)-phi(ifr-1))>pi, phi(ifr)=phi(ifr)-abs(phi(ifr)-phi(ifr-1))/(phi(ifr)-phi(ifr-1))*2*pi; end,
        end,
        if (nargin==7),
          if abs(teta(ifr)-angini(2))>pi, teta(ifr)=teta(ifr)-abs(teta(ifr)-angini(2))/(teta(ifr)-angini(2))*2*pi; end,
          if abs(psi(ifr)-angini(1))>pi, psi(ifr)=psi(ifr)-abs(psi(ifr)-angini(1))/(psi(ifr)-angini(1))*2*pi; end,
          if abs(phi(ifr)-angini(3))>pi, phi(ifr)=phi(ifr)-abs(phi(ifr)-angini(3))/(phi(ifr)-angini(3))*2*pi; end,
        end,
        angini=[psi(ifr),teta(ifr),phi(ifr)];
      end,  
      Pos(iee).rx=psi*180/pi; Pos(iee).ry=teta*180/pi; Pos(iee).rz=phi*180/pi;
      
      
    elseif isequal(eff{iee}.kinematic.rotation,'+rz+ry+rx'),
      angini=[0 0 0];
      if (nargin==7),
        if isfield(Tgt{iee},'rx'), angini(3)=Tgt{iee}.rx(1)*pi/180; end,
        if isfield(Tgt{iee},'ry'), angini(2)=Tgt{iee}.ry(1)*pi/180; end,
        if isfield(Tgt{iee},'rz'), angini(1)=Tgt{iee}.rz(1)*pi/180; end,
      end,
      psi=ones(1,nFr); teta=psi; phi=psi;
      R=rep_body(1:3,1:3,:);
      for ifr=1:size(R,3),      
        p1=eff{iee}.kinematic.perm1;
        Mperm1=eye(3); Mperm1=Mperm1(:,abs(p1));
        Mperm1=Mperm1.*(ones(3,1)*sign(p1));
        
        offset=pi/180*eff{iee}.kinematic.offset; Moffset=eye(3);
        if ~isequal(offset,[0 0 0]),
          Moffset=rz(offset(3))*ry(offset(2))*rx(offset(1));
        end,
        
        p2=eff{iee}.kinematic.perm2;
        Mperm2=eye(3); Mperm2=Mperm2(:,abs(p2));
        Mperm2=Mperm2.*(ones(3,1)*sign(p2));
        
        Rt=Moffset'*Mperm1'*R(:,:,ifr)*Mperm2';
        
        [psi(ifr),teta(ifr),phi(ifr)]=weuler_zyx(Rt,angini);
        %verification que l'on prend bien la bonne solution (meme à + ou -2 pi)
        if ifr~=1,
          if abs(teta(ifr)-teta(ifr-1))>pi, teta(ifr)=teta(ifr)-abs(teta(ifr)-teta(ifr-1))/(teta(ifr)-teta(ifr-1))*2*pi; end,
          if abs(psi(ifr)-psi(ifr-1))>pi, psi(ifr)=psi(ifr)-abs(psi(ifr)-psi(ifr-1))/(psi(ifr)-psi(ifr-1))*2*pi; end,
          if abs(phi(ifr)-phi(ifr-1))>pi, phi(ifr)=phi(ifr)-abs(phi(ifr)-phi(ifr-1))/(phi(ifr)-phi(ifr-1))*2*pi; end,
        end,
        if (nargin==7),
          if abs(teta(ifr)-angini(2))>pi, teta(ifr)=teta(ifr)-abs(teta(ifr)-angini(2))/(teta(ifr)-angini(2))*2*pi; end,
          if abs(psi(ifr)-angini(1))>pi, psi(ifr)=psi(ifr)-abs(psi(ifr)-angini(1))/(psi(ifr)-angini(1))*2*pi; end,
          if abs(phi(ifr)-angini(3))>pi, phi(ifr)=phi(ifr)-abs(phi(ifr)-angini(3))/(phi(ifr)-angini(3))*2*pi; end,
        end,
        angini=[psi(ifr),teta(ifr),phi(ifr)];
      end,  
      Pos(iee).rx=phi*180/pi; Pos(iee).ry=teta*180/pi; Pos(iee).rz=psi*180/pi;
      
      
    else,
      error('Rotation order not implemented');
    end, %isequal(eff{iee}.kinematic.rotation,'+rx+ry+rz'),
  end, %isfield(eff{iee},'kinematic'),            %try
  
end, %iee

if nargin>5,
  if ~isempty(cDim),
    if isstr(cDim), Output=Pos.(cDim);
    else,
      for id=1:length(cDim), Output.(cDim{id})=Pos.(cDim{id}); end,
    end,
  else, Output=Pos;
  end,
else, Output=Pos;
end,
