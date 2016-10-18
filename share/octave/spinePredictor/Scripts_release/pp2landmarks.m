function landmark = pp2landmarks(path)
% Returns a cell array of the landmarks contained in a .pp file in 'path'.
    if isempty(path)
        landmark = [];
    elseif exist(path,'file') == 0 && ~isempty(path)
        fprintf('The picked point file %s doesn''t exist.\n', path);
        landmark = [];
    elseif strcmp(path(end-2:end), '.pp')
        A = openfile(path, '"');

        for i=1:size(A,1)-9
            for j=1:size(A{i+8},2)
                for k=1:size(A{i+8}{j},2)
                    if A{i+8}{j}(k)=='x'
                        if A{i+8}{j}(k+1)=='='
                            B(i,1) = str2num(A{i+8}{j+1});
                        end
                    end
                    if A{i+8}{j}(k)=='y'
                        if A{i+8}{j}(k+1)=='='
                            B(i,2) = str2num(A{i+8}{j+1});
                        end
                    end
                    if A{i+8}{j}(k)=='z'
                        if A{i+8}{j}(k+1)=='='
                            B(i,3) = str2num(A{i+8}{j+1});
                        end
                    end
                    if A{i+8}{j}(k)=='m'
                        if A{i+8}{j}(k+1)=='e'
                            if A{i+8}{j}(k+2)=='='
                                name{i} = A{i+8}{j+1};
                            end
                        end
                    end
                end
            end
        end

        landmark = cell(size(name,2),size(B,2)+1);
        for i=1:size(name,2)
            landmark(i,:) = [name(i), B(i,1), B(i,2), B(i,3)];
        end
        
    elseif strcmp(path(end-4:end), '.xlsx')
        [~,~,landmark] = xlsread(path);
    end
    
end