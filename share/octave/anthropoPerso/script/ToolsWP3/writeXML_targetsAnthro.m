function docNode=writeXML_targetsAnthro(targetfile,u,uheadings,...
                                    referenceFilename,referenceHeading)
%
% generate a piper target file of anthropometric measurements in XML format 
%
% Input: targetfile, name of the XML target file
%        u, values of anthropometric measurements
%        uheadings, names of the u variables (in an array of cell format)
%        referenceFilename, name of the (CSV) reference file that contains
%              the description of the anthropometric measurement variables
%        referenceHeading, name of the column containing the reference
%              codes in the reference file
% Output: the content of the target file follows the following structure:
%         <?xml version="1.0" encoding="UTF-8"?>
%         <piper-target version="0.5">
%            <targetList>
%               <target type="AnthropometricSectionDimensions">
%                  <name>ANSUR_CODE_NAME</name>
%                  <units length="m" />
%                  <value>300</value>
%                  <posture type=”sitting” />
%            </targetList>
%         </piper-target>
%
% ------------
% % Example
% uheadings={'STATURE', 'BMI', 'WEIGHT', 'CHEST_BRTH', 'CHEST_DEPTH'};
% u=[  1800.0, 30.0, 954.4, 350.8, 293.9];
% referenceFilename=[paramPerso('ANSURdir'), filesep,...
%                           'Reference_ansur_withBMI.csv'];
% referenceHeading='Reference Code, ANSUR88';
% targetFile='target.xml';
% writeXML_targetsAnthro(targetfile,u,uheadings,...
%               referenceFilename,referenceHeading);
% ------------
% C.Lecomte
% New version, Aug.2016
% University of Southampton
% Work funded by the EU FP7 PIPER project
%

% % NEW VERSION (SUPPORTED BY OCTAVE) BELOW
%[~,~, M]=myCSVread();
[~,~, M]=myCSVread(referenceFilename);
%
colREF=find(strcmp(M(1,:),referenceHeading));
colUNIT=find(strcmp(M(1,:),'Unit'));
colPOSTURE=find(strcmp(M(1,:),'Posture'));
%
% --- OUTPUT ---
%
% % docNode = com.mathworks.xml.XMLUtils.createDocument('piper-target'); % creer l'element principal du document
docNode=xml_createDoc('piper-target');
%
% % toc = docNode.getDocumentElement; % get element principal du document
% % toc.setAttribute('version','0.5'); % ajout d'un attribut version et sa valeur
docNode=xml_assignAttribute(docNode,'version','"0.5"'); % ajout d'un attribut version et sa valeur
%
% add target
% % tgtList_node = docNode.createElement('targetList');
[docNode,indList]=xml_addChild(docNode,'targetList');
tgtList_node=docNode.child{indList};
%
for j=1:length(u)
    RefCodeANSUR=uheadings{j};
    valueTarget=u(j);
    unitTarget=M(strcmp(M(:,colREF),RefCodeANSUR),colUNIT);
    unitTarget=unitTarget{1};
    postureTarget=M(strcmp(M(:,colREF),RefCodeANSUR),colPOSTURE);
    postureTarget=postureTarget{1};
    %
    [tgtList_node]=add_tgt_node(RefCodeANSUR,...
        valueTarget,unitTarget,postureTarget,tgtList_node);
end
%
docNode.child{indList}=tgtList_node;
%
%ecris le fichier
xml_write(targetfile,docNode);
%
end
%
%
%
function [tgtList_node]=add_tgt_node(RefCodeANSUR,valueTarget,unitTarget,postureTarget,tgtList_node)
%
isList=1;
[tgtList_node,indTarget] = xml_addChild(tgtList_node,'target',isList);
tgt_node=tgtList_node.child{indTarget};
%
% Exception of target types for stature, weight, BMI, and age
if strcmp(RefCodeANSUR,'STATURE')
tgt_node=xml_assignAttribute(tgt_node,'type','"Height"');
elseif strcmp(RefCodeANSUR,'WEIGHT')
tgt_node=xml_assignAttribute(tgt_node,'type','"Weight"');
elseif strcmp(RefCodeANSUR,'BMI')
tgt_node=xml_assignAttribute(tgt_node,'type','"BMI"');
elseif strcmp(RefCodeANSUR,'AGE-ANSUR88')
tgt_node=xml_assignAttribute(tgt_node,'type','"Age"');
else    
% Note that there was a change in the generic measurement type from
%    AnthropometricSectionDimensions to AnthropometricBodySection
% tgt_node=xml_assignAttribute(tgt_node,'type','"AnthropometricSectionDimensions"');
tgt_node=xml_assignAttribute(tgt_node,'type','"AnthropometricBodySection"');
end
%
tgt_node=xml_assignChild(tgt_node,'name',RefCodeANSUR);
%
[tgt_node,indUnits]=xml_addChild(tgt_node,'units');
tgtunits_node=tgt_node.child{indUnits};
unitType=getUnitType(unitTarget);
tgtunits_node=xml_assignAttribute(tgtunits_node,unitType,['"',unitTarget,'"']);
tgt_node.child{indUnits}=tgtunits_node;
%
tgt_node=xml_assignChild(tgt_node,'value',num2str(valueTarget));
%
[tgt_node,indPosture]=xml_addChild(tgt_node,'posture');
tgtposture_node=tgt_node.child{indPosture};
tgtposture_node=xml_assignAttribute(tgtposture_node,'type',['"',postureTarget,'"']);
tgt_node.child{indPosture}=tgtposture_node;
%
tgtList_node.child{indTarget}=tgt_node;
%
end
%
%
%
function unitType=getUnitType(unit)
%
% This could be expanded to support more situations if needed
if strfind(unit,'kg/m^2')
    unitType='areaDensity';
elseif strfind(unit,'g')
    unitType='mass';
elseif strfind(unit,'y')
    unitType='time';
elseif strfind(unit,'l')
    error('unsupported volume unit');
elseif strfind(unit,'s')
    error('unsupported time unit');
elseif strfind(unit,'m')
    unitType='length';
end
%
end
%
%
%