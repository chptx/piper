function outputCell=loadTxt(nomFich,Header,delim,succ),
%   Lit en format ASCII-csv une cell contenant des chaines
%   ex: cellFich=loadTxt('nomFich.txt')
%       =>cellFich={'couleur' 'bleue'; 'race' 'schtroumpf'}

%   Frédéric RENARD, Altran pour Renault, 10/06/2004
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Historique des revisions majeures:
%       10/06/2004 : creation
%       18/03/2005 : possibilité de définir un entete
%       28/09/2005 : possibilité de définir le délimiteur + plusieurs
%       delimiteurs a cote sont interpretes comme un seul

if nargin<2, Header=0; end
if nargin<3, delim=','; end
if nargin<4, succ=1; end

cellCsv = textread(nomFich,'%s','delimiter','\n','whitespace','','headerlines',Header);

nL=length(cellCsv);
% nC=length(findstr(cellCsv{1},delim));
% outputCell=cell(nL,nC);
for iL=1:nL,
  if isempty(cellCsv{iL}), continue, end,
    ligne=cellCsv{iL};
    if isstr(delim), indC=findstr(ligne,delim);
    else,
      indC=[];
      for id=1:length(delim),
        indC=[indC findstr(ligne,delim{id})];
      end,
      indC=unique(indC);
    end,
    
		if succ, % traite eventuelement les separateurs successifs
			iC=2;
			while iC<=length(indC),
				if indC(iC)==indC(iC-1)+1,
					ligne(indC(iC))=[];
					indC(iC)=[]; indC(iC:end)=indC(iC:end)-1;
				else, iC=iC+1;
				end,
			end,
		end,
    
    %if indC(end)~=length(ligne),
			indC(end+1)=length(ligne)+1;% end,
    %if indC(1)==1, indC(1)=[]; indC=indC-1; ligne(1)=[]; end,
    
    if iL==1, nC=length(indC); end, %outputCell=cell(nL,nC); end,
    
    iDeb=1;
    for iC=1:length(indC),
        outputCell{iL,iC}=ligne(iDeb:indC(iC)-1);
        iDeb=indC(iC)+1;
    end,
end,
return,
