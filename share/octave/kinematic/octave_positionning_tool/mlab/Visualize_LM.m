function Visualize_LM(Rayonsph,TabLM);
%Visualize_LM.m visualize the landmarks
%   Rayonsph: Radius of sphere
%   TabLM(i).Name: name of LMs
%   TabLM(i).Data: [x y z] of the LMs
%
%


for i=1:length(TabLM)
    LM=TabLM(i).Data;
    hold on;
    [xsph,ysph,zsph]=sphere;
    hsph=surf(LM(1)+xsph*Rayonsph,LM(2)+ysph*Rayonsph,LM(3)+zsph*Rayonsph);
    %plot3(LM(1),LM(2),LM(3),'ro');
    set(hsph,'facecolor',[1,0,0],'EdgeColor','none','facelighting','Gouraud')
    text(LM(1),LM(2),LM(3),TabLM(i).Name);
end

end