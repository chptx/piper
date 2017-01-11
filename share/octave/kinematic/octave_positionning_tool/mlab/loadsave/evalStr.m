function Out = evalStr(str,In,OutIn,NotFirst);

% function Out = evalStr(str,In,OutIn);
%
% Permet de remplacer le 'eval' pour l'evaluation d'un string
%evalStr exécute une string contenant une expression simple (utilisant +,-,*,/ et les fonctions à une variable)
%c=evalStr( '(a+b)/2' , struct('a',10,'b',12) ) renvoie c=11
% d=evalStr( 'c=(a+b)/2' , struct('a',10,'b',12)) renvoie d =           c: 11
% et si d=       f1: [10 11 12]      f2: 'Coucou'     f3: 19,
% d=evalStr('c=(a+b)/2',struct('a',10,'b',12),d) renvoie d =           c: 11     f1: [10 11 12]    f2: 'Coucou'     f3: 19 

%   Adrien Chameroy, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dépendances externes:
%   Historique des revisions majeures:
%     Rev 1.0 03/10/2005 : creation
OutIn='';
if nargin<2,In=struct('varLocInevalStr',0); end,
In.pi=3.1416; In.Inf=Inf; In.NaN=NaN;
if nargin>2 & ~isempty(OutIn),    Out=OutIn; 
else, Out=NaN; end,

global Indent;
if nargin<4,
    clear global Indent;    global Indent;    Indent=0;
end,

if isempty(str), Out=0; return, end,

str=delblanks(str);
if strcmp(str(end),';'), str(end)=''; end,
infOrEq=findstr(str,'<='); str(infOrEq)='$'; str(infOrEq+1)='';
supOrEq=findstr(str,'>='); str(supOrEq)='£'; str(supOrEq+1)='';
notEq=findstr(str,'~='); str(notEq)='#'; str(notEq+1)='';
eqEq=findstr(str,'=='); str(eqEq)='¤'; str(eqEq+1)='';

% On traite les égalités
[Out,flagMod]=treatEqualities(str,In,Out);
if flagMod, return, end,

% On traite les parenthèses
[Out,flagMod]=treatParenthesis(str,In,Out);
if flagMod, return, end,

