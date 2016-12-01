function k = openfile(filename,delimiter,startrow,endrow,startcol)
% Open a file and extract a cell array from the data in it delimited by 
% delimiter (startrow, endrow and startcol not used yet).
    if nargin < 3
        startrow = 1;
        startcol = 1;
        endrow = 0;
    end
    if nargin < 4
        startcol = 1;
        endrow = 0;
    end
    if nargin < 5
        startcol = 1;
    end

    fileID = fopen(filename,'r');
    j = 0;
    k = {};
    
    while 1
        t = fgetl(fileID);
        if(~ischar(t)),break,end
        j = j + 1;
        k{j,1} = strsplit(t,delimiter);
    end
    
    fclose(fileID);
    
end