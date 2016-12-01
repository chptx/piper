function listCV=formattedCV(listCV)
%
% Formats a list of Criteria Values (CV) so that:
%      - the returned list is a cell list;
%      - duplicates are suppressed from the list;
%      - any string with commas is splitted into individual strings at the
%         level of the commas.
%
% See Also: formattedBP
%
% Christophe Lecomte
% Jan. 2016
% University of Southampton
% EU FP7 project PIPER
%
if ischar(listCV)
    listCV={listCV};
end
%
[listCV,order,~]=unique(listCV);
[~,ind]=sort(order);
listCV=listCV(ind);
%
j=0;
while j<length(listCV)
    CV=listCV{j+1};
    %
    icomma=strfind(CV,',');
    if ~isempty(icomma)
        realCV=CV(1:icomma(1)-1);
        remainingCV=CV(icomma(1)+1:end);
        listCVbefore=listCV(1:j);
        listCVafter=listCV(j+2:end);
        %
        [listCV,order,~]=unique([listCVbefore(:).',...
            {realCV},listCVafter(:).',{remainingCV}]);
        [~,ind]=sort(order);
        listCV=listCV(ind);
    else
        j=j+1;
    end
end
%
end
%
% =================
%
function listCV=addCV(listCV,varargin)
%

% The three (active) lines of code below achieve the same as the 
%     commented line in Matlab.  The 'stable' option is however not 
%     supported in Octave.
% listCV=unique([listCV(:).',varargin(:).'],'stable');
% =>
    [listCV,order,~]=unique([listCV(:).',varargin(:).']);
    [~,ind]=sort(order);
    listCV=listCV(ind);
%
end
%
% =================