function system = csfile2system(systempath)
% Returns the local Coordinate Systems contained in the systempath file.
    
    fprintf('Creating the spine''s local Coordinate Systems...\n');
    
    vert = {'L5'; 'L4'; 'L3'; 'L2'; 'L1'; 'T12'; 'T11'; 'T10'; ...
        'T9'; 'T8'; 'T7'; 'T6'; 'T5'; 'T4'; 'T3'; 'T2'; 'T1'; 'C7'; ...
        'C6'; 'C5'; 'C4'; 'C3'; 'C2'; 'C1'}; % Vertebrae order and name.
    
    system = cell(size(vert,1),1);
    for i=1:size(system,1)
        system{i} = zeros(4,3);
    end
    
    A = openfile(systempath,' ');
    
    for i=1:size(vert,1)
        for j=1:size(A,1)
            if strcmp(vert{i},A{j}{1})
                system{i} = [str2double(A{j}{2}), str2double(A{j}{3}), str2double(A{j}{4}); ...
                    str2double(A{j}{5}), str2double(A{j}{6}), str2double(A{j}{7}); ...
                    str2double(A{j}{8}), str2double(A{j}{9}), str2double(A{j}{10}); ...
                    str2double(A{j}{11}), str2double(A{j}{12}), str2double(A{j}{13})];
            end
        end
    end
    
    fprintf('Done.\n');
end