function Jp=pseudoInv(J,Tmax,W)
% Jp=pseudoInv(J,[Tmax],[W])
% 
% calcul la pseudo-inverse de J tenant compte des poids W
% si on est à proximité de singularité, on utilise un facteur
% d'amortissement (voir Maciejewski et Klein, Numerical filtering for the
% operation of robotic manipulators through kinematically singular
% configurations, Journal of Robotic Systems, Vol. 5 N°6, pp. 527-552, 1988

%   Gilles Monnier, INRETS
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendances externes
%				aucune
%   Historique des revisions majeures:
%       Rev 1.0 06/08/2004 : creation
%       Rev 1.1 11/03/2005 : modification, on n'utilise plus diag mais
%       find(S~=0)

thisfunction=mfilename;

nang=size(J,2); ncont=size(J,1);
if nargin<3, W=diag(ones(1,nang)); end
if nargin<2, Tmax=Inf; end

% if ncont>nang,
% 	error(['le nombre de contraintes appliquées à l''organe terminal'...
% 				 ' est supérieur au nombre de ddl impliqué dans le déplacement']);
% end,

if ~isequal(diag(diag(W)),W)
	warning(['la matrice W n''est pas diagonale']);
end,

%Jp=inv(W)*J'*inv(J*inv(W)*J');


if ~isequal(W,diag(ones(1,nang)))
	Wi=diag(ones(nang,1)./diag(W + 1e-3)); %e-3 pour cas ou W=0
	tmp=feval('pseudoInv',J*Wi,Tmax);
	Jp=Wi*tmp;
	
else
	[U,S,V] = svd(J);
  
  %%%%%
  if ncont>nang, tmp=zeros(size(S,2),1);
  else, tmp=zeros(size(S,1),1);
  end,
  S=S(find(S>S(1,1)*1e-3));
  Smin=min(S);
  if ~isempty(Smin),
    L=sqrt(max([0 (Smin/Tmax-Smin^2)]));
    
	  tmp(1:length(S))=S./(S.^2+L^2);
  end,
  %%%%%
  
%   if ncont>nang,
%     %Smin=S(nang,nang);
%     Smin=min(S(find(S~=0)));
%   else,
% 	  %Smin=S(ncont,ncont);
%     Smin=min(S(find(S~=0)));
%   end,
% 	
% 	L=sqrt(max([0 (Smin/Tmax-Smin^2)]));
% 	
% 	if ncont>1 & nang>1, tmp=diag(S)./(diag(S).^2+L^2);
% 	else, tmp=S(1)/(S(1)^2+L^2);
% 	end
	
  if ncont>nang,
	  Sp = [diag(tmp) zeros(nang,ncont-nang)];
	  Jp=V*Sp*U';
  else,
	  Sp = [diag(tmp) ; zeros(nang-ncont,ncont)];
	  Jp=V*Sp*U';
  end,
end

