function [listBP,dataset]=listBodyPart(inventoryFullName)
%
% Returns the list of body parts found in a PIPER dataset 
%
% Input: inventoryFullName, full name, including directory path, of the 
%                         dataset inventory file.
% Output: listBP, cell array of all body parts reported in the inventory 
%                         file.
%
% C.Lecomte, 2015
% work funded by the EU FP7 Piper project.
%
[dataset]=load_datasetInfo(inventoryFullName);
%
listBP=cell(length(dataset),1);
for j=1:length(dataset)
    listBP(j)=dataset{j}.D4_Body_parts_covered;
end
[listBP,order,~]=unique(listBP);
[~,ind]=sort(order);
listBP=listBP(ind);
%
%
%
% [listBP,dataset]=listBodyPart(inventoryFullName,verbose,savemat,loadmat)
%
% if nargin<2
%     verbose=0;
% end
% if nargin<3
%     savemat=0;
% end
% if nargin<4
%     loadmat=0;
% end
% %