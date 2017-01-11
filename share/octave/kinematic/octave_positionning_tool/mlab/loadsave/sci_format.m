function nb_formated = sci_format(nb,precision,opt,sep1,sep2)

% Adrien Chameroy, Altran pour Renault
% Fonction de formatage des nombres qui renvoit une chaine de caractère
% contenant le nombre au format "scientifique".
% Exemples :
% format_number(10)          = 1.000000e+01
% format_number(-5.284)      = -5.284000e+00
% format_number(52000)       = 5.200000e+04
% format_number(123456.7890) = 1.234567e+05
if nargin<4, sep1=' '; end,
if nargin<5, sep2=''; end,
if size(nb,1)>1,
  nb_formated='';
  for il =1:size(nb,1),
    nb_formated=[nb_formated sprintf('\n') sci_format(nb(il,:),precision,opt,sep1,sep2) sep2];
  end,
  nb_formated=nb_formated(2:end);
  return,
end,
if size(nb,2)>1,
  nb_formated='';
  for ic=1:size(nb,2),
    nb_formated=[nb_formated sep1 sci_format(nb(:,ic),precision,opt,sep1,sep2)];
  end,
  nb_formated=nb_formated(2:end);
  return,
end,
    
% La précision peut etre paramétré ici, sous le forme du nombre de digits, virgule comprise.
if nargin<2,
  precision=8;
else, precision=precision+2;
end,
% Tout nombre dont la partie entière contient un nombre de
% digit superieur à la précision renvera '#erreur'
if nargin<3, opt='e'; end,
%transformation du nombre en chaine
nb_formated = sprintf(['%0.' num2str(precision-2) opt],nb);

if isequal(opt,'e'),
  %verif faisabilité
  if abs(nb) >= 10^(precision-1),
    nb_formated = '#erreur';
    return;
  end,
  if nb>0,
    nb_formated = [' ' nb_formated];
  end,
  nb_formated(end-2)='';
end,

return;

