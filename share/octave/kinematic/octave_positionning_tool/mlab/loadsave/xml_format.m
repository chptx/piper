function xstr = xml_format(V,name,level,fmtNums)
%function xstr = xml_format(V,[name],[level],[fmtNums] )
%
% Formats the variable V into a name-based tag XML string xstr.
%
% INPUT 
%   V        Matlab variable or structure.
%            The data types we can only deal with char, cells, doubles and booleans
%            and structure of them
%   name         optional, give root element a specific name, eg. 'books'
%   level        internal, increases tab padding at beginning of xstr
%   fmtNums      optional, defines the numeric storage format, default is '%0.6g'
%
% OUTPUT 
%   xstr         string, containing XML description of variable V

%   Gilles Monnier, INRETS, 29/07/2004, Frédéric RENARD, Altran pour
%   Renault, 16/11/2004
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%		Dépendance externe:
% 			typeclass
%   Historique des revisions majeures:
%       Rev 1.0 29/07/2004 : creation
%       Rev_1.0_16/11/2004 : option de format


% we need function name for subsequent recursive calls
thisfunc = mfilename;

% check input parameters
if (nargin<1) error([mfilename, ' needs at least 1 parameter.']); end
if ((nargin<2) | isempty(name)),  name = 'root'; end
if ((nargin<3) | isempty(level)), level = 0; end
if ((nargin<4) | isempty(fmtNums)), fmtNums = '%0.6g'; end

% ----------------
% string definitions
xstr = '';
padd = blanks(2*(level+1)); % indentation
NL = sprintf('\n'); % newline
attributes = '';

% determine variable properties
att.name = name;
att.type = typeclass(V);
att.size = deblank(sprintf('%d ', size(V)));
att.idx  = 1;

% add entry tag for level=0
if level==0
  xstr = [xstr, '<', name, attributes];
end

if isempty(V) xstr = [xstr, '/> ', NL]; return; end

% ------------------
switch lower(att.type)
  
  case {'double', 'boolean'}
		if size(V,2)==1 V=V'; end % ligne ajoutée le 06/10/04
		switch size(V,1)
			case 1
		    content = sprintf([fmtNums,' '], V(:));
 		    xstr = [xstr, '>', content(1:end-1), '</', name, '>', NL];
				
			otherwise
				xstr = [xstr, '>', NL];
				for idir=1:size(V,1)
			    content = sprintf([fmtNums,' '], V(idir,:));
	 		    xstr = [xstr, padd, '  <item>', content(1:end-1), '</item>', NL];
				end
				xstr = [xstr, padd, '</', name, '>', NL];
		end
    
  case 'cell'
    xstr = [xstr, '>', NL];
    for n = 1:length(V);
      child.content = V{n};
      % write header
      xstr = [xstr, padd, '<item'];
      % write content
      xstr = [xstr, feval('xml_format',child.content,'item',level+1,fmtNums)];
    end
    xstr = [xstr, padd(1:end-2),'</',name,'>', NL];      
    
  case {'char', 'string'}
    % substitute functional characters &<> etc. with their ascii equivalent
    content = charsubst(V(:)');
    xstr = [xstr, '>', content, '</', name, '>', NL];
    
  case 'struct'
    xstr = [xstr, '>', NL];

    N = fieldnames(V);
		if prod(size(V))==1
			cV=1;
			for n = 1:length(N)
				% get content
				child.content = getfield( V(cV), N{n} );
				% write header
				xstr = [xstr, padd,'<',N{n}];
				% write content
				str = feval('xml_format',child.content,N{n},level+1,fmtNums);
				xstr = [xstr, sprintf('%s', str)];
			end
			
		else
			
			%il faut rajouter <item>
			for cV = 1:prod(size(V))
				% write header
				xstr = [xstr, padd, '<item>', NL];
				for n = 1:length(N)
					% get content
					child.content = getfield( V(cV), N{n} );
					% write header
					xstr = [xstr, padd,'  <',N{n}];
					% write content
					str = feval('xml_format',child.content,N{n},level+1,fmtNums);
					xstr = [xstr, sprintf('%s', str)];
				end
				xstr = [xstr, padd, '</item>', NL];
				
			end
		end
    xstr = [xstr, padd(1:end-2), '</', name, '>', NL];    
    
  otherwise
    disp(['Current Type: ', att.type]);
    error(['Use only implemented types: double char struct cell complex' ...
        ' sparse boolean.']);
    
end

return

% ==========================================================
function V = charsubst(V)
% substitute functional characters &<> etc. with their ascii equivalent

f = findstr(V, '&');  % &&&&&&&&&&
for i=1:length(f)
  V = [V(1:f(i)-1), '&amp;', V(f(i)+1:end)];
  f = f+4;
end
f = findstr(V, '<');  % <<<<<<<<<<
for i=1:length(f)
  V = [V(1:f(i)-1), '&lt;', V(f(i)+1:end)];
  f = f+3;
end
f = findstr(V, '>');  % >>>>>>>>>>
for i=1:length(f)
  V = [V(1:f(i)-1), '&gt;', V(f(i)+1:end)];
  f = f+3;
end
f = findstr(V, '''');  % ''''''''''
for i=1:length(f)
  V = [V(1:f(i)-1), '&apos;', V(f(i)+1:end)];
  f = f+5;
end
f = findstr(V, '"');  % " " " " " "
for i=1:length(f)
  V = [V(1:f(i)-1), '&quot;', V(f(i)+1:end)];
  f = f+5;
end

return,