% On évalue les [
[Out,flagMod]=treatSquareBraquets(str,In,Out);
if flagMod, return, end,

% On évalue les ,
[Out,flagMod]=treatComma(str,In,Out);
if flagMod, return, end,

% On évalue les ;
[Out,flagMod]=treatSemiColon(str,In,Out);
if flagMod, return, end,

% On évalue les :
[Out,flagMod]=treatColon(str,In,Out);
if flagMod, return, end,

% On évalue les '
[Out,flagMod]=treatApostrophe(str,In,Out);
if flagMod, return, end,

% On évalue les +
[Out,flagMod]=treatPlus(str,In,Out);
if flagMod, return, end,


% On évalue les -
[Out,flagMod]=treatMinus(str,In,Out);
if flagMod, return, end,

% On évalue les *
[Out,flagMod]=treatTimes(str,In,Out);
if flagMod, return, end,

% On évalue les /
[Out,flagMod]=treatOutOf(str,In,Out);
if flagMod, return, end,

% On évalue les .^
[Out,flagMod]=treatPointPowerOf(str,In,Out);
if flagMod, return, end,

% On évalue les ^
[Out,flagMod]=treatPowerOf(str,In,Out);
if flagMod, return, end,

% On évalue les >
[Out,flagMod]=treatSuperior(str,In,Out);
if flagMod, return, end,

% On évalue les <
[Out,flagMod]=treatInferior(str,In,Out);
if flagMod, return, end,

% On évalue les >=
[Out,flagMod]=treatSuperiorOrEqual(str,In,Out);
if flagMod, return, end,

% On évalue les <=
[Out,flagMod]=treatInferiorOrEqual(str,In,Out);
if flagMod, return, end,

% On évalue les ~=
[Out,flagMod]=treatNotEqual(str,In,Out);
if flagMod, return, end,

% On évalue les ==
[Out,flagMod]=treatEqualEqual(str,In,Out);
if flagMod, return, end,

% On évalue les valeurs numériques
[Out,flagMod]=treatValues(str,In,Out);
if flagMod, return, end,

return,


%%%%%%%%%%%%%%%%%% delblanks %%%%%%%%%%%%%%%%%%
function str=delblanks(str)
% ote les blancs d'uune string
blanks = findstr(str,' ');
str(blanks)='';
return,

%%%%%%%%%%%%%%%%%% treatEqualities %%%%%%%%%%%%
function [Out,flagMod]=treatEqualities(str,In,Out);
flagMod=0;
sequal=findstr(str,'=');
if length(sequal)>1, 
    error(['Syntax error: ' str]);
elseif ~isempty(sequal),
    sopen=findstr(str(1:sequal-1),'(');
    sclose=findstr(str(1:sequal-1),')');
    if length(sopen)>1|length(sclose)~=length(sopen)|sclose<sopen+2,
        error(['Syntax error: ' str]);
    elseif ~isempty(sopen),
        index=evalStr(str(sopen+1:sclose-1),In,'',1);
    else,
        sopen=sequal;
        index=[];
    end,
    
    spoint=findstr(str(1:sopen-1),'.');
    spoint=[0 spoint sopen];
    for iPoint = 2:length(spoint),
        field{iPoint-1} = str(spoint(iPoint-1)+1:spoint(iPoint)-1);
    end,
    switch length(field),
        case 1,
            if isnumeric(index) & ~isempty(index),
                Out.(field{1})(index)=evalStr(str(sequal+1:end),In,'',1);
            else,
                switch length(index),
                    case 0,
                        Out.(field{1})=evalStr(str(sequal+1:end),In,'',1);
                    case 1,
                        Out.(field{1})(index)=evalStr(str(sequal+1:end),In,'',1);
                    case 2,
                        Out.(field{1})(index{1},index{2})=evalStr(str(sequal+1:end),In,'',1);
                    otherwise,
                        error(['Trop de dimensions : ' str(1:sequal-1)]);
                end,
            end,
        case 2,
            if isnumeric(index) & ~isempty(index),
                Out.(field{1}).(field{2})(index)=evalStr(str(sequal+1:end),In,'',1);
            else,
                switch length(index),
                    case 0,
                        Out.(field{1}).(field{2})=evalStr(str(sequal+1:end),In,'',1);
                    case 1,
                        Out.(field{1}).(field{2})(index)=evalStr(str(sequal+1:end),In,'',1);
                    case 2,
                        Out.(field{1}).(field{2})(index{1},index{2})=evalStr(str(sequal+1:end),In,'',1);
                    otherwise,
                        error(['Trop de dimensions : ' str(1:sequal-1)]);
                end,
            end,
        case 3,
            if isnumeric(index) & ~isempty(index),
                Out.(field{1})(index)=evalStr(str(sequal+1:end),In,'',1);
            else,
                switch length(index),
                    case 0,
                        Out.(field{1}).(field{2}).(field{3})=evalStr(str(sequal+1:end),In,'',1);
                    case 1,
                        Out.(field{1}).(field{2}).(field{3})(index)=evalStr(str(sequal+1:end),In,'',1);
                    case 2,
                        Out.(field{1}).(field{2}).(field{3})(index{1},index{2})=evalStr(str(sequal+1:end),In,'',1);
                    otherwise,
                        error(['Trop de dimensions : ' str(1:sequal-1)]);
                end,
            end,
        otherwise,
            error(['Champ trop profond : ' str(1:sequal-1)]);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%% treatParenthesis %%%%%%%%%%%%%%%
function [Out,flagMod]=treatParenthesis(str,In,Out);
global Indent;
flagMod=0;
popen=findstr(str,'(');
pclose=findstr(str,')');
if ~isequal(length(popen),length(pclose)),
    error(['Syntax error : ' str]);
elseif ~isempty(popen),
    % On part de la dernière ouvrante
    lopen = popen(end);
    % On rechreche la première fermante après lopen
    fclose=min(pclose(find(pclose>lopen)));
    if isempty(fclose), error(['Syntax error : ' str]); end,
    % On évalue ce qu'il y a dans les parenthèses (en partant de la
    % dernière ouvrante)
    inParenthesis = evalStr(str(lopen+1:fclose-1),In,'',1);
    if lopen>1,
        switch str(lopen-1),
            case {'+','-','*','/','(',')','=',',',';','['},
                Indent = Indent+1;
                In.(['varLocInevalStr_' num2str(Indent)])=inParenthesis;
                Out = evalStr([str(1:lopen-1) 'varLocInevalStr_' num2str(Indent) str(fclose+1:end)],In,'',1);
            otherwise,
                % On évalue les fonctions
                isymb=[...findstr(str(1:lopen-1),'.'),...
                        findstr(str(1:lopen-1),'('),...
                        findstr(str(1:lopen-1),')'),....
                        findstr(str(1:lopen-1),'['),...
                        findstr(str(1:lopen-1),']'),...
                        findstr(str(1:lopen-1),','),...
                        findstr(str(1:lopen-1),';'),...
                        findstr(str(1:lopen-1),'='),...
                        findstr(str(1:lopen-1),'+'),...
                        findstr(str(1:lopen-1),'-'),...
                        findstr(str(1:lopen-1),'*'),...
                        findstr(str(1:lopen-1),'/')];
                lastsymb=max(isymb);
                if isempty(lastsymb),
                    if isnumeric(inParenthesis)|islogical(inParenthesis),
                        try,
                            res = feval(str(1:lopen-1),inParenthesis);
                        catch,
                            res1 = evalStr(str(1:lopen-1),In,'',1);
                            res = res1(inParenthesis);
                        end,
                    else,
                        switch length(inParenthesis),
                            case 1,
                                try,
                                    res = feval(str(1:lopen-1),inParenthesis);
                                catch,
                                    res1 = evalStr(str(1:lopen-1),In,'',1);
                                    res = res1(inParenthesis);
                                end,
                            case 2,
                                try,
                                    res = feval(str(1:lopen-1),inParenthesis{1},inParenthesis{2});
                                catch,
                                    res1 = evalStr(str(1:lopen-1),In,'',1);
                                    res = res1(inParenthesis{1},inParenthesis{2});
                                end,
                            case 3,
                                try,
                                    res = feval(str(1:lopen-1),inParenthesis{1},inParenthesis{2},inParenthesis{3});
                                catch,
                                    res1 = evalStr(str(1:lopen-1),In,'',1);
                                    res = res1(inParenthesis{1},inParenthesis{2},inParenthesis{3});
                                end,
                        end,
                    end,
                    Indent=Indent+1;
                    In.(['varLocInevalStr_' num2str(Indent)])=res;
                    Out = evalStr(['varLocInevalStr_' num2str(Indent) str(fclose+1:end)],In,'',1);
                else,
                    if isnumeric(inParenthesis)|islogical(inParenthesis),
                        try,
                            res = feval(str(lastsymb+1:lopen-1),inParenthesis);
                        catch,
                            res1 = evalStr(str(lastsymb+1:lopen-1),In,'',1);
                            res = res1(inParenthesis);
                        end,
                    else,
                        switch length(inParenthesis),
                            case 1,
                                try,
                                    res = feval(str(lastsymb+1:lopen-1),inParenthesis);
                                catch,
                                    res1 = evalStr(str(lastsymb+1:lopen-1),In,'',1);
                                    res = res1(inParenthesis);
                                end,
                            case 2,
                                try,
                                    res = feval(str(lastsymb+1:lopen-1),inParenthesis{1},inParenthesis{2});
                                catch,
                                    res1 = evalStr(str(lastsymb+1:lopen-1),In,'',1);
                                    res = res1(inParenthesis{1},inParenthesis{2});
                                end,
                            case 3,
                                try,
                                    res = feval(str(lastsymb+1:lopen-1),inParenthesis{1},inParenthesis{2},inParenthesis{3});
                                catch,
                                    res1 = evalStr(str(lastsymb+1:lopen-1),In,'',1);
                                    res = res1(inParenthesis{1},inParenthesis{2},inParenthesis{3});
                                end,
                        end,
                    end,
                    Indent=Indent+1;
                    In.(['varLocInevalStr_' num2str(Indent)])=res;
                    Out = evalStr([str(1:lastsymb) 'varLocInevalStr_' num2str(Indent) str(fclose+1:end)],In,'',1);
                end,
        end,
    else,
        Indent=Indent+1;
        In.(['varLocInevalStr_' num2str(Indent)])=inParenthesis;
        Out = evalStr(['varLocInevalStr_' num2str(Indent) str(fclose+1:end)],In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%% treatSquareBraquets %%%%%%%%%%%%%%%
function [Out,flagMod]=treatSquareBraquets(str,In,Out);
global Indent;
flagMod=0;
copen=findstr(str,'[');
cclose=findstr(str,']');
if ~isequal(length(copen),length(cclose)),
    error(['Syntax error : ' str]);
elseif ~isempty(copen),
    % On part du dernier ouvrant
    lcopen = copen(end);
    % On rechreche le premier fermant après lcopen
    fcclose=min(cclose(find(cclose>lcopen)));
    if isempty(fcclose), error(['Syntax error : ' str]); end,
    % On évalue ce qu'il y a dans les crochets (en partant du
    % dernier ouvrant)
    inSquareBraquets = evalStr(str(lcopen+1:fcclose-1),In,'',1);
    Indent=Indent+1;
    if ~isempty(findstr(str(lcopen+1:fcclose-1),',')),
        for iComma = 1:length(inSquareBraquets),
            In.(['varLocInevalStr_' num2str(Indent)])(:,iComma)=inSquareBraquets{iComma};
        end,
    elseif ~isempty(findstr(str(lcopen+1:fcclose-1),';')),
        for iSemiColon = 1:length(inSquareBraquets),
            In.(['varLocInevalStr_' num2str(Indent)])(iSemiColon,:)=inSquareBraquets{iSemiColon};
        end,
    else,
        In.(['varLocInevalStr_' num2str(Indent)])=inSquareBraquets;
    end,
    if lcopen>1,
        Out = evalStr([str(1:lcopen-1) 'varLocInevalStr_' num2str(Indent) str(fcclose+1:end)],In,'',1);
    else,
        Out = evalStr(['varLocInevalStr_' num2str(Indent) str(fcclose+1:end)],In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%% treatComma %%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatComma(str,In,Out);
flagMod=0;
svirgule=findstr(str,',');
if ~isempty(svirgule),
    % On réinitianilise
    if isnan(Out), Out={}; end,
    svirgule = [0 svirgule length(str)+1];
    for ivirgule = 2:length(svirgule),
        Out{ivirgule-1} = evalStr(str(svirgule(ivirgule-1)+1:svirgule(ivirgule)-1),In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%% treatSemiColon %%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatSemiColon(str,In,Out);
flagMod=0;
ssemicolon=findstr(str,';');
if ~isempty(ssemicolon),
    % On réinitianilise
    if isnan(Out), Out={}; end,
    ssemicolon = [0 ssemicolon length(str)+1];
    for isemicolon = 2:length(ssemicolon),
        Out{isemicolon-1} = evalStr(str(ssemicolon(isemicolon-1)+1:ssemicolon(isemicolon)-1),In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%% treatColon %%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatColon(str,In,Out);
flagMod=0;
sdeuxpoints=findstr(str,':');
if ~isempty(sdeuxpoints),
    % On réinitianilise
    if isnan(Out), Out=[]; end,
    sdeuxpoints = [0 sdeuxpoints length(str)+1];
    switch length(sdeuxpoints),
        case 3,
            Out = evalStr(str(sdeuxpoints(1)+1:sdeuxpoints(2)-1),In,'',1)...
                :evalStr(str(sdeuxpoints(2)+1:sdeuxpoints(3)-1),In,'',1);
        case 4,
            Out = evalStr(str(sdeuxpoints(1)+1:sdeuxpoints(2)-1),In,'',1)...
                :evalStr(str(sdeuxpoints(2)+1:sdeuxpoints(3)-1),In,'',1)...
                :evalStr(str(sdeuxpoints(3)+1:sdeuxpoints(4)-1),In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%% treatApostrophe %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatApostrophe(str,In,Out);
global Indent;
flagMod=0;
pclose=findstr(str,'''');
if isempty(pclose), return, end,
while ~isempty(pclose),
  pclose=pclose(1);
  popen=pclose-1;
  while popen>0 && ~isfield(In,str(popen:pclose-1)),
    popen=popen-1;
  end,
  if popen<1, error(['Problème de transposition : Champ ' str(1:pclose) ' non reconnu']); end,
  Indent=Indent+1;
  In.(['varLocInevalStr_' num2str(Indent)])=In.(str(popen:pclose-1))';
  if popen>1, pre=str(1:popen-1); else, pre=''; end,
  if pclose<length(str), post=str(pclose+1:end); else, post=''; end,
  str=[pre 'varLocInevalStr_' num2str(Indent) post];
  pclose=findstr(str,'''');
end,
Out=evalStr(str,In,Out,1);
flagMod=1;
return,

%%%%%%%%%%%%%%%% treatPlus %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatPlus(str,In,Out);
flagMod=0;
splus=findstr(str,'+');
if ~isempty(splus),
    % On réinitianilise
    if isnan(Out), Out = 0; end,
    splus = [0 splus length(str)+1];
    for iPlus = 2:length(splus),
        Out = Out + evalStr(str(splus(iPlus-1)+1:splus(iPlus)-1),In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatMinus %%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatMinus(str,In,Out);
flagMod=0;
smoins=findstr(str,'-');
if ~isempty(smoins),
    if smoins==1,
        Out = -evalStr(str(2:end),In,'',1);
        flagMod=1;
        return,
    end,
    if smoins(1)==1,
        Out = -evalStr(str(2:smoins(2)-1),In,'',1);
        smoins(1)=[];
    end,
    for iMoins=1:length(smoins),
        switch str(smoins(iMoins)-1),
            case {'-','*','/','.','>','<','£','$','¤','#'},
                smoins(iMoins)=NaN;
        end,
    end,
    smoins=smoins(find(~isnan(smoins)));
    if ~isempty(smoins),
        smoins = [smoins length(str)+1];
        Out = evalStr(str(1:smoins(1)-1),In,'',1);
        for iMoins=2:length(smoins),
            Out = Out - evalStr(str(smoins(iMoins-1)+1:smoins(iMoins)-1),In,'',1);
        end,
        flagMod=1;
        return,
    end,
end,
return,

%%%%%%%%%%%%%%%%%%%%%% treatTimes %%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatTimes(str,In,Out);
flagMod=0;
sfois=findstr(str,'*');
if ~isempty(sfois),
    % On réinitianilise
    if isnan(Out), Out = 1; end,
    sfois = [0 sfois length(str)+1];
    for iFois = 2:length(sfois),
        Out = Out * evalStr(str(sfois(iFois-1)+1:sfois(iFois)-1),In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatOutOf %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatOutOf(str,In,Out);
flagMod=0;
ssur=findstr(str,'/');
if ~isempty(ssur),
    ssur = [ssur length(str)+1];
    Out = evalStr(str(1:ssur(1)-1),In,'',1);
    for iSur = 2:length(ssur),
        Out = Out / evalStr(str(ssur(iSur-1)+1:ssur(iSur)-1),In,'',1);
    end,
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatPointPowerOf %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatPointPowerOf(str,In,Out);
flagMod=0;
spointpuiss=findstr(str,'.^');
if ~isempty(spointpuiss),
    Out = evalStr(str(1:spointpuiss-1),In,'',1).^evalStr(str(spointpuiss+2:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatPowerOf %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatPowerOf(str,In,Out);
flagMod=0;
spuiss=findstr(str,'^');
if ~isempty(spuiss),
    Out = evalStr(str(1:spuiss-1),In,'',1).^evalStr(str(spuiss+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatSuperior %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatSuperior(str,In,Out);
flagMod=0;
ssup=findstr(str,'>');
if ~isempty(ssup),
    Out = evalStr(str(1:ssup-1),In,'',1)>evalStr(str(ssup+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatInferior %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatInferior(str,In,Out);
flagMod=0;
sinf=findstr(str,'<');
if ~isempty(sinf),
    Out = evalStr(str(1:sinf-1),In,'',1)<evalStr(str(sinf+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatSuperiorOrEqual %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatSuperiorOrEqual(str,In,Out);
flagMod=0;
ssup=findstr(str,'£');
if ~isempty(ssup),
    Out = evalStr(str(1:ssup-1),In,'',1)>=evalStr(str(ssup+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatInferiorOrEqual %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatInferiorOrEqual(str,In,Out);
flagMod=0;
sinf=findstr(str,'$');
if ~isempty(sinf),
    Out = evalStr(str(1:sinf-1),In,'',1)<=evalStr(str(sinf+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatNotEqual %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatNotEqual(str,In,Out);
flagMod=0;
ssup=findstr(str,'#');
if ~isempty(ssup),
    Out = evalStr(str(1:ssup-1),In,'',1)~=evalStr(str(ssup+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatEqualEqual %%%%%%%%%%%%%%%%%%%%%%%%
function [Out,flagMod]=treatEqualEqual(str,In,Out);
flagMod=0;
sinf=findstr(str,'¤');
if ~isempty(sinf),
    Out = evalStr(str(1:sinf-1),In,'',1)==evalStr(str(sinf+1:end),In,'',1);
    flagMod=1;
    return,
end,
return,

%%%%%%%%%%%%%%%%%%%%%%% treatValues %%%%%%%%%%%%%%%%
function [Out,flagMod]=treatValues(str,In,Out);
flagMod=0;
flagTest=isNumericString(str);
if flagTest,
    Out=sscanf(str,'%f');
else,
    % On évalue les .
    spoint=findstr(str,'.');
    if ~isempty(spoint),
        spoint = [0 spoint length(str)+1];
        for iPoint = 2:length(spoint),
            field{iPoint-1}=str(spoint(iPoint-1)+1:spoint(iPoint)-1);
        end,
        switch length(field),
            case 1,
                Out=In.(field{1});
            case 2,
                Out=In.(field{1}).(field{2});
            case 3,
                Out=In.(field{1}).(field{2}).(field{3});
            case 4,
                Out=In.(field{1}).(field{2}).(field{3}).(field{4});
            otherwise,
                error(['Champ trop profond : ' str]);
        end,
    else,
        Out = In.(str);
    end,
    flagMod=1;
    return,
end,
return,

function flagTest=isNumericString(chain);
%checks that the string is only composed of
% 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, ., e, -, + and whitespace

str=chain;

lst=[find(str==' ') ...
		find(str=='1') ...
		find(str=='2') ...
		find(str=='3') ...
		find(str=='4') ...
		find(str=='5') ...
		find(str=='6') ...
		find(str=='7') ...
		find(str=='8') ...
		find(str=='9') ...
		find(str=='0') ...
		find(str=='.') ...
		find(str=='e') ...
		find(str=='-') ...
		find(str=='+')];
if isequal(length(str),length(lst)) flagTest=1;
else flagTest=0;
end
return,