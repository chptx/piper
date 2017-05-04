function LM=xyzLM(LMs,Name)
% xyzLM.m coordinates of a LM

ListofLMs={LMs.NAME};
i=find(strcmpi(ListofLMs,Name));

if ~isempty(i)
    if length(LMs(i).NAME)>14&&strcmpi(LMs(i).NAME(1:15),'center_endplate')
        LM.center=[LMs(i).X LMs(i).Y LMs(i).Z];
        LM.normal=[LMs(i).nX LMs(i).nY LMs(i).nZ];
    else
        LM=[LMs(i).X LMs(i).Y LMs(i).Z];
    end
else
    LM=[];
end

end