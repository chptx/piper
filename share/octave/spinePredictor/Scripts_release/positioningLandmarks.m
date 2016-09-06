function positioningLandmarks(outpath, bodyspine)
% Writes a .csv landmark file containing vertebrae (ventral, dorsal and
% center) landmarks and hip (ASIS, PSIS and acetabula) landmarks.
% outpath is the path where the .csv file will be written. masterfilepath
% is the path to the masterfile of the spine.
    
    landmarksname = {'ASIS_R'; 'ASIS_L'; 'PSIS_R'; 'PSIS_L'; 'DL5'; 'DL4'; ...
        'DL3'; 'DL2'; 'DL1'; 'DT12'; 'DT11'; 'DT10'; 'DT09'; 'DT08'; 'DT07'; ...
        'DT06'; 'DT05'; 'DT04'; 'DT03'; 'DT02'; 'DT01'; 'DC7'; 'DC6'; 'DC5'; ...
        'DC4'; 'DC3'; 'DC2'; 'DC1'; 'VC1'; 'VC2'; 'VC3'; 'VC4'; 'VC5'; 'VC6'; ...
        'VC7'; 'VT01'; 'VT02'; 'VT03'; 'VT04'; 'VT05'; 'VT06'; 'VT07'; 'VT08'; ...
        'VT09'; 'VT10'; 'VT11'; 'VT12'; 'VL1'; 'VL3'; 'VL4'; 'VL5'; 'VL2'; 'VS'; 'DS'};
    
    vertebraename = {'L5';'L4';'L3';'L2';'L1';'T12';'T11';'T10';'T09';'T08';'T07';'T06';'T05';'T04';'T03';'T02';'T01';'C7';'C6';'C5';'C4';'C3';'C2';'C1'};
    
    n = 1;
    for i=1:size(bodyspine,1)
        for j=1:size(landmarksname,1)
            for k=1:size(bodyspine(i).landmarks,1)
                if strcmp(landmarksname{j},bodyspine(i).landmarks{k,1})
                    A(n,:) = bodyspine(i).landmarks(k,:);
                    n = n+1;
                end
            end
        end
        
        for jj=1:size(bodyspine(i).extra)
            for j=1:size(landmarksname,1)
                for k=1:size(bodyspine(i).extra(jj).landmarks,1)
                    if strcmp(landmarksname{j},bodyspine(i).extra(jj).landmarks{k,1})
                        A(n,:) = bodyspine(i).extra(jj).landmarks(k,:);
                        n = n+1;
                    end
                end
            end
            
            for jjj=1:size(bodyspine(i).extra(jj).extra)
                for j=1:size(landmarksname,1)
                    for k=1:size(bodyspine(i).extra(jj).extra(jjj).landmarks,1)
                        if strcmp(landmarksname{j},bodyspine(i).extra(jj).extra(jjj).landmarks{k,1})
                            A(n,:) = bodyspine(i).extra(jj).extra(jjj).landmarks(k,:);
                            n = n+1;
                        end
                    end
                end 
            end
        end
    end
    
    for i=1:size(A,1)
        B{i,1} = [A{i,1} ',' num2str(A{i,2}) ',' num2str(A{i,3}) ',' num2str(A{i,4})];
    end
    
    Center_Hip_R = sphere_fitting(3,0,bodyspine(1).extra(1).path);
    Center_Hip_L = sphere_fitting(3,0,bodyspine(1).extra(2).path);
    
    B{end+1,1} = ['Center_Hip_R,' num2str(Center_Hip_R(1)) ',' num2str(Center_Hip_R(2)) ',' num2str(Center_Hip_R(3))];
    B{end+1,1} = ['Center_Hip_L,' num2str(Center_Hip_L(1)) ',' num2str(Center_Hip_L(2)) ',' num2str(Center_Hip_L(3))];
    
    nVert = 24;
    centerVert = zeros(nVert,3);
    for i=1:nVert-1
        [~,~,~,centerVert(i,:)] = plane_fittingXtof(0,bodyspine(i+1).extra(1).path,bodyspine(i+1).extra(2).path);
    end
    [~,~,~,centerVert(end,:)] = plane_fittingXtof(0,bodyspine(nVert+1).extra(1).path);
    
    for i=size(A,1)+3:24+size(A,1)+2
        B{i,1} = ['Center_Vertebra_' vertebraename{i-(size(A,1)+2)} ',' num2str(centerVert(i-(size(A,1)+2),1)) ',' num2str(centerVert(i-(size(A,1)+2),2)) ',' num2str(centerVert(i-(size(A,1)+2),3))];
    end
    
    writefile(outpath, B);
    
end