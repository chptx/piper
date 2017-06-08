% Copyright (C) 2017 UCBL-Ifsttar
% This file is part of the PIPER Framework.
% Version: 1.0.0
% 
% The PIPER Framework is free software: you can redistribute it and/or
% modify it under the terms of the GNU General Public License as published
% by the Free Software Foundation, either version 2 of the License, or (at
% your option) any later version.
% 
% The PIPER Framework is distributed in the hope that it will be useful,
% but WITHOUT ANY WARRANTY; without even the implied warranty of
% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
% General Public License for more details. You should have received a copy
% of the GNU General Public License along with the PIPER Framework.
% If not, see <http://www.gnu.org/licenses/>.
% 
% Contributors include Xuguang Wang, Ilias Theodorakos, Guillaume Pacquaut
% (UCBL-Ifsttar)
% 
% This work has received funding from the European Union Seventh Framework
% Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).
% 
function rcs=reconstract(model,dim,angles)

kinematic=model.Kinematic;
joints=fieldnames(kinematic);
num_joint=length(joints);

%initialisation
for i_joint=1:num_joint
    rcs.(joints{i_joint})=zeros(4,4);
end

for i_joint=1:num_joint
    %%%%%%%%%%%%%%%%%%%systeme de coordonne du body precedent
    if isempty(kinematic.(joints{i_joint}).ref_joint)
        prev(:,:)=eye(3);
    else
        prev=rcs.(kinematic.(joints{i_joint}).ref_joint)(1:3,1:3);
    end
    %%%%%%%%%%%%%%%%%%%première permutation entre le body precedent et le
    %%%%%%%%%%%%%%%%%%%systeme d'axe de rotation
    perm1=kinematic.(joints{i_joint}).perm1;
    Mperm1=eye(3); Mperm1=Mperm1(:,abs(perm1));
    Mperm1=Mperm1.*(ones(3,1)*sign(perm1));   
    %%%%%%%%%%%%%%%%%offset
    offset=pi/180*kinematic.(joints{i_joint}).offset;
    Moffset=eye(3);
    if ~isequal(offset,[0 0 0])
        Moffset=rz(offset(3))*ry(offset(2))*rx(offset(1));
    end
    %%%%%%%%%%%%%%%%%%%rotation des angles articulaires
    angtmp=angles.(joints{i_joint});
    rot=kinematic.(joints{i_joint}).rotation;
    %%%%%%%%%%%%%%%%%%%deuxième permutation entre le systeme d'axe de rotation
    %%%%%%%%%%%%%%%%%%%et le body correspondant
    perm2=kinematic.(joints{i_joint}).perm2;
    Mperm2=eye(3); Mperm2=Mperm2(:,abs(perm2));
    Mperm2=Mperm2.*(ones(3,1)*sign(perm2));
    
    mdp=eye(3);
    for ir=1:length(rot)/3
        switch rot(3*ir-2:3*ir)
            case '+rx'; tmp=rx(+pi/180*angtmp.rx);
            case '-rx'; tmp=rx(-pi/180*angtmp.rx);
            case '+ry'; tmp=ry(+pi/180*angtmp.ry);
            case '-ry'; tmp=ry(-pi/180*angtmp.ry);
            case '+rz'; tmp=rz(+pi/180*angtmp.rz);
            case '-rz'; tmp=rz(-pi/180*angtmp.rz);
        end
        
        mdp=mdp*tmp;
        %%%%%%%%%%%%%%%%%%%somme de toutes les rotations
        rcs.(joints{i_joint})(1:3,1:3)=prev(1:3,1:3)*Mperm1*Moffset*mdp*Mperm2;
        %%%%%%%%%%%%%%%%%%%calcul des trajectoires
        if isempty(kinematic.(joints{i_joint}).ref_joint)
            tmp=angles.(joints{i_joint});
            trj=[tmp.x tmp.y tmp.z];
        else
            trj=rcs.(kinematic.(joints{i_joint}).ref_joint)(1:3,4)'+...
                (prev(1:3,1:3)*dim.(joints{i_joint})')';
        end
        %%%%%%%%%%%%%on remet tout en 4*4
        reptmp=rcs.(joints{i_joint});
        rcs.(joints{i_joint})(1:4,1:4)=[reptmp(1:3,1:3) trj' ;[0 0 0 1]];
    end
end 
