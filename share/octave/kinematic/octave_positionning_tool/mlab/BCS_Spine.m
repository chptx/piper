function [Q,Orig]=BCS_Spine(file,VL1,DL1,VC1,VL5,fileendplateup,fileendplatedown)

    Vcurr=VL1;
    Dcurr=DL1;
    VC1=VC1;
    VL5=VL5;
    filePlateUp=fileendplateup;
    filePlateDown=fileendplatedown;
    %
    if isempty(filePlateDown)
        % Coccyx
        [normal2,~,~,centre]=plane_fittingXtof(0,filePlateUp);
    elseif isempty(filePlateUp)
        % Cervical C1
        [normal2,~,~,centre]=plane_fittingXtof(0,filePlateDown);
    else
        % All other vertebrae (C2-C7, T01-T12, L1-L5)
        [normal2,~,~,centre]=plane_fittingXtof(0,filePlateUp,filePlateDown);
    end
    % normalv is pointing upwards (L5 to C1) and is used to reorient
    %         the vertebra's vertical normal, normal2, if necessary...
    normalv=(VC1-VL5);
    normalv=normalv/norm(normalv);
    %
    if (normalv(:).'*normal2(:))<0
%                    warning(['Reoriented (upwards) normal 2 of item ',num2str(item)])
        normal2=-normal2;
    end
    % Symmetry plane defined by vertical and by ventral and dorsal
    %                    landmarks
    normal1=cross(normal2,Vcurr-Dcurr);
    normal1=normal1/norm(normal1);
    %
    normal3=cross(normal1,normal2);
    %
    axuVertebra=[normal1(:),normal2(:),normal3(:)];
    %
    Q=axuVertebra;
    Orig=centre;
            
end