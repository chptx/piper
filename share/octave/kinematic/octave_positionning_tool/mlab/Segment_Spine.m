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

% NameAL='VT01';id=find(strcmp(ListALNames,NameAL));
% VT01=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT01;
% NameAL='DT01';id=find(strcmp(ListALNames,NameAL));
% DT01=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT01;
% 
% NameAL='VT02';id=find(strcmp(ListALNames,NameAL));
% VT02=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT02;
% NameAL='DT02';id=find(strcmp(ListALNames,NameAL));
% DT02=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT02;
% 
% NameAL='VT03';id=find(strcmp(ListALNames,NameAL));
% VT03=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT03;
% NameAL='DT03';id=find(strcmp(ListALNames,NameAL));
% DT03=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT03;
% 
% NameAL='VT04';id=find(strcmp(ListALNames,NameAL));
% VT04=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT04;
% NameAL='DT04';id=find(strcmp(ListALNames,NameAL));
% DT04=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT04;
% 
% NameAL='VT05';id=find(strcmp(ListALNames,NameAL));
% VT05=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT05;
% NameAL='DT05';id=find(strcmp(ListALNames,NameAL));
% DT05=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT05;
% 
% NameAL='VT06';id=find(strcmp(ListALNames,NameAL));
% VT06=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT06;
% NameAL='DT06';id=find(strcmp(ListALNames,NameAL));
% DT06=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT06;
% 
% NameAL='VT07';id=find(strcmp(ListALNames,NameAL));
% VT07=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT07;
% NameAL='DT07';id=find(strcmp(ListALNames,NameAL));
% DT07=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT07;
% 
% NameAL='VT08';id=find(strcmp(ListALNames,NameAL));
% VT08=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT08;
% NameAL='DT08';id=find(strcmp(ListALNames,NameAL));
% DT08=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT08;
% 
% NameAL='VT09';id=find(strcmp(ListALNames,NameAL));
% VT09=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT09;
% NameAL='DT09';id=find(strcmp(ListALNames,NameAL));
% DT09=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT09;
% 
% NameAL='VT10';id=find(strcmp(ListALNames,NameAL));
% VT10=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT10;
% NameAL='DT10';id=find(strcmp(ListALNames,NameAL));
% DT10=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT10;
% 
% NameAL='VT11';id=find(strcmp(ListALNames,NameAL));
% VT11=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT11;
% NameAL='DT11';id=find(strcmp(ListALNames,NameAL));
% DT11=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT11;
% 
% NameAL='VT12';id=find(strcmp(ListALNames,NameAL));
% VT12=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VT12;
% NameAL='DT12';id=find(strcmp(ListALNames,NameAL));
% DT12=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DT12;
% 
% 
% NameAL='VC1';id=find(strcmp(ListALNames,NameAL));
% VC1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC1;
% NameAL='DC1';id=find(strcmp(ListALNames,NameAL));
% DC1=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC1;
% 
% NameAL='VC2';id=find(strcmp(ListALNames,NameAL));
% VC2=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC2;
% NameAL='DC2';id=find(strcmp(ListALNames,NameAL));
% DC2=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC2;
% 
% NameAL='VC3';id=find(strcmp(ListALNames,NameAL));
% VC3=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC3;
% NameAL='DC3';id=find(strcmp(ListALNames,NameAL));
% DC3=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC3;
% 
% NameAL='VC4';id=find(strcmp(ListALNames,NameAL));
% VC4=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC4;
% NameAL='DC4';id=find(strcmp(ListALNames,NameAL));
% DC3=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC4;
% 
% NameAL='VC5';id=find(strcmp(ListALNames,NameAL));
% VC5=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC5;
% NameAL='DC5';id=find(strcmp(ListALNames,NameAL));
% DC5=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC5;
% 
% NameAL='VC6';id=find(strcmp(ListALNames,NameAL));
% VC6=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC6;
% NameAL='DC6';id=find(strcmp(ListALNames,NameAL));
% DC6=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC6;
% 
% NameAL='VC7';id=find(strcmp(ListALNames,NameAL));
% VC7=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=VC7;
% NameAL='DC7';id=find(strcmp(ListALNames,NameAL));
% DC7=[TabALnames(id).X TabALnames(id).Y TabALnames(id).Z];
% k=k+1;TabLM(k).Name=NameAL;TabLM(k).Data=DC7;


