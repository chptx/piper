function systemwrite(path,system)
% Writes a .txt file of a cell array of vertebrae CS ('system') in 'path'.

    fprintf('Writing the CS file...\n');
    
    A = cell(24+1,1);
    
    vert = {'L5'; 'L4'; 'L3'; 'L2'; 'L1'; 'T12'; 'T11'; 'T10'; ...
        'T9'; 'T8'; 'T7'; 'T6'; 'T5'; 'T4'; 'T3'; 'T2'; 'T1'; 'C7'; ...
        'C6'; 'C5'; 'C4'; 'C3'; 'C2'; 'C1'}; % Vertebrae's order.
    
    A{1} = '# Coordinate system [Origin; x-axis; y-axis; z-axis]';
    
    n = 1;
    for i=1:size(system,1)
       A{n+1} = vert{i};
       A{n+1} = [A{n+1} ' ' num2str(system{i}(1,1)) ' ' num2str(system{i}(1,2)) ' ' num2str(system{i}(1,3))];
       A{n+1} = [A{n+1} ' ' num2str(system{i}(2,1)) ' ' num2str(system{i}(2,2)) ' ' num2str(system{i}(2,3))];
       A{n+1} = [A{n+1} ' ' num2str(system{i}(3,1)) ' ' num2str(system{i}(3,2)) ' ' num2str(system{i}(3,3))];
       A{n+1} = [A{n+1} ' ' num2str(system{i}(4,1)) ' ' num2str(system{i}(4,2)) ' ' num2str(system{i}(4,3))];
       n = n+1;
    end

    writefile(path,A);
    
    fprintf('Done.\n');
end