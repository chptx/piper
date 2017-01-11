function Segment=Segment_Spine(ListofALs,ALs,Spine)

k=0;

NameAL='VC1';id=find(strcmp(ListofALs,NameAL));
VC1=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC1;

NameAL='VL5';id=find(strcmp(ListofALs,NameAL));
VL5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL5;
NameAL='DL5';id=find(strcmp(ListofALs,NameAL));
DL5=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL5;

NameAL='VL4';id=find(strcmp(ListofALs,NameAL));
VL4=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL4;
NameAL='DL4';id=find(strcmp(ListofALs,NameAL));
DL4=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL4;

NameAL='VL3';id=find(strcmp(ListofALs,NameAL));
VL3=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL3;
NameAL='DL3';id=find(strcmp(ListofALs,NameAL));
DL3=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL3;

NameAL='VL2';id=find(strcmp(ListofALs,NameAL));
VL2=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL2;
NameAL='DL2';id=find(strcmp(ListofALs,NameAL));
DL2=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL2;

NameAL='VL1';id=find(strcmp(ListofALs,NameAL));
VL1=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VL1;
NameAL='DL1';id=find(strcmp(ListofALs,NameAL));
DL1=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DL1;

NameAL='VT01';id=find(strcmp(ListofALs,NameAL));
VT01=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT01;
NameAL='DT01';id=find(strcmp(ListofALs,NameAL));
DT01=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT01;

NameAL='VT02';id=find(strcmp(ListofALs,NameAL));
VT02=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT02;
NameAL='DT02';id=find(strcmp(ListofALs,NameAL));
DT02=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT02;

NameAL='VT03';id=find(strcmp(ListofALs,NameAL));
VT03=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT03;
NameAL='DT03';id=find(strcmp(ListofALs,NameAL));
DT03=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT03;

NameAL='VT04';id=find(strcmp(ListofALs,NameAL));
VT04=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT04;
NameAL='DT04';id=find(strcmp(ListofALs,NameAL));
DT04=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT04;

NameAL='VT05';id=find(strcmp(ListofALs,NameAL));
VT05=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT05;
NameAL='DT05';id=find(strcmp(ListofALs,NameAL));
DT05=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT05;

NameAL='VT06';id=find(strcmp(ListofALs,NameAL));
VT06=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT06;
NameAL='DT06';id=find(strcmp(ListofALs,NameAL));
DT06=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT06;

NameAL='VT07';id=find(strcmp(ListofALs,NameAL));
VT07=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT07;
NameAL='DT07';id=find(strcmp(ListofALs,NameAL));
DT07=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT07;

NameAL='VT08';id=find(strcmp(ListofALs,NameAL));
VT08=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT08;
NameAL='DT08';id=find(strcmp(ListofALs,NameAL));
DT08=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT08;

NameAL='VT09';id=find(strcmp(ListofALs,NameAL));
VT09=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT09;
NameAL='DT09';id=find(strcmp(ListofALs,NameAL));
DT09=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT09;

NameAL='VT10';id=find(strcmp(ListofALs,NameAL));
VT10=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT10;
NameAL='DT10';id=find(strcmp(ListofALs,NameAL));
DT10=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT10;

NameAL='VT11';id=find(strcmp(ListofALs,NameAL));
VT11=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT11;
NameAL='DT11';id=find(strcmp(ListofALs,NameAL));
DT11=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT11;

NameAL='VT12';id=find(strcmp(ListofALs,NameAL));
VT12=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT12;
NameAL='DT12';id=find(strcmp(ListofALs,NameAL));
DT12=[ALs(id).X ALs(id).Y ALs(id).Z];
k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT12;


% NameAL='VC1';id=find(strcmp(ListofALs,NameAL));
% VC1=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC1;
% NameAL='DC1';id=find(strcmp(ListofALs,NameAL));
% DC1=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC1;
% 
% NameAL='VC2';id=find(strcmp(ListofALs,NameAL));
% VC2=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC2;
% NameAL='DC2';id=find(strcmp(ListofALs,NameAL));
% DC2=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC2;
% 
% NameAL='VC3';id=find(strcmp(ListofALs,NameAL));
% VC3=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC3;
% NameAL='DC3';id=find(strcmp(ListofALs,NameAL));
% DC3=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC3;
% 
% NameAL='VC4';id=find(strcmp(ListofALs,NameAL));
% VC4=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC4;
% NameAL='DC4';id=find(strcmp(ListofALs,NameAL));
% DC3=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC4;
% 
% NameAL='VC5';id=find(strcmp(ListofALs,NameAL));
% VC5=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC5;
% NameAL='DC5';id=find(strcmp(ListofALs,NameAL));
% DC5=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC5;
% 
% NameAL='VC6';id=find(strcmp(ListofALs,NameAL));
% VC6=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC6;
% NameAL='DC6';id=find(strcmp(ListofALs,NameAL));
% DC6=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC6;
% 
% NameAL='VC7';id=find(strcmp(ListofALs,NameAL));
% VC7=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC7;
% NameAL='DC7';id=find(strcmp(ListofALs,NameAL));
% DC7=[ALs(id).X ALs(id).Y ALs(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC7;


 [QT08,OrigT08]=BCS_Spine('Body_Thoracic_T08',VT08,DT08,VC1,VL5,'endplate_up_T08.stl','endplate_down_T08.stl');

   
   

hold on; visu_axe(QT08,OrigT08,200,'r');



%---local coordinates of bones meshes
ListOfBones=Spine.Bones;
for i=1:length(ListOfBones)
    v=Spine.Patch(i).vertices;
    f=Spine.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-OrigT08;
        v(j,:)=v1*QT08;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end
 [QT07,OrigT07]=BCS_Spine('Body_Thoracic_T07',VT07,DT07,VC1,VL5,'endplate_up_T07.stl','endplate_down_T07.stl');
%---local coordinates of joint centers

v1=OrigT07-OrigT08; OrigT07=v1*QT08;

Segment.JointCenterProximal=[OrigT08 1];
Segment.JointCenterDistal=[OrigT07, 1];
Segment.RamsisPointProximal='T08';
Segment.RamsisPointDistal='T07';
Segment.Toisb=[QT08 OrigT08'; 0,0,0,1];

end