function [root]=xml_assignChild(root,childName,childValue,isList)
%
%
%
if nargin<4
    isList=0;
end
%
if isfield(root,'child')
    indChild=[];
    if ~isList
        % look for preexisting child with the specified name (only if
        %      if there is no list)
        for j=1:length(root.child)
            if strcmp(root.child{j}.name,childName)
                indChild=j;
            end
        end
    end
    %
    if isempty(indChild)
        indChild=length(root.child)+1;
        root.child{indChild}=struct;
        root.child{indChild}.name=childName;
    end
else
    indChild=1;
    root.child=cell(1,0);
    root.child{1}=struct;
    root.child{1}.name=childName;
end
%
root.child{indChild}.value=childValue;
%
%