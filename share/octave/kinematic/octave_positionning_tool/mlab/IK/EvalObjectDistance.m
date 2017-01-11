function [D,TolObj]=EvalObjectDistance(model,dim,posture,IK,iPr)
% evalue la distance d'une partie du corps à un object (définie dans IK)


%   Gilles Monnier, Altran pour Renault
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendances externes:
%   Historique des revisions majeures:
%       Rev_1.0_10/06/2005 : creation

TolObj=[]; D=[];
Opt=struct('Quick',0);
if isfield(IK.Priority,'ObjectRelation'),
  
  for iObjR=1:length(IK.Priority(iPr).ObjectRelation),
    ObjRel=IK.Priority(iPr).ObjectRelation(iObjR);
    FVObject=plotObject(ObjRel.Object,IK.Priority(iPr).Geometry);
    if ~isempty(find(isnan(FVObject.vertices))), continue, end,
    repini=reconst_mvt(model,dim,posture);
    RecSkin=reconstSkin(model,repini,posture,dim,dim.bodSkin,dim.NextPrev,ObjRel.ElementList,Opt);
    XYZ=addPoints(RecSkin);
    [triFr,XYZ]=checkPositionPatch(ObjRel.BodyFaces,XYZ,0.5,0);
    %triFr=ObjRel.BodyFaces;
    FVBody=struct('faces',triFr,'vertices',XYZ);
    if size(FVBody.faces,2)==2, FVBody=increaseMultiLinePatch(FVBody,40); end,
    
    [Dtmp,Pt1,Pt2]=Patch2Patch(FVObject,FVBody);
%     
%     if isfield(ObjRel,'Direction') | isempty(ObjRel.Direction),
%       Dtmp=ObjRel.Direction(:)*Dtmp;
%     end,
%     
%     % cas ou il y a une relation zero de point a point
    if (isequal(ObjRel.Relation,'EqualTo') || isequal(ObjRel.Relation,'eq')) && ...
        ObjRel.Distance==0 && length(ObjRel.ElementList)==1 && ...
        isequal(lower(ObjRel.Object.Type),'point'),
      D=[D ; Pt2-Pt1];
      jObjR=[length(D)-2:length(D)];
    else,
      D=[D ; Dtmp];
      jObjR=[length(D)-length(Dtmp)+1:length(D)];
    end,
    
    switch lower(ObjRel.Relation),
      case {'equalto' , 'eq'},
      case {'greaterthan' , 'gt'},
        if D(jObjR)>ObjRel.Distance, D(jObjR)=ObjRel.Distance; end,
      case {'lowerthan' , 'lessthan' , 'lt'},
        if D(jObjR)<ObjRel.Distance, D(jObjR)=ObjRel.Distance; end,
      otherwise, error(['Unknown Relation: ' ObjRel.Relation]);
    end,
    
    TolObj(jObjR,1)=ObjRel.TolError;
  end, %iObjR
end,

return,
