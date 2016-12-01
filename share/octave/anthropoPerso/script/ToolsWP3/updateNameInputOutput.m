function updatedName=updateNameInputOutput(initialName,j)
%
[pathstr,name,ext]=fileparts(initialName);
updatedName=[pathstr,filesep,name,'_IO',num2str(j),ext];
%
end
%
%
