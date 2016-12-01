function [bodyspine, systemTarget] = ...
    positioning_spineOnly(bodyspine, systemVert, splineRef, mode, splinemode, smooth)
% Returns the modified bodyspine and the cell array of the vertebrae's 
% Coordinate Systems based on the original bodyspine, the original cell 
% array of the vertebrae's CS and the target spline.
% bodyspine = cell of body structure containing all the spine info.
% systemVert = cell array containing each original vertebra's system 
%   ([Orig; Xvect; Yvect; Zvect]). Order : [L5system; L4system; ... ; 
%   C1system];
% splineRef = (default) Reference spline defining the shape of the spine.
%   if mode = 1, splineRef is directly a targetSystem.
% mode = optional, 0 (default) for spline positioning
%   1 for direct system positioning.
% splinemode = optional, 0(default) for y ISB rotation disabled (lateral 
%   flexion only), 1 to allow these rotations. Used for spline2vert
%   function.
% smooth = optional, 0 (default) number of smoothing loops. Used for
%   spline2vert function.
% systemTarget = array of the coordinate systems of the target vertebrae.

    if ~exist('mode','var')
        mode = 0;
    end
    if ~exist('splinemode','var')
        splinemode = 0;
    end
    if ~exist('smooth','var')
        mode = 0;
    end
    
    

    %% Creation of the target system
    if mode == 0
        systemTarget = spline2vert(systemOrig(systemVert),splineRef,splinemode,smooth);
        R = rotMatrix(systemTarget{1},systemVert{1});
        systemTarget = rotSystem(systemTarget,R);
        systemTarget = transSystem(systemTarget,systemVert{1}(1,:));
    elseif mode == 1
        systemTarget = splineRef;
    else
        error(['ERROR MODE ' double2str(mode) ' DOESN''T EXISTS. TRY 0 FOR SPLINE POSITIONING MODE. OR TRY 1 FOR SYSTEM POSITIONING MODE']);
    end
    
    %% Writing of the target spine, ribs and upper bones
    for i=1:size(systemTarget,1)
        R = rotMatrix(systemVert{i},systemTarget{i});
        if ~isempty(bodyspine(i+1).vertices)
            bodyspine(i+1).vertices = translation(bodyspine(i+1).vertices, -systemVert{i}(1,:));
            bodyspine(i+1).vertices = (R*bodyspine(i+1).vertices')';
            bodyspine(i+1).vertices = translation(bodyspine(i+1).vertices, systemTarget{i}(1,:));
        end
        for ii=1:size(bodyspine(i+1).landmarks,1)
            lm = [bodyspine(i+1).landmarks{ii,2} bodyspine(i+1).landmarks{ii,3} bodyspine(i+1).landmarks{ii,4}];
            lm = translation(lm, -systemVert{i}(1,:));
            lm = (R*lm')';
            lm = translation(lm, systemTarget{i}(1,:));
            bodyspine(i+1).landmarks{ii,2} = lm(1);
            bodyspine(i+1).landmarks{ii,3} = lm(2);
            bodyspine(i+1).landmarks{ii,4} = lm(3);
        end
        fprintf('%s transformed\n',bodyspine(i+1).name);
        if ~isempty(bodyspine(i+1).extra)
        for j=1:size(bodyspine(i+1).extra,1)
            if ~isempty(bodyspine(i+1).extra(j).vertices)
                bodyspine(i+1).extra(j).vertices = translation(bodyspine(i+1).extra(j).vertices, -systemVert{i}(1,:));
                bodyspine(i+1).extra(j).vertices = (R*bodyspine(i+1).extra(j).vertices')';
                bodyspine(i+1).extra(j).vertices = translation(bodyspine(i+1).extra(j).vertices, systemTarget{i}(1,:));
            end
            for ii=1:size(bodyspine(i+1).extra(j).landmarks,1)
                lm = [bodyspine(i+1).extra(j).landmarks{ii,2} bodyspine(i+1).extra(j).landmarks{ii,3} bodyspine(i+1).extra(j).landmarks{ii,4}];
                lm = translation(lm, -systemVert{i}(1,:));
                lm = (R*lm')';
                lm = translation(lm, systemTarget{i}(1,:));
                bodyspine(i+1).extra(j).landmarks{ii,2} = lm(1);
                bodyspine(i+1).extra(j).landmarks{ii,3} = lm(2);
                bodyspine(i+1).extra(j).landmarks{ii,4} = lm(3);
            end
            fprintf('%s transformed\n',bodyspine(i+1).extra(j).name);
            if ~isempty(bodyspine(i+1).extra(j).extra)
            for k=1:size(bodyspine(i+1).extra,1)
                if ~isempty(bodyspine(i+1).extra(j).extra(k).vertices)
                    bodyspine(i+1).extra(j).extra(k).vertices = translation(bodyspine(i+1).extra(j).extra(k).vertices, -systemVert{i}(1,:));
                    bodyspine(i+1).extra(j).extra(k).vertices = (R*bodyspine(i+1).extra(j).extra(k).vertices')';
                    bodyspine(i+1).extra(j).extra(k).vertices = translation(bodyspine(i+1).extra(j).extra(k).vertices, systemTarget{i}(1,:));
                end
                for ii=1:size(bodyspine(i+1).extra(j).extra(k).landmarks,1)
                    lm = [bodyspine(i+1).extra(j).extra(k).landmarks{ii,2} bodyspine(i+1).extra(j).extra(k).landmarks{ii,3} bodyspine(i+1).extra(j).extra(k).landmarks{ii,4}];
                    lm = translation(lm, -systemVert{i}(1,:));
                    lm = (R*lm')';
                    lm = translation(lm, systemTarget{i}(1,:));
                    bodyspine(i+1).extra(j).extra(k).landmarks{ii,2} = lm(1);
                    bodyspine(i+1).extra(j).extra(k).landmarks{ii,3} = lm(2);
                    bodyspine(i+1).extra(j).extra(k).landmarks{ii,4} = lm(3);
                end
                fprintf('%s transformed\n',bodyspine(i+1).extra(j).extra(k).name);
            end
            end
        end
        end
    end
    
    %% Skull and mandible writing
    % Definition of the skull target and original system
    systemSkull = systemVert{end};
    systemSkull(1,:) = translation(systemVert{end}(1,:),systemVert{end}(3,:)*8);
    SkullOrig = systemSkull(1,:);
    systemSkullTransf = systemSkull;
    systemSkullTransf(1,:) = translation(systemSkull(1,:),-SkullOrig);
    systemSkullTransf = rotSystem({systemSkullTransf},rotMatrix(systemSkull,systemTarget{end}));
    systemSkullTransf{1}(1,:) = systemTarget{end}(1,:)+systemTarget{end}(3,:)*8;
    R = rotMatrix(systemSkull, systemSkullTransf{1});
    if ~isempty(bodyspine(end).vertices)
        bodyspine(end).vertices = translation(bodyspine(end).vertices, -systemSkull(1,:));
        bodyspine(end).vertices = (R*bodyspine(end).vertices')';
        bodyspine(end).vertices = translation(bodyspine(end).vertices, systemSkullTransf{1}(1,:));
    end
    for ii=1:size(bodyspine(end).landmarks,1)
        lm = [bodyspine(end).landmarks{ii,2} bodyspine(end).landmarks{ii,3} bodyspine(end).landmarks{ii,4}];
        lm = translation(lm, -systemSkull(1,:));
        lm = (R*lm')';
        lm = translation(lm, systemSkullTransf{1}(1,:));
        bodyspine(end).landmarks{ii,2} = lm(1);
        bodyspine(end).landmarks{ii,3} = lm(2);
        bodyspine(end).landmarks{ii,4} = lm(3);
    end
    fprintf('%s transformed\n',bodyspine(end).name);
    if ~isempty(bodyspine(end).extra)
    for j=1:size(bodyspine(end).extra,1)
        if ~isempty(bodyspine(end).extra(j).vertices)
            bodyspine(end).extra(j).vertices = translation(bodyspine(end).extra(j).vertices, -systemSkull(1,:));
            bodyspine(end).extra(j).vertices = (R*bodyspine(end).extra(j).vertices')';
            bodyspine(end).extra(j).vertices = translation(bodyspine(end).extra(j).vertices, systemSkullTransf{1}(1,:));
        end
        for ii=1:size(bodyspine(end).extra(j).landmarks,1)
            lm = [bodyspine(end).extra(j).landmarks{ii,2} bodyspine(end).extra(j).landmarks{ii,3} bodyspine(end).extra(j).landmarks{ii,4}];
            lm = translation(lm, -systemSkull(1,:));
            lm = (R*lm')';
            lm = translation(lm, systemSkullTransf{1}(1,:));
            bodyspine(end).extra(j).landmarks{ii,2} = lm(1);
            bodyspine(end).extra(j).landmarks{ii,3} = lm(2);
            bodyspine(end).extra(j).landmarks{ii,4} = lm(3);
        end
        fprintf('%s transformed\n',bodyspine(end).extra(j).name);
        if ~isempty(bodyspine(end).extra(j).extra)
        for k=1:size(bodyspine(end).extra(j).extra,1)
            if ~isempty(bodyspine(end).extra(j).extra(k).vertices)
                bodyspine(end).extra(j).extra(k).vertices = translation(bodyspine(end).extra(j).extra(k).vertices, -systemSkull(1,:));
                bodyspine(end).extra(j).extra(k).vertices = (R*bodyspine(end).extra(j).extra(k).vertices')';
                bodyspine(end).extra(j).extra(k).vertices = translation(bodyspine(end).extra(j).extra(k).vertices, systemSkullTransf{1}(1,:));
            end
            for ii=1:size(bodyspine(end).extra(j).extra(k).landmarks,1)
                lm = [bodyspine(end).extra(j).extra(k).landmarks{ii,2} bodyspine(end).extra(j).extra(k).landmarks{ii,3} bodyspine(end).extra(j).extra(k).landmarks{ii,4}];
                lm = translation(lm, -systemSkull(1,:));
                lm = (R*lm')';
                lm = translation(lm, systemSkullTransf{1}(1,:));
                bodyspine(end).extra(j).extra(k).landmarks{ii,2} = lm(1);
                bodyspine(end).extra(j).extra(k).landmarks{ii,3} = lm(2);
                bodyspine(end).extra(j).extra(k).landmarks{ii,4} = lm(3);
            end
            fprintf('%s transformed\n',bodyspine(end).extra(j).extra(k).name);
        end
        end
    end
    end
    
    %% Sacrum and illium + lower bones writing
    % Definition of the sacrum target and original system
    systemSacr = systemVert{1};
    systemSacr(1,:) = translation(systemVert{1}(1,:),-systemVert{1}(3,:)*15);
    SacrOrig = systemSacr(1,:);
    systemSacrTransf = systemSacr;
    systemSacrTransf(1,:) = translation(systemSacr(1,:),-SacrOrig);
    systemSacrTransf = rotSystem({systemSacrTransf},rotMatrix(systemSacr,systemTarget{1}));
    systemSacrTransf{1}(1,:) = systemTarget{1}(1,:)-systemTarget{1}(3,:)*15;
    
    R = rotMatrix(systemSacr, systemSacrTransf{1});
    if ~isempty(bodyspine(1).vertices)
        bodyspine(1).vertices = translation(bodyspine(1).vertices, -systemSacr(1,:));
        bodyspine(1).vertices = (R*bodyspine(1).vertices')';
        bodyspine(1).vertices = translation(bodyspine(1).vertices, systemSacrTransf{1}(1,:));
    end
    for ii=1:size(bodyspine(1).landmarks,1)
        lm = [bodyspine(1).landmarks{ii,2} bodyspine(1).landmarks{ii,3} bodyspine(1).landmarks{ii,4}];
        lm = translation(lm, -systemSacr(1,:));
        lm = (R*lm')';
        lm = translation(lm, systemSacrTransf{1}(1,:));
        bodyspine(1).landmarks{ii,2} = lm(1);
        bodyspine(1).landmarks{ii,3} = lm(2);
        bodyspine(1).landmarks{ii,4} = lm(3);
    end
    fprintf('%s transformed\n',bodyspine(1).name);
    if ~isempty(bodyspine(1).extra)
    for j=1:size(bodyspine(1).extra,1)
        if ~isempty(bodyspine(1).extra(j).vertices)
            bodyspine(1).extra(j).vertices = translation(bodyspine(1).extra(j).vertices, -systemSacr(1,:));
            bodyspine(1).extra(j).vertices = (R*bodyspine(1).extra(j).vertices')';
            bodyspine(1).extra(j).vertices = translation(bodyspine(1).extra(j).vertices, systemSacrTransf{1}(1,:));
        end
        for ii=1:size(bodyspine(1).extra(j).landmarks,1)
            lm = [bodyspine(1).extra(j).landmarks{ii,2} bodyspine(1).extra(j).landmarks{ii,3} bodyspine(1).extra(j).landmarks{ii,4}];
            lm = translation(lm, -systemSacr(1,:));
            lm = (R*lm')';
            lm = translation(lm, systemSacrTransf{1}(1,:));
            bodyspine(1).extra(j).landmarks{ii,2} = lm(1);
            bodyspine(1).extra(j).landmarks{ii,3} = lm(2);
            bodyspine(1).extra(j).landmarks{ii,4} = lm(3);
        end
        fprintf('%s transformed\n',bodyspine(1).extra(j).name);
        if ~isempty(bodyspine(1).extra(j).extra)
        for k=1:size(bodyspine(1).extra(j).extra,1)
            if ~isempty(bodyspine(1).extra(j).extra(k).vertices)
                bodyspine(1).extra(j).extra(k).vertices = translation(bodyspine(1).extra(j).extra(k).vertices, -systemSacr(1,:));
                bodyspine(1).extra(j).extra(k).vertices = (R*bodyspine(1).extra(j).extra(k).vertices')';
                bodyspine(1).extra(j).extra(k).vertices = translation(bodyspine(1).extra(j).extra(k).vertices, systemSacrTransf{1}(1,:));
            end
            for ii=1:size(bodyspine(1).extra(j).extra(k).landmarks,1)
                lm = [bodyspine(1).extra(j).extra(k).landmarks{ii,2} bodyspine(1).extra(j).extra(k).landmarks{ii,3} bodyspine(1).extra(j).extra(k).landmarks{ii,4}];
                lm = translation(lm, -systemSacr(1,:));
                lm = (R*lm')';
                lm = translation(lm, systemSacrTransf{1}(1,:));
                bodyspine(1).extra(j).extra(k).landmarks{ii,2} = lm(1);
                bodyspine(1).extra(j).extra(k).landmarks{ii,3} = lm(2);
                bodyspine(1).extra(j).extra(k).landmarks{ii,4} = lm(3);
            end
            fprintf('%s transformed\n',bodyspine(1).extra(j).extra(k).name);
        end
        end
    end
    end
    
end