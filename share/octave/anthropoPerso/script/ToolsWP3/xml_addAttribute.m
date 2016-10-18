function [root,indAttribute]=xml_addAttribute(root,attributeName)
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
        root.attribute{end+1}=struct;
        root.attribute{end+1}.name=attributeName;
    end
else
    root.attribute=cell(1,0);
    root.attribute{1}=struct;
    root.attribute{1}.name=attributeName;
    indAttribute=1;
end