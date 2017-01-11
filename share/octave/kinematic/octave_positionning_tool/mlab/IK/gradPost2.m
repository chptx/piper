function [J,P]=gradPost2(model,dim,posture,eff,dofs,Tgt);
% J=gradPost2(model,dim,posture,eff,dofs,Tgt);
% calcul de la Jacobienne des angles impliqués dans le déplacement de
% l'organe terminal, ainsi que la position de l'organe terminal

%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendances externes:
%   Historique des revisions majeures:
%       Rev 1.0 30/03/2006 : creation

Da=0.1;
% identification des articulations proximales de chaque effecteur
for ieff=1:length(eff),
  [ref_joint,prox_joints{ieff}]=getRefJoint2(model,eff(ieff));
end,
AllJoints=fieldnames(model.kinematic);

[ref_joint,joints]=getRefJoint2(model,eff);
[rep,art]=reconst_art(model,dim,posture,joints);
P=reconst_eff(model,dim,posture,rep,eff,'',Tgt);

Pp=[[P.x]  ; [P.y]  ; [P.z]]; % position de l'effecteur
Px=[[P.xx] ; [P.xy] ; [P.xz]]; % vecteur x de l'effecteur
Py=[[P.yx] ; [P.yy] ; [P.yz]]; % vecteur y de l'effecteur
Pz=[[P.zx] ; [P.zy] ; [P.zz]]; % vecteur z de l'effecteur
Pa=[[P.rx] ; [P.ry] ; [P.rz]]; % angle d'orientation de l'effecteur

for idof=1:length(dofs),
  idx=find(dofs{idof}=='.');
  Art=dofs{idof}(1:idx-1);
  dd=dofs{idof}(idx+1:end);
  
  
  % initialisation à zero
  iniV=zeros(length(eff),1);
  J(idof)=struct('x', iniV,'y', iniV,'z', iniV,...
                 'xx',iniV,'xy',iniV,'xz',iniV,...
                 'yx',iniV,'yy',iniV,'yz',iniV,...
                 'zx',iniV,'zy',iniV,'zz',iniV,...
                 'rx',iniV,'ry',iniV,'rz',iniV);
  if ~isfield(rep,Art), continue, end,
  ArtPos=rep.(Art)(1:3,4);
  switch dd,
    case 'x', J(idof).x=ones(length(eff),1);
    case 'y', J(idof).y=ones(length(eff),1);
    case 'z', J(idof).z=ones(length(eff),1);
    otherwise,
      
      ArtVec=art.(Art).(dd)(1:3,find(strcmp(dd,{'rx' 'ry' 'rz'})));
      
      for ieff=1:length(eff),
        % test si l'articulation est proximale a l'effecteur ou non
        if isempty(find(strcmp(Art,prox_joints{ieff}))), continue, end,
        
        DP=RPxcross(ArtVec,Pp(:,ieff)-ArtPos)*pi/180;
        Dx=RPxcross(ArtVec,Px(:,ieff))*pi/180;
        Dy=RPxcross(ArtVec,Py(:,ieff))*pi/180;
        Dz=RPxcross(ArtVec,Pz(:,ieff))*pi/180;
        J(idof).x(ieff,1)=DP(1);
        J(idof).y(ieff,1)=DP(2);
        J(idof).z(ieff,1)=DP(3);
        J(idof).xx(ieff,1)=Dx(1);
        J(idof).xy(ieff,1)=Dx(2);
        J(idof).xz(ieff,1)=Dx(3);
        J(idof).yx(ieff,1)=Dy(1);
        J(idof).yy(ieff,1)=Dy(2);
        J(idof).yz(ieff,1)=Dy(3);
        J(idof).zx(ieff,1)=Dz(1);
        J(idof).zy(ieff,1)=Dz(2);
        J(idof).zz(ieff,1)=Dz(3);
        
        if isfield(eff{ieff},'kinematic'),
          
          % matrice d'orientation du body
          RpDr=rep.(AllJoints{eff{ieff}.indexJoint})(1:3,1:3)+[Dx Dy Dz]*Da;
          
          % permutations eventuelles
          p1=eff{ieff}.kinematic.perm1;
          Mperm1=eye(3); Mperm1=Mperm1(:,abs(p1));
          Mperm1=Mperm1.*(ones(3,1)*sign(p1));
          offset=pi/180*eff{ieff}.kinematic.offset; Moffset=eye(3);
          if ~isequal(offset,[0 0 0]),
            Moffset=rz(offset(3))*ry(offset(2))*rx(offset(1));
          end,
          p2=eff{ieff}.kinematic.perm2;
          Mperm2=eye(3); Mperm2=Mperm2(:,abs(p2));
          Mperm2=Mperm2.*(ones(3,1)*sign(p2));
          RpDr2=Moffset'*Mperm1'*RpDr*Mperm2';
          
          if isequal(eff{ieff}.kinematic.rotation,'+rx+ry+rz'),
            [psi2,teta2,phi2] = weuler_xyz(RpDr2,[Pa(1,ieff) Pa(2,ieff) Pa(3,ieff)]*pi/180);
            
            if psi2*180/pi-Pa(1,ieff)<-180, psi2=psi2+2*pi; end,
            if psi2*180/pi-Pa(1,ieff)>180, psi2=psi2-2*pi; end,
            J(idof).rx(ieff,1)=(psi2*180/pi-Pa(1,ieff))/Da;
            
            if teta2*180/pi-Pa(2,ieff)<-180, teta2=teta2+2*pi; end,
            if teta2*180/pi-Pa(2,ieff)>180, teta2=teta2-2*pi; end,
            J(idof).ry(ieff,1)=(teta2*180/pi-Pa(2,ieff))/Da;
            
            if phi2*180/pi-Pa(3,ieff)<-180, phi2=phi2+2*pi; end,
            if phi2*180/pi-Pa(3,ieff)>180, phi2=phi2-2*pi; end,
            J(idof).rz(ieff,1)=(phi2*180/pi-Pa(3,ieff))/Da;
            
          elseif isequal(eff{ieff}.kinematic.rotation,'+rz+ry+rx'),
            [psi2,teta2,phi2] = weuler_zyx(RpDr2,[Pa(3,ieff) Pa(2,ieff) Pa(1,ieff)]*pi/180);
            
            if psi2*180/pi-Pa(3,ieff)<-180, psi2=psi2+2*pi; end,
            if psi2*180/pi-Pa(3,ieff)>180, psi2=psi2-2*pi; end,
            J(idof).rz(ieff,1)=(psi2*180/pi-Pa(3,ieff))/Da;
            
            if teta2*180/pi-Pa(2,ieff)<-180, teta2=teta2+2*pi; end,
            if teta2*180/pi-Pa(2,ieff)>180, teta2=teta2-2*pi; end,
            J(idof).ry(ieff,1)=(teta2*180/pi-Pa(2,ieff))/Da;
            
            if phi2*180/pi-Pa(1,ieff)<-180, phi2=phi2+2*pi; end,
            if phi2*180/pi-Pa(1,ieff)>180, phi2=phi2-2*pi; end,
            J(idof).rx(ieff,1)=(phi2*180/pi-Pa(1,ieff))/Da;
            
          else, error('Rotation order not implemented (see also reconst_eff)');
          end,
        end,
        
      end, %ieff
  end, %switch dd
  
end, % idof

return,