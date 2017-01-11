function [fv,normals]=loadstl(file);
% function fv=loadstl(file);
%
% Chargement de volumes en format stl

%   Adrien Chameroy, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%   Historique des revisions majeures:
%     Rev 1.0 16/11/2005 : creation

%lecture du fichier
% wait = waitbar(0,'Reading Data','name','Loading File');
cellCsv = textread(file,'%s','delimiter','\n','whitespace',''); % pour avoir le nombre de ligne
str=repmat(' ',length(cellCsv),100);
fid = fopen(file, 'r');
if fid==-1 error(['Error while opening file ', file, ' for reading.']); end
il=1;
while 1,
  strtmp = fgetl(fid);
  if ~ischar(strtmp), break, end
  str(il,1:length(strtmp))=strtmp; il=il+1;
end,
fclose(fid);
% try, waitbar(2/8,wait); end,
str=deblank(str);
coma=findstr(str(:)',','); str(coma)='.';

% supression des lignes avec des solid et des loop
str=deletestr(str,'solid'); %try, waitbar(3/8,wait); end,
str=deletestr(str,'loop'); %try, waitbar(5/8,wait); end,

strtmp=str';
ikw=findstr(strtmp(:)','facet normal');
jkw=(ikw-mod(ikw,size(str,2)))/size(str,2)+1;
strtmp=str(jkw,:)';
iv=findstr(strtmp(:)','facet normal'); iv=[iv iv+1 iv+2 iv+3 iv+4 iv+5 iv+6 iv+7 iv+8 iv+9 iv+10 iv+11 iv+12]; strtmp(iv)='';
normals=str2num(strtmp); normals=reshape(normals,3,[])';

% supression des lignes avec des facet
str=deletestr(str,'facet'); %try, waitbar(4/8,wait); end,

% on efface les vertex
str=str';
iv=findstr(str(:)','vertex'); iv=[iv iv+1 iv+2 iv+3 iv+4 iv+5 iv+6]; str(iv)='';
%try, waitbar(6/8,wait); end,

vertices=str2num(str); vertices=reshape(vertices,3,[])';
faces=1:length(vertices); faces=reshape(faces,3,[])';
%try, waitbar(7/8,wait); end,

% faces=faces(1:333,:); vertices=vertices(1:999,:);
fv=struct('faces',faces,'vertices',vertices);
fv=reducepatch(fv,1);
% [fv.faces,fv.vertices]=checkStlPositionPatch(fv.faces,fv.vertices);
% fv=checkorientationpatch(fv.faces,fv.vertices,1);
%try, waitbar(8/8,wait); end,
%try, delete(wait); end,
return,

function str=deletestr(str,kword);
strtmp=str';
ikw=findstr(strtmp(:)',kword);
jkw=(ikw-mod(ikw,size(str,2)))/size(str,2)+1;
str(jkw,:)=[];

return,

function [faces,vertices]=checkStlPositionPatch(faces,vertices);
% fonction optimisée mais pas autant que reducepatch

dmini2=0.5^2;

%wait = waitbar(0,'Effacement des points utilisés plusieurs fois','name','Nettoyage du patch');

faces=faces';
%tous les points identiques sont mis ensemble (on ne les utilise plus)
ipt=1; delpts=[];
while ipt<size(vertices,1),
  %try, waitbar(ipt/2/(size(vertices,1)-1),wait); end,
  % distance entre le point en cours et tous les autres (n+1)
  d2xyz=...
    [vertices(ipt+1:end,1)-vertices(ipt,1) vertices(ipt+1:end,2)-vertices(ipt,2) vertices(ipt+1:end,3)-vertices(ipt,3)];
  d2=d2xyz(:,1).^2+d2xyz(:,2).^2+d2xyz(:,3).^2;
  
  isamept=find(d2<dmini2);
  if ~isempty(isamept),
    faces(ipt)=isamept(end) + ipt;
    delpts(end+1)=ipt;
  end,
  ipt=ipt+1;
end, %ipt
faces=faces';

for jpt=1:length(delpts),
  %try, waitbar(1/2+jpt/2/length(delpts),wait); end,
  ipt=delpts(jpt)-jpt+1;
  vertices(ipt,:)=[];
  jface=find(faces>ipt);
  faces(jface)=faces(jface)-1;
end, %ipt

% si des faces pointent vers les memes pt, on les supprime
faces(find(faces(:,1)==faces(:,2)))=[];
faces(find(faces(:,1)==faces(:,3)))=[];
faces(find(faces(:,2)==faces(:,3)))=[];

% fv=reducepath(struct('faces',faces,'vertices',vertices'),1);

%try, delete(wait); end,
return,
