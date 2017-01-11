function Segment=Segment_Spine1(ListofALs,ALs,Spine1)

k=0;
NameAL='VL5';id=find(strcmp(ListofALs,NameAL));
VL5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL5;
NameAL='DL5';id=find(strcmp(ListofALs,NameAL));
DL5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL5;

NameAL='Center_Vertebra_L5';id=find(strcmp(ListofALs,NameAL));
Center_Vertebra_L5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Vertebra_L5;
NameAL='Center_Vertebra_L1';id=find(strcmp(ListofALs,NameAL));
Center_Vertebra_L1=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=Center_Vertebra_L1;


%Center_Vertebra_L5=[-5.724255, 142.055,	-806.925]
%Center_Vertebra_L1=[10.3759,	122.0805,	-650.089]

axuVertebra=zeros(3);

%Definition of Y
axuVertebra(:,2)=Center_Vertebra_L1-Center_Vertebra_L5;
axuVertebra(:,2)=axuVertebra(:,2)/norm(axuVertebra(:,2));
%Definition of Z
axuVertebra(:,3)= cross(VL5-DL5,axuVertebra(:,2));
axuVertebra(:,3)= axuVertebra(:,3)/norm(axuVertebra(:,3));
%Definition of X
axuVertebra(:,1)=cross(axuVertebra(:,2),axuVertebra(:,3));
axuVertebra(:,1)=axuVertebra(:,1)/norm(axuVertebra(:,1));

Orig=Center_Vertebra_L5;
Q=axuVertebra;


% %
% if isempty(filePlateDown)
%     % Coccyx
%     [normal2,~,~,centre]=plane_fittingXtof(0,filePlateUp);
% elseif isempty(filePlateUp)
%     % Cervical C1
%     [normal2,~,~,centre]=plane_fittingXtof(0,filePlateDown);
% else
%     % All other vertebrae (C2-C7, T01-T12, L1-L5)
%     [normal2,~,~,centre]=plane_fittingXtof(0,filePlateUp,filePlateDown);
% end
% % normalv is pointing upwards (L5 to C1) and is used to reorient
% %         the vertebra's vertical normal, normal2, if necessary...
% normalv=(VC1-VL5);
% normalv=normalv/norm(normalv);
% %
% if (normalv(:).'*normal2(:))<0
% %                    warning(['Reoriented (upwards) normal 2 of item ',num2str(item)])
%     normal2=-normal2;
% end
% % Symmetry plane defined by vertical and by ventral and dorsal
% %                    landmarks
% normal1=cross(normal2,Vcurr-Dcurr);
% normal1=normal1/norm(normal1);
% %
% normal3=cross(normal1,normal2);
% %
% axuVertebra=[normal1(:),normal2(:),normal3(:)];
% %
% Q=axuVertebra;
% Orig=centre;
    

hold on; visu_axe(Q,Orig,200,'r');

%---local coordinates of bones meshes
ListOfBones=Spine1.Bones;
for i=1:length(ListOfBones)
    v=Spine1.Patch(i).vertices;
    f=Spine1.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig;
        v(j,:)=v1*Q;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%---local coordinates of joint centers
v1=Center_Vertebra_L5-Orig; Center_Vertebra_L5=v1*Q;
v1=Center_Vertebra_L1-Orig; Center_Vertebra_L1=v1*Q;

Segment.JointCenterProximal=[Orig 1];
Segment.JointCenterDistal=[Center_Vertebra_L1, 1];
Segment.RamsisPointProximal='GLK';
Segment.RamsisPointDistal='GBL';
Segment.Toisb=[Q Orig'; 0,0,0,1];

end