function [root,indChild]=xml_addChild(root,childName,isList)
%
% [root,indChild]=xml_addChild(root,childName,isList);
%
% add a child node to a xml structure
% 
% Input: root, root node
%        childName, name of the child node to add
%        isList, tag to indicate if a list of children node with the
%                same name is allowed.  Otherwise, a single child is 
%                with a given name is allowed and pre-existing such child
%                is overwritten.  [default: isList=0]
%
if nargin<3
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
    root.child=cell(1,0);
    root.child{1}=struct;
    root.child{1}.name=childName;
    indChild=1;
end