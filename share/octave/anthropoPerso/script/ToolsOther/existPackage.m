function existP=existPackage(name)
existP=0;
packages = pkg ("list");
for j=1:length(packages)
      if strcmp(packages{j}.name,name)
existP=1;
     end
end
%