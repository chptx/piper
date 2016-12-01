function [root]=xml_assignAttribute(root,attributeName,attributeValue)
%
%
%
if isfield(root,'attribute')
    indAttribute=[];
    for j=1:length(root.attribute)
        if strcmp(root.attribute{j}.name,attributeName)
            indAttribute=j;
        end
    end
    %
    if isempty(indAttribute)
        indAttribute=length(root.attribute)+1;
        root.attribute{indAttribute}=struct;
        root.attribute{indAttribute}.name=attributeName;
    end
else
    indAttribute=1;
    root.attribute=cell(1,0);
    root.attribute{1}=struct;
    root.attribute{1}.name=attributeName;
end
%
root.attribute{indAttribute}.value=attributeValue;
%
%