function id=FindIdAL(Mrk,MrkName)
%FindIdMarker.m Find the marker number in Mrk according to marker name

id=0;imk=0;
while id==0 & imk<length(Mrk)
    imk=imk+1;
    if strcmpi(Mrk(imk).Name,MrkName)
        id=imk;
    end
end
return,