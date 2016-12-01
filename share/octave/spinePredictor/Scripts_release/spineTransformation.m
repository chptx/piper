function [] = spineTransformation(srcposture, trgtposture, alpha, referencespinefileusr, outdirusr,latFlexTL,latFlexC)
% Transformation by 2 points splines of a spine in a reference posture to
% supine, seated driving, forward flexion (VUDEGFEM POSTURES), standing slouch, 
% standing erect and seated erect.
% To be used with a reference spine's master file (Can be obtained with 
% InitialPositionining.m script).
% The reference posture is assumed to be the standing erect posture. This
% can be changed by modifying the 'posture_ref' variable in the script.
%
% sourcePosture : The ID of the source posture (look for the number in the
%                 TransformationParameters.xlsx file).
% targetPosture : The ID of the target posture (look for the number in the
%                 TransformationParameters.xlsx file).
% alpha : The completion of the transformation between the source and
%         target posture. 0 = no transformation, 1 = total transformation. alpha
%         can be lower than 0 or higher than 1.
% referencespinefileusr : Path to the master file of the reference spine. 
%                         (OPTIONAL)
% outdirusr : Path to the output directory. (OPTIONAL)
%
% 'sightVectorusr' and 'IKMODE' are old parameters used to position the
% head. It is not used anymore in the script.
% sightVectorusr : Direction in which the skeleton should see. It is a
%                  vector [x;y;z] expressed in the absolute system.
%                  (OPTIONAL)
% IKMODE : Mode for the head orientation search, 1 is quick search/low
%          precision/cervical moving only, 2 is quick search/whole spine
%          moving, 3 is slow search/better precision. (OPTIONAL)
%
% A master file for the spine is mendatory. If the user created its spine with
% the InitialPosition_spineOnly.m script, the master file is created
% automatically. Else, it is suggested to look for the initialSpine.xlsx
% file in the Datas folder to have a template of what the master file is,
% and see the detailed description in the doc file.

    %% Constants 
    % For the spline fitting
    N = 1000; % Number of points composing the splines (the higher the better).
    err = 1/100; % Relative max error wanted (the lower the better). Not always respected if it cannot be achieved.

    % For the output directory
    currentdir = pwd;
    if ~exist('outdirusr', 'var')
        outdir = [currentdir '\..\TransformedSpine\']; % Default output directory.
    else
        outdir = outdirusr;
    end
    
    % For the transformation parameters
    TransformationParamPath = [currentdir '\..\Datas\TransformationParameters.xlsx']; % Default path to the transformation parameters xls file.

    % For the reference spine
    if ~exist('referencespinefileusr', 'var')
        referencespinefile = [currentdir '\..\ReferenceSpine\masterReferenceSpine.xlsx']; % Default path to the reference spine xls master file.
    else
        referencespinefile = referencespinefileusr;
    end
    
    %% Reference, initial (WIP) and final posture for regression
    % Parameters used to define the final posture.
    STANDING_ERECT = 1;         % Numbers must be the same as in the transformation parameters file.
    STANDING_SLOUCH = 2;        % Since the released version 1.5, six postures are available. The user can
    SEATED_ERECT = 3;           % modify/create new postures by modifying the transformation parameters file.
    SUPINE = 4;                 % Be careful that posture's number must be the same in the file and in this script.
    FWDFLEX = 5;
    SEATED_DRIVING = 6;

    posture_ref = STANDING_ERECT; % Choose the reference posture (the original 
                                  % spine's posture, you can obtain one by using positioning_spineOnly.m script).
                                  % STANDING_ERECT is the default reference posture obtained.

    posture_ini = srcposture;  % Choose the initial target posture here. 

    posture_target = trgtposture;  % Choose the final target posture here. 

    weight = alpha;     % Define the weight (in %) of the output posture compared to the reference (standing) and chosen one
                        % (for example : if posture = SEATED and weight = 20/100, the final spine will be at 20% 
                        % between the STANDING (reference) and SEATED posture).
                        % If lower than 0 or higher than 100 --> extrapolation
                        % is possible

    %% Choose the mode and smoothing for the spline's coordinate system
    MODE = 0; % For spline2vert function in positioningTest_v3_spineOnly. 
              % Useless to modify for sagittal transformation.
              % 0 to forbid axial rotation of the vertebrae along the
              % transformation of the spline due to Frenet's coordinate system.
              % 1 to allow them.

    SMOOTH = 0; % For spline2vert function in positioningTest_v3_spineOnly.
                % Useless to modify for sagittal transformation.
                % Number of smothing loops (useful if MODE = 1).

    %% Choose the sight vector (direction of the head) (NOT USED ANYMORE)
    if exist('sightVectorusr','var')
        sightVector = sightVectorusr;
    end
    if ~exist('IKMODE','var')
        IKMODE = 2; % Mode of the inverse kinematics tool (1 : quick search/cervicals only (not precise), 2 : quick search/thoraco-lumbar and cervicals, 3 : precise (long calculations))  
    end
    
    %% Reference model implementation 
    bodyspine = file2bodyspine(referencespinefile);
    system0 = body2system(bodyspine);

    %% Creation of the spline for the original posture
    [Q, sL5, tL5, sC7, tC7, sC1, tC1, htl, hc, thetac, R, thetaz ] = fitSpline(system0,N,err);
    orig = system0{1}(1,:); % Location of L5.
    l = lengthcurve(Q); % Total length of the spline.

    
    %% Transformation of the original spine and rotation/translation of the created spline
    % (or else, the first and last point of the spline are aligned with x axis)
    % The spline is created so that L5 and C7 are on the x-axis. Then it is
    % rotated in function of the original spine and finally it is translated so
    % that the transformed spline's origin is the same as the original spline's.
    TransformationParam = readTransfoParamxls(TransformationParamPath); % All the parameters needed for the spline transformation from one posture to another.
    
    Qt1 = splineTransfo(sL5,sC7,sC1,tL5,tC7,tC1,htl,hc,l,thetac,weight,posture_ref,posture_ini,posture_target,TransformationParam);
    if exist('latFlexTL','var') || exist('latFlexC','var')
        Qt = splineLatFlex(Qt1,latFlexTL,latFlexC);
    else
        Qt = Qt1;
    end
    Qtransf = translation((R\invRot3d(Qt,[0 0 thetaz])')',orig);

    
    %% Creation of the vertebrae location on the spline
    % The vertebrae location are created in function of the original distance
    % between each vertebrae. This distance is conserved by the transformation.
    % The local systems are bound to the spline (these are not the local system
    % of the vertebrae), to ensure continuity of the spine.
    [systemS,] = spline2vert(systemOrig(system0),Q);
    if exist('latFlexTL','var') || exist('latFlexC','var')
        [~,inflexpoint] = spline2vert(systemOrig(system0),Qt1); % Detection of inflexion points in the lateral flexion free spline.
        [systemStransf,] = spline2vert(systemOrig(system0),Qtransf,0,0,inflexpoint);
    else
        [systemStransf,] = spline2vert(systemOrig(system0),Qtransf,0,0);
    end


    %% Creation of the transformed vertebrae local systems.
    % Based on the spline's local systems. The rotation between the spline's
    % and the vertebrae's local systems are the same as the reference posture's
    % ones.
    Rstand = cell(size(systemS));
    for i=1:size(systemS,1)
        Rstand{i} = rotMatrix(systemS{i},system0{i});    % Rotation matrix between the standing spline's local systems
                                                        % and the standing vertebrae local systems.
    end

    systemOrig1 = system0; % Backup of the original system.
    system0 = vert2system (system0,systemS,Rstand);
    systemTransf = vert2system(system0,systemStransf,Rstand);

    %% Y axis rotation correction (For a sagittal plane rotation only) (NOT USED ANYMORE)
    % If this is not done, there will probably be some unrealistic rotation
    % applied to the vertebrae if the original spine is not aligned perfectly
    % in a plane.
    system1 = system0;
    systemTransf1 = systemTransf;
%     for i=1:size(system,1)
%         system1{i}(4,:) = system{1}(4,:);
%         system1{i}(2,:) = cross(system1{i}(3,:),system1{i}(4,:))/norm(cross(system1{i}(3,:),system1{i}(4,:)));
%         system1{i}(3,:) = cross(system1{i}(4,:),system1{i}(2,:))/norm(cross(system1{i}(4,:),system1{i}(2,:)));
%         systemTransf1{i}(4,:) = system{1}(4,:);
%         systemTransf1{i}(2,:) = cross(systemTransf1{i}(3,:),systemTransf1{i}(4,:))/norm(cross(systemTransf1{i}(3,:),systemTransf1{i}(4,:)));
%         systemTransf1{i}(3,:) = cross(systemTransf1{i}(4,:),systemTransf1{i}(2,:))/norm(cross(systemTransf1{i}(4,:),systemTransf1{i}(2,:)));
%     end

    %% Axial rotation and lateral flexion with Inverse Kinematics (NOT USED ANYMORE)
    if exist('sightVectorusr','var')
        systemTransf1 = pelvisHeadIK(systemTransf1,sightVector,IKMODE);
    end

    %% Vertebrae transformation
    % The vertebrae are rotated and repositioned to match their coordinate system.
    [bodyspine, ~] = positioning_spineOnly(bodyspine, systemOrig1, systemTransf1, 1, MODE, SMOOTH);


    %% Vertebrae, landmarks, etc. writing
    bodyspine = bodyspinewrite(outdir, bodyspine);
    systemwrite([outdir 'CS.dat'], systemTransf1); % Writing the local CS.
    
    dlmwrite([outdir 'splinePoints.dat'], sampleDist(Qtransf,lengthcurve(Qtransf)/100)); % Writing of the spline's points to a file.

    %% Master file writing
    bodyspine2xls(bodyspine, outdir, 'masterTransformedSpine.xlsx');

    %% Writing the csv file of spine's landmarks needed for WP2
    positioningLandmarks([outdir 'positioningLandmarks.csv'], bodyspine);
    
    %% Writing the xml CS file (for WP3), based on the python script txtToPtt.py
    system(['python txtToPtt.py ' outdir 'CS.dat']);

end
