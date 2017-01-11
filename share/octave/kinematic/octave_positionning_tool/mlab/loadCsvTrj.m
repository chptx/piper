function Trj=loadCsvTrj(nf);
% Trj=loadCsvTrj(nf);
% 
% lecture d'un fichier csv

%   Gilles Monnier, INRETS, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%       loadTxt
%   Historique des revisions majeures:
%     Rev 1.0 18/01/2005 : creation

if ~isempty(findstr(lower(nf),'anthropometry')), Trj=[]; return, end,
%[cellFich]=loadTxt(nf,2,',',0,2);
[cellFich]=loadTxt(nf,2,',',0);
%[cellFich]=loadTxt(nf)

M = csvread(nf,4,0);

if isempty(cellFich{2,end}), cellFich=cellFich(:,1:end-1); end,

Ch1='Ini';
for iM=2:size(cellFich,2),
  if ~isempty(cellFich{1,iM}),
    Ch1=cellFich{1,iM};
  end,
  Ch2=cellFich{2,iM};
  
  Ch1(findstr(Ch1,'-'))='';
  id2p=findstr(Ch1,':');
  if ~isempty(id2p), Ch1=Ch1(id2p+1:end); end,
  
  Trj.(lower(Ch1)).(lower(Ch2))=M(:,iM)
  
end,
Trj.nFrames=length(Trj.(lower(Ch1)).(lower(Ch2)));

return,
