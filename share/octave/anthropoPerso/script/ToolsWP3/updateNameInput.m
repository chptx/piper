function updatedName=updateNameInput(initialName,j)
%
[pathstr,name,ext]=fileparts(initialName);
updatedName=[pathstr,filesep,name,'_I',num2str(j),ext];
%
end
% =================================================================
%
