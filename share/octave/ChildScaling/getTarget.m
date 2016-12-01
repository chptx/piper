function [targets]=getTarget(targetFile, targetType)

 parser = javaObject('org.apache.xerces.parsers.DOMParser');
 parser.parse(targetFile); 
 xDoc = parser.getDocument;
 
%elem = xDoc.getElementsByTagName('piper-target').getElementsByTagName('targetList').getElementsByTagName('target').item(0);
pipertarget = xDoc.getElementsByTagName('piper-target').item(0);
targetlist = pipertarget.getElementsByTagName('targetList').item(0);
target = targetlist.getElementsByTagName('target');
% get type attribute target
for i=0:target.getLength()-1
  curTarget = target.item(i);
  att = curTarget.getAttribute('type');
  if  strcmp(att,targetType)
    name = curTarget.getElementsByTagName('name').item(0).getFirstChild.getTextContent
    targets.(name) = str2double(curTarget.getElementsByTagName('value').item(0).getFirstChild.getTextContent);
  end
end
