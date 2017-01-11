function X=xml_parse(str,level)
%function X=xml_parse(str,[level])
%
% Parses XML string str and returns matlab variable/structure.
%
% INPUT 
%   str         xml string, possibly from file with function xml_load.m
%   level       Internal xml level. Should not be used by user.
%
% OUTPUT 
%   X        Matlab variable or structure 
%

%   Gilles Monnier, INRETS, 29/07/2004
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		D�pendance externe:
% 			Aucune
%   Historique des revisions majeures:
%       Rev 1.0 29/07/2004 : creation

if (nargin<1), error([mfilename, ' needs at least 1 input parameter.']); end
% default root level setting
if (nargin<2), level = 0; end

%Delete comments
popen=sort(findstr(str,'<!--'));
pclose=sort(findstr(str,'-->'));
if length(popen) ~= length(pclose) || any(pclose-popen < 0),
  error('XML parse error: Number of comments start and end tags does not match.');
end
for iComment=length(popen):-1:1,
    str(popen(iComment):pclose(iComment)+2) = '';
end,

% find xml string elements
pclose=sort([findstr(str,'</'),findstr(str,'/>'),findstr(str,'-->'),findstr(str,'?>')] );
popen=setdiff(findstr(str, '<'),pclose);

% check for correct number of start and end tags
if length(popen) ~= length(pclose) || any(pclose-popen < 0),
  error('XML parse error: Number of element start and end tags does not match.');
end

np = length(popen);
pidx = sortrows([popen' -ones(np,1);pclose' ones(np,1)]);
cumpidx=cumsum(pidx(:,2));
samelevel=find(cumpidx==0);

% loop through all elements identified (on level 0 only root)
X = struct([]); i=1; ielem=1;
while ielem<=size(samelevel,1)
	%%%%%%%%% on cherche NAME et content %%%%%%%%%%%%%%%%
  entrystart = pidx(i,1);
	i=samelevel(ielem); entryend = pidx(i,1);
  tmp = str(entrystart+1:entryend-1);
  
  namesep = min([findstr(tmp, ' '), findstr(tmp, '>')]);
	NAME=tmp;
	if ~isempty(namesep), NAME=tmp(1:namesep-1); end
  % special names to ignore entity declarations and processing instructions
	if (NAME(1)=='?' | NAME(1)=='!'), i=i+1; ielem=ielem+1; continue; end
   
  headsep = findstr(tmp, '>');
	content=''; %<name/>
	if ~isempty(headsep), content=tmp(headsep(1)+1:end); end
	
  %%%%%%%%%%%%%% definition de TYPE %%%%%%%%%%%%%%%%
  TYPE = 'char';
  if findstr(content, '<'), TYPE = 'parent'; end,
	
	%%%%%%%%%%%%% definition de IDX %%%%%%%%%%%%%%%%%%
  IDX=1;
	if strcmp(NAME, 'item'), IDX = length(X)+1; end,
  
  % switch board which decides how to convert contents according to TYPE %
  switch lower(TYPE)
    
    case {'char'}
      c  = charunsubst(content);
			if isNumericString(c),
        if ~isempty(findstr(c,'  ')), c=sscanf(c,'%f')';
        else,
          if isempty(findstr(c,'e'))
            if ~isempty(findstr(c,' ')),
              while c(1)==' ', c=c(2:end); end,
              while c(end)==' ', c=c(1:end-1); end,
%               c(findstr(c,'    '))='';
%               c(findstr(c,'   '))='';
%               c(findstr(c,'  '))='';
              c(findstr(c,' '))=',';
              while ~isempty(findstr(c,',,')),
                c(findstr(c,',,'))=',';
              end,
              c=['[' c ']'];
            end,
            if ~isempty(c),
              c=evalStr(c,'','');
              %c=evalStr(c);
            end,
          else,
            c=sscanf(c,'%f')';
          end,
        end,
      end,
			switch NAME
				case 'item'
					if isnumeric(c),
						if isempty(X), X=[]; end,
 						X=[X c];
					else,
						if isempty(X), X={}; end,
						X(IDX)={c};
					end
					
				otherwise
					X(IDX).(NAME)=c;
			end
      
    case {'parent'}
      c = xml_parse( content, level+1);
			switch NAME
				case 'item'
					if isempty(X), clear('X'); end,
          if iscell(c),
            X{IDX}=c;
%             X(IDX,:)=c;
          else,
            X(IDX,1)=c;
          end,
				otherwise
					if isfield(X,NAME)
						IDX=length(X)+1;
					end
					X(IDX,1).(NAME)=c;
			end
			
  end  
  
  clear c;  
  i = i+1; ielem=ielem+1;
end

if strcmp(NAME,'item') & ~iscell(X)
	try
		X=reshape(X,[],size(samelevel,1))';
	catch
		disp(lasterr)
	end
end

%pas besoin de la structure "socle"
if level==0,	X=X.(NAME); end

return


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
function V = charunsubst(V)
% re-substitutes functional characters
% e.g. from '&lt;' to '<'.

f = strfind(V, '&amp;');  % &&&&&&&&&&
for i=1:length(f)
  V = [V(1:f(i)-1), '&', V(f(i)+5:end)];
  f = f-4;
end
f = strfind(V, '&lt;');  % <<<<<<<<<<
for i=1:length(f)
  V = [V(1:f(i)-1), '<', V(f(i)+4:end)];
  f = f-3;
end
f = strfind(V, '&gt;');  % >>>>>>>>>>
for i=1:length(f)
  V = [V(1:f(i)-1), '>', V(f(i)+4:end)];
  f = f-3;
end
f = strfind(V, '&apos;');  % ''''''''''
for i=1:length(f)
  V = [V(1:f(i)-1), '''', V(f(i)+6:end)];
  f = f-5;
end
f = strfind(V, '&quot;');  % " " " " " "
for i=1:length(f)
  V = [V(1:f(i)-1), '"', V(f(i)+6:end)];
  f = f-5;
end
return

function flagTest=isNumericString(chain);
%checks that the string is only composed of
% 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, ., e, -, + and whitespace

str=chain;

lst=[findstr(str,' ') ...
		findstr(str,'1') ...
		findstr(str,'2') ...
		findstr(str,'3') ...
		findstr(str,'4') ...
		findstr(str,'5') ...
		findstr(str,'6') ...
		findstr(str,'7') ...
		findstr(str,'8') ...
		findstr(str,'9') ...
		findstr(str,'0') ...
		findstr(str,'.') ...
		findstr(str,'e') ...
		findstr(str,'-') ...
		findstr(str,'+')];
lst3=[findstr(str,'Inf') findstr(str,'NaN')];
if isequal(length(str),length(lst)+3*length(lst3)) flagTest=1;
else flagTest=0;
end

return,
