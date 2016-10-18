function updatedName=updateNameOutput(initialName,j)
%
[pathstr,name,ext]=fileparts(initialName);
updatedName=[pathstr,filesep,name,'_O',num2str(j),ext];
%
end
% =================================================================
%
