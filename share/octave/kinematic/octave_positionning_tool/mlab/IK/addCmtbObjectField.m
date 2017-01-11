function Cmtb=addCmtbObjectField(model,Cmtb,Geometry,FichExp)
% function Cmtb=addCmtbObjectField(model,Cmtb,Geometry,FichExp)
% 
% ajoute les objets correspondant dans les champs ObjectRelation
% 

%   Gilles Monnier, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dependance externes:
%   Historique des revisions majeures:
%       v1.0 : 10/06/2005 : creation


ExistObj=0;
if isfield(Geometry,'Objects'),
    Objects=Geometry.Objects;
else,
    Objects=[];
end,
In=Geometry; In.Geometry=Geometry;

for ich=1:length(Cmtb.InverseKinematics),
  IK=Cmtb.InverseKinematics(ich);
  
  for ipr=1:length(IK.Priority),
    Pr=IK.Priority(ipr);
    if ~isfield(Pr,'ObjectRelation'), continue, end,
    Cmtb.InverseKinematics(ich).Priority(ipr).Geometry=Geometry;
    if ExistObj==0,
      % fprintf(1,'ajout au tableau de commande des objets géométriques éventuels\n');
      if isstr(FichExp),
        fprintf(1,'Lecture du fichier sujet\n');% disp(FichExp);
        dim=load_dim(model,FichExp);
        ExistObj=1;
      else, dim=FichExp; ExistObj=1;
      end,
    end,
    
    delObjrel=[];
    for iobj=1:length(Pr.ObjectRelation),
      ObjRel=Pr.ObjectRelation(iobj);
      
      ObName=ObjRel.ObjectName;
      if ~isempty(Objects),
          jobj=find(strcmp(ObName,{Objects.Name}'));
          if isempty(jobj),
              msgbox(['Undefined Object: ' ObName],'RPxSoft - Warning','warn')
              delObjrel(end+1)=iobj;
              continue,
              % warning(['Undefined Object: ' ObName]);
          end,
      else,
          msgbox(['Undefined Object: ' ObName],'RPxSoft - Warning','warn')
          delObjrel(end+1)=iobj;
          continue,
          % error(['Undefined Object: ' ObName]);
      end,
%       FVObject=plotObject(Objects(jobj),Geometry);
%       FVObject=RecursiveIncreasePatch(FVObject,100,0,1);
%       Objects(jobj).Points=struct('x',FVObject.vertices(:,1),'y',FVObject.vertices(:,2),'z',FVObject.vertices(:,3));
%       Objects(jobj).Faces=FVObject.faces;

      Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).Object=Objects(jobj);
      
      
      % identification du tri en fonction de ElementList et exp
      FlagBodOnly=0;
      try,
        triStruct=triRamsis(model,dim.bodSkin,dim.NextPrev); % spécifique à ramsis
      end,
      RefPost=zeroPosture(model);
      RefRep=reconst_mvt(model,dim,RefPost);
      [recSkin,FlagBodOnly]=...
        reconstSkin(model,RefRep,RefPost,dim,dim.bodSkin,dim.NextPrev,ObjRel.ElementList);
      
      if FlagBodOnly,
        [triB,DecB]=triStruct2tri(triStruct,dim.NextPrev,dim.bodSkin,ObjRel.ElementList,model); % tri des bodies
        triI=triInter(model,triStruct,dim.NextPrev,recSkin,ObjRel.ElementList,DecB,dim.bodSkin,dim); % tri entre les bodies
        tri=[triB ; triI];
        XYZ=addPoints(recSkin);
        tri=checkOrientationPatch(tri,XYZ);
      else,
        nRec=length(ObjRel.ElementList);
        if nRec==1, tri=1;
        else, tri=[[1:nRec-1]' [2:nRec]'];
        end,
      end,
      Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).BodyFaces=tri;
      
      
      % On vérifie si les distances, weight et TolError sont numériques
      D=Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).Distance;
      W=Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).Weight;
      T=Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).TolError;
      if isstr(D), D=evalStr(D,In); Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).Distance=D; end,
      if isstr(W), W=evalStr(W,In); Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).Weight=W; end,
      if isstr(T), T=evalStr(T,In); Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(iobj).TolError=T; end,
      
    end, %iobj
    Cmtb.InverseKinematics(ich).Priority(ipr).ObjectRelation(delObjrel)=[];
  end, %iPr
end, %ich
return,