[Q1,Orig1]=BCS_Spine('Body_Lumbar_L1',VL1,DL1,VC1,VL5,'endplate_up_L1.stl','endplate_down_L1.stl');
[Q2,Orig2]=BCS_Spine('Body_Lumbar_L2',VL2,DL2,VC1,VL5,'endplate_up_L2.stl','endplate_down_L2.stl');
[Q3,Orig3]=BCS_Spine('Body_Lumbar_L3',VL3,DL3,VC1,VL5,'endplate_up_L3.stl','endplate_down_L3.stl');
[Q4,Orig4]=BCS_Spine('Body_Lumbar_L4',VL4,DL4,VC1,VL5,'endplate_up_L4.stl','endplate_down_L4.stl');
[Q5,Orig5]=BCS_Spine('Body_Lumbar_L5',VL5,DL5,VC1,VL5,'endplate_up_L5.stl','endplate_down_L5.stl');

% [Q,Orig]=BCS_Spine('Body_Thoracic_T01',VT01,DT01,VC1,VL5,'endplate_up_T01.stl','endplate_down_T01.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T02',VT02,DT02,VC1,VL5,'endplate_up_T02.stl','endplate_down_T02.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T03',VT03,DT03,VC1,VL5,'endplate_up_T03.stl','endplate_down_T03.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T04',VT04,DT04,VC1,VL5,'endplate_up_T04.stl','endplate_down_T04.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T05',VT05,DT05,VC1,VL5,'endplate_up_T05.stl','endplate_down_T05.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T06',VT06,DT06,VC1,VL5,'endplate_up_T06.stl','endplate_down_T06.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T07',VT07,DT07,VC1,VL5,'endplate_up_T07.stl','endplate_down_T07.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T08',VT08,DT08,VC1,VL5,'endplate_up_T08.stl','endplate_down_T08.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T09',VT09,DT09,VC1,VL5,'endplate_up_T09.stl','endplate_down_T09.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T10',VT10,DT10,VC1,VL5,'endplate_up_T10.stl','endplate_down_T10.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T11',VT11,DT11,VC1,VL5,'endplate_up_T11.stl','endplate_down_T11.stl');
% [Q,Orig]=BCS_Spine('Body_Thoracic_T12',VT12,DT12,VC1,VL5,'endplate_up_T12.stl','endplate_down_T12.stl');
% 
% 
% [Q,Orig]=BCS_Spine('Body_Cervical_C1',VC1,DC1,VC1,VL5,'','endplate_down_C1.stl');
% [Q,Orig]=BCS_Spine('Body_Cervical_C2',VC2,DC2,VC1,VL5,'endplate_up_C2.stl','endplate_down_C2.stl');
% [Q,Orig]=BCS_Spine('Body_Cervical_C3',VC3,DC3,VC1,VL5,'endplate_up_C3.stl','endplate_down_C3.stl');
% [Q,Orig]=BCS_Spine('Body_Cervical_C4',VC4,DC4,VC1,VL5,'endplate_up_C4.stl','endplate_down_C4.stl');
% [Q,Orig]=BCS_Spine('Body_Cervical_C5',VC5,DC5,VC1,VL5,'endplate_up_C5.stl','endplate_down_C5.stl');
% [Q,Orig]=BCS_Spine('Body_Cervical_C6',VC6,DC6,VC1,VL5,'endplate_up_C6.stl','endplate_down_C6.stl');
% [Q,Orig]=BCS_Spine('Body_Cervical_C7',VC7,DC7,VC1,VL5,'endplate_up_C7.stl','endplate_down_C7.stl');
   
   

hold on; visu_axe(Q1,Orig1,200,'r');
hold on; visu_axe(Q2,Orig2,200,'r');
hold on; visu_axe(Q3,Orig3,200,'r');
hold on; visu_axe(Q4,Orig4,200,'r');
hold on; visu_axe(Q5,Orig5,200,'r');


%---local coordinates of bones meshes
ListOfBones=Spine.Bones;
for i=1:length(ListOfBones)
    v=Spine.Patch(i).vertices;
    f=Spine.Patch(i).faces;
    for j=1:size(v,1)
        v1=v(j,:)-Orig1;
        v(j,:)=v1*Q1;
    end
    Segment.Patch(i).vertices=v;
    Segment.Patch(i).faces=f;
end

%---local coordinates of joint centers
% v1=Center_Vertebra_L5-Orig; Center_Vertebra_L5=v1*Q;
% v1=Center_Vertebra_L1-Orig; Center_Vertebra_L1=v1*Q;
% 
% Segment.JointCenterProximal=[Orig 1];
% Segment.JointCenterDistal=[Center_Vertebra_L1, 1];
% Segment.RamsisPointProximal='GLK';
% Segment.RamsisPointDistal='GBL';
% Segment.Toisb=[Q Orig'; 0,0,0,1];

end