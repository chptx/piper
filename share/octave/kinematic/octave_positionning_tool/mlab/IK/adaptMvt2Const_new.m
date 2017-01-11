function [angsim,outConv,angref]=...
	adaptMvt2Const_new(model,FichExp, FichRefAng, FichCmtb, modeTrait, KFOnly, StartAng);
% adapte un mouvement referentiel aux contraintes définies dans
% le tableau de commande (postures de la main, racine, contraintes en
% position et orientation s'appliquant sur les chaines fonctionelles)
% 

%   Gilles Monnier, INRETS, Altran pour Renault
%
%   Implementation:
%       Matlab v6.5 r13
%   Toolboxes:
%       general
%   Dependance externes:
%     loadrmr, savermr, loadXml, load_dim
%     SimHandDDL
%     onePosture, addPosture, updatePosture
%     applyDteta, getAngle
%     orderChains
%     getRootFr
%     gradPrioChainRoot
%     pseudoInv
%   Historique des revisions majeures:
%     v1.0 : creation, 18/10/2004
%     v1.1 : sauvegarde d'un fichier décrivant l'état de la convergence
%     (contenant les frames qui n'ont pas convergé)
%     v1.2 : les variables angsim et outConv sont mise en sortie au lieu de
%     les sauvegarder
%     v2.1 : ajout et prise en compte du champ EstimatedPosture dans le
%     tableau de commande, 15/11/2004


createAvi=0; plotSkin=0;
angsim=[]; outConv=[];

% global RPx_optIterPlot RPx_optCheckLin;
joints=fieldnames(model.kinematic);
if nargin<6, KFOnly=0; end,
MaxIter2=5;
switch modeTrait
  case 'PerKey',
    MaxIter=40; percMin=0.05; coefTolErr=5;  coefTolErrPr=0.5;
  case 'Precision',
    MaxIter=20; percMin=0.3;  coefTolErr=5;  coefTolErrPr=0.8;
  case 'Posture',
    MaxIter=20; percMin=0.3;  coefTolErr=5;  coefTolErrPr=0.8;
  case {'Reconstitution' , 'Auto Correction'},
    MaxIter=30; percMin=0.8;  coefTolErr=25; coefTolErrPr=5; MaxIter2=1;
  otherwise, error(['Mode de traitement inconnu : ' modeTrait]);
end,
if ~isequal(modeTrait,'PerKey') & ~isequal(modeTrait,'Posture') & ~KFOnly,
	%hwait = waitbar(0,'Adaptation module: Initializing...','Name','RPxSoft : Waitbar','createcancelbtn',@deletewaitbar);
  % fprintf(1,'nFrames=%4i : \n',nFrames);    
end,


if ischar(FichCmtb),
  fprintf(1,'Lecture tableau de commande\n');
  cmtb=loadXml(FichCmtb);
else, cmtb=FichCmtb;
end,
Chains=cmtb.Chains;
if isfield(cmtb,'DirectKinematics'), DK=cmtb.DirectKinematics; end,
IK=cmtb.InverseKinematics;
if isfield(cmtb,'CoordinationLaws'), model.CoordinationLaws=cmtb.CoordinationLaws; end,

if ~isempty(FichRefAng),
  if ischar(FichRefAng),
    fprintf(1,'%s\n','Lecture du mouvement référentiel');
		angref=load_mvt(model,FichRefAng);
  else, angref=FichRefAng;
  end,
  nFrames=angref.nFrames;
else,
  angref=struct([]);
  nFrames=DK(1).Posture(end).Frame
end,

if ischar(FichExp),
  fprintf(1,'%s\n','Lecture du sujet');
  [pathstr,name,ext] = fileparts(FichExp);
  switch lower(ext),
    case {'.exp','.dim','.mat'}, dim=load_dim(model,FichExp);
    case '.xml', dim=loadXml(FichExp);
  end,
else, dim=FichExp;
end,

if ~isequal(modeTrait,'PerKey') & ~isequal(modeTrait,'Posture'),
  fprintf(1,'Calcul des angles respectant les contraintes\n');
end,
if isfield(cmtb,'DirectKinematics') & ~isempty(cmtb.DirectKinematics) & ~isequal(modeTrait,'PerKey'),
  fprintf(1,'Modification des angles référentiels par cinématique directe\n');
  angref=DKAdaptation(model,angref,DK);
end,

%modification des angles référentiels avec les postures estimées par
%cinématique directe II
if isfield(cmtb,'KeyPostures'),
  fprintf(1,'Modification des angles référentiels par cinématique inverse sur les postures clefs\n');
  angref=PKAdaptation(model,angref,cmtb);
end,

% %%%%%%%%%%% préparation de la variable outConv %%%%%%%%%%%%%%%%
% for ijt=1:length(joints),
%     rep.(joints{ijt})=ones(4,4,angref.nFrames);
% end, %ijt
% for ifr=unique([1:10:angref.nFrames,angref.nFrames]),
% 	jfr=min(ifr+9,angref.nFrames);
%     posture=onePosture(angref,ifr:jfr);
% 	repfr=reconst_mvt(model,dim,posture);
% 	rep=addrep(rep,repfr,ifr:jfr,joints);
% 	%disp([num2str(ifr) ' / ' num2str(angref.nFrames)]);
% end,
% %rep=reconst_mvt(model,dim,angref);
% outConv.Version='2.0';
% for ich=1:length(IK),
%   outConv.Chains(ich).ChainName=IK(ich).ChainName;
%   for iPr=1:length(IK(ich).Priority),
%     if ~isfield(IK(ich).Priority,'Constraint'), continue, end,
%     Cnt=IK(ich).Priority(iPr).Constraint;
%     for ic=1:length(Cnt),
%       outConv.Chains(ich).Priority(iPr).Effector(ic).Name=Cnt(ic).EndEffector.Name;
%       dims=fieldnames(Cnt(ic).Target);
%       P=reconst_eff(model,dim,angref,rep,Cnt(ic).EndEffector);
%       for id=1:length(dims),
%         outConv.Chains(ich).Priority(iPr).Effector(ic).Constraint.(dims{id})=...
%           Cnt(ic).Target.(dims{id})(:)-P.(dims{id})(:);
%       end, %id
%     end, %ic
%   end, %iPr
%   outConv.Chains(ich).Iteration=zeros(nFrames,1);
% end, %ich
% %%%%%%%%%%% préparation de la variable outConv %%%%%%%%%%%%%%%%

if KFOnly, angsim=angref; return, end,

if nargin<7, StartAng=angref; end,
posture=onePosture(StartAng,1); angsim=posture;
posture=testButees(model,posture);
%posture=onePosture(angref,1); angsim=posture;

% h=gcbo;
% if ~isempty(h),
% switch get(h,'type'),
%   case 'uicontrol',
%     h=get(h,'parent');
%     udata=get(h,'userdata');
%     if isfield(udata,'FigHandle'), h=udata.FigHandle; end,
%   case 'uimenu', 
%     fig=get(get(get(h,'parent'),'parent'),'parent');
%     if isequal(fig,0), h=get(get(h,'parent'),'parent');
%     else, h=fig;
%     end,
% end,
% else, fig=1; h=fig;
% end,
% hch=get(h,'Children');
% haxes=findobj(hch,'type','axes');
% if isempty(haxes),
%   h=figure(20); set(h,'menu','none');
%   haxes=axes('parent',h,'DataAspectRatio',[1 1 1],'ButtonDownFcn','rotate3d');
%   hold on; view(3,haxes);
% end,
% rep=reconst_mvt(model,dim,posture);
% h=plot_rep(model,rep,h,1);
% rem=reconst_rem(model,dim,rep);
% plot_rem(model,rem,rep,h,1,1);
% plot_cnt(model,dim,posture,rep,h,IK,1);
% plot_ObjRel(model,dim,posture,rep,IK,1,h,1);
% if plotSkin, % affichage de la peau a la place
%   recSkin=reconstSkin(model,rep,posture,dim,dim.bodSkin,dim.NextPrev,dim.bdlist);
%   XYZ=addPoints(recSkin);
%   fv=struct('faces',dim.tri,'vertices',XYZ);
%   if isfield(dim,'triColor'), fv.facevertexcdata=dim.triColor; end,
%   plot_patch(fv,'Skin',h,1);
%   hch=get(h,'children'); ha=findobj(hch,'type','axes'); hch=get(ha,'children');
%   hS=findobj(hch,'tag','joints'); set(hS,'visible','off');
%   hR=findobj(hch,'tag','remarkables'); set(hR,'visible','off');
% end,
% 
% drawnow;

if ~isequal(modeTrait,'PerKey') & ~isequal(modeTrait,'Posture'),
  fprintf(1,'Modification des angles référentiels par cinématique inverse\n');
	try, 
        %waitbar(0,hwait,'Adaptation module: Inverse Kinematics...');
  catch, disp(lasterr); return, end,
  % fprintf(1,'nFrames=%4i : \n',nFrames);    
end,

%%%%%%%%%%%%%%%%%%% si creation d'avi %%%%%%%%%%%%%%%%%%%%%%%%%%%%
% udata=get(h,'userdata');
% if createAvi,
%   ext='*.avi';
%   [FileName,PathName] = uiputfile(ext,'AVI File name',udata.ini.LoadSavePath);
%   if isequal(FileName,0), createAvi=0; end
% end,
% if createAvi,
%   udata.ini.LoadSavePath=PathName; set(h,'userdata',udata);
%   nf=fullfile(PathName,FileName);
%   if length(nf)<length(ext)-1, nf=[nf ext(2:end)];
%   elseif ~isequal(nf(end-length(ext)+2:end),ext(2:end)), nf=[nf ext(2:end)];
%   end,
%   mov = avifile(nf,'compression','Cinepak','quality',100);
%   
%   hch=get(h,'children'); ha=findobj(hch,'type','axes'); set(ha,'visible','off');
%   F=getframe(h);
%   mov = addframe(mov,F);
% end,
%%%%%%%%%%%%%%%%%%% si creation d'avi %%%%%%%%%%%%%%%%%%%%%%%%%%%%
if ~isequal(modeTrait,'Auto Correction'),
model=updateButees(model,angref);
model=updateButees(model,StartAng);
end,
for ifr=1:nFrames,
  %mise a jour des angles qui ne sont pas utilisés par la cinématique inverse
  if isequal(modeTrait,'PerKey'), posture=onePosture(StartAng,ifr);
  else, posture=updatePosture(model,cmtb,posture,StartAng,ifr);
  end,
  postureP=posture;
  
%   if udata.ini.Options.IterationPlot,
%     %mise à jour du plot
%     rep=reconst_mvt(model,dim,posture);
%     h=plot_rep(model,rep,h,1);
%     rem=reconst_rem(model,dim,rep);
%     plot_rem(model,rem,rep,h,1,1)
%     plot_cnt(model,dim,posture,rep,h,IK,ifr);
%     plot_ObjRel(model,dim,posture,rep,IK,ifr,h,1);
%     if plotSkin,% affichage de la peau a la place
%       recSkin=reconstSkin(model,rep,posture,dim,dim.bodSkin,dim.NextPrev,dim.bdlist);
%       XYZ=addPoints(recSkin);
%       fv=struct('faces',dim.tri,'vertices',XYZ);
%       if isfield(dim,'triColor'), fv.facevertexcdata=dim.triColor; end,
%       plot_patch(fv,'Skin',h,1);
%     end,
%     drawnow;%pause(0.01);
%     if createAvi & ifr==1, F=getframe(h); mov = addframe(mov,F); end,
%   end,
  for ich=1:length(IK),
    %verification que la section est dans la bonne période
    if isfield(IK,'Period'),
      if ifr<IK(ich).Period.StartingFrame | ifr>IK(ich).Period.EndingFrame,	continue, end,
		  %if ifr==IK(ich).Period.EndingFrame & ifr~=nFrames, continue, end,
    end,
    
    jch=find(strcmp(IK(ich).ChainName,{Chains.ChainName}'));
    nPr=length(IK(ich).Priority);
    
    %definition des dofs qui sont inclus dans la chaine
    [dofs,dofs2,Wdofs]=getDofs(IK(ich).ChainName,Chains);
    
    % mise a jour de la posture si referential
    if isfield(IK,'StartingPosture'),
      if isequal(lower(IK(ich).StartingPosture),'referential'),
        refposture=onePosture(angref,ifr);
        posture=setReferentialAngle(model,posture,refposture,dofs);
      end,
    end,
    
    KTErr=[coefTolErr coefTolErrPr]; boucle2=0; converge2=zeros(nPr+1,1);
    while ( ( min(converge2)==0 ) & boucle2<MaxIter2 ),
    %%%%%%%%%%%%%%% boucle pour la convergence %%%%%%%%%%%%%%%%%%%%%%%%
    converge=zeros(nPr+1,1); boucle=0; NDxPrev=Inf*ones(nPr,1); MDteta2Prev=Inf;
    while ( ( min(converge)==0 ) & boucle<=(MaxIter*(1+4*(ifr==1))) ),
      %initialisation de l'espace nul et de l'incrément d'angle
      if isequal(modeTrait,'Reconstitution')|isequal(modeTrait,'Posture'),
        [P,Dteta]=CoordinationNullSpace(model,posture,dofs,dim);
        % [P1,Dteta1]=JacobianFunction(model,posture,dofs);
        if ~isempty(Dteta), posture=applyDteta(posture,dofs,Dteta); end,
        idx=[]; for idf=1:length(dofs2), idx=[idx find(strcmp(dofs2{idf},dofs))]; end,
        P2=P(idx,idx);
      else,
        P=eye(length(dofs)); P2=eye(length(dofs2));
      end,
      
      %sur les différents niveaux de priorité
      converge=ones(nPr+1,1); converge2=ones(nPr+1,1);
      for iPr=1:nPr,
        % if length(dofs)==1, continue, end,
        JC=[]; JO=[]; DxC=[]; DxO=[]; TolC=[]; TolO=[]; WC=[]; WO=[];
        if isfield(IK(ich).Priority,'Constraint'),
          Cnt=IK(ich).Priority(iPr).Constraint;
          [JC,DxC,TolC,WC]=gradPrioChain2(model,dim,posture,Cnt,dofs,ifr);
        end,
        if isfield(IK(ich).Priority,'ObjectRelation'),
          ObjRel=IK(ich).Priority(iPr).ObjectRelation;
          Geom = IK(ich).Priority(iPr).Geometry;
          [JO,DxO,TolO,WO]=gradObjectRel(model,dim,posture,ObjRel,Geom,dofs);
        end,
        J = [JC ; JO]; Dx = [DxC ; DxO]; TolError = [TolC ; TolO]; W = [WC ; WO];
        W=W/max(W); Dx=Dx.*W; TolError=TolError.*W;
        
        if isempty(J), % il n'y a pas de contraintes sur cette priorité
          if iPr==1, P2=eye(length(dofs2)); W2=ones(length(dofs2),1); end,
          continue,
        end,
        
        %%%%%%%% pour le terme d'imitation du mvt ref %%%%%%%%%%%%%%%
        idx=[]; for idf=1:length(dofs2), idx=[idx find(strcmp(dofs2{idf},dofs))]; end,
        J2=J(:,idx); W2=Wdofs(idx);
        if ~isempty(J2), J2=J2*P2; P2=P2-pseudoInv(J2,Inf,diag(W2))*J2; end,
        %%%%%%%% pour le terme d'imitation du mvt ref %%%%%%%%%%%%%%%
        
%         % Modification pour les butées
%         J=modJ(J,posture);
        
        %voir Baerlocher et Boulic 2003
        J=J*P; P=P-pseudoInv(J,Inf,diag(Wdofs))*J;
        
        TetaMax=IK(ich).Priority(iPr).UnitaryDeltaTetaMax;
        Jp=pseudoInv(J,TetaMax,diag(Wdofs));
        
%         if udata.ini.Options.CheckLinearity | iPr>1, %RPx_optCheckLin, %~isequal(modeTrait,'Reconstitution'),
%           [DxMax,perc]=CalcDxMax(model,dim,posture,IK(ich),dofs,Jp,Dx,iPr,ifr,KTErr);
%         else,
           DxMax=Dx;
           perc=CalcPerc(model,dim,posture,IK(ich),dofs,Jp,Dx,iPr,ifr,KTErr);
           %perc=ones(length(Dx),1);
%         end,
        Dteta=Jp*DxMax;
        
        if max(perc.*(abs(Dx)>TolError))>percMin & norm(Dx)<NDxPrev(iPr),
          converge(iPr)=0; end, %%%%%%%%%%%%%%% converge = 0;
        if max(abs(Dx)>TolError ) && (norm(Dx)>NDxPrev(iPr) && KTErr(1)>0.5),
          converge2(iPr)=0; end, %%%%%%% converge2 = 0;
        NDxPrev(iPr)=norm(Dx);
        
        posture=applyDteta(posture,dofs,Dteta);
        % fprintf(1,'%i, ',[boucle iPr]); fprintf(1,'%3.2f ',Dx'); fprintf(1,'\n');
      end,%iPr
      
      StatEPlotData=[];
      %%%%%%% plus bas niveau de priorité : imitation du mvt ref %%%%%%%%%
      if length(dofs)>=1 && length(dofs2)>=1,
        if isfield(IK(ich),'Efforts') && ~isempty(IK(ich).Efforts),
          [Dteta2,FMax,StatEPlotData]=calcGradEfforts(model,dim,posture,IK(ich).Efforts,dofs2);
          if norm(Dteta2)>1e-10; Dteta2=Dteta2(:)*KTErr(1)*20/norm(Dteta2);
          else Dteta2=Dteta2(:);
          end,
          MDteta2=1/FMax; % Pour vérifier qu'on converge
          % fprintf(1,'%f\n',FMax);
        else,
          Teta=getAngle(posture,dofs2,1); TetaRef=getAngle(angref,dofs2,ifr);
          Dteta2=(W2/max(W2)).*(TetaRef-Teta)'; MDteta2=norm(Dteta2,Inf);
        end,
        
        Dteta2=P2*Dteta2;
%         if udata.ini.Options.CheckLinearity,%RPx_optCheckLin, %~isequal(modeTrait,'Reconstitution'),
%           Dteta2Max=CalcTeta2Max(model,dim,posture,IK(ich),dofs2,Dteta2,ifr,KTErr);
%         else, 
            Dteta2Max=Dteta2;
        %end,
        posture=applyDteta(posture,dofs2,Dteta2Max);
        if norm(Dteta2,Inf)>Chains(jch).DeltaTetaStop & MDteta2<=MDteta2Prev...
            & norm(Dteta2Max,Inf)>0.01,
          converge(end)=0; end, %%%%%%%%%%%%%%% converge = 0;
        if norm(Dteta2,Inf)>Chains(jch).DeltaTetaStop & MDteta2>=MDteta2Prev,
          converge2(end)=0; end,
        MDteta2Prev=MDteta2;
      end,
      
      
      % tests sur les butées
			if ~(isequal(modeTrait,'Reconstitution') & ifr==1 & boucle<5),% || ...
%        isequal(modeTrait,'Posture') & ifr==1 & boucle<5),
        if (isequal(boucle,5) & isequal(modeTrait,'Reconstitution') & ifr==1),% ||...
%            (isequal(modeTrait,'Posture') & ifr==1 & boucle<5),
  				[posture,NDxPrev,dofs,Wdofs,dofs2,buteeConv]=...
		  			testButeesFr1(model,posture,NDxPrev,dofs,Wdofs,dofs2);
        else,
       
  				[posture,NDxPrev,dofs,Wdofs,dofs2,buteeConv]=...
		  			testButees(model,posture,NDxPrev,dofs,Wdofs,dofs2,postureP);
        end,
				if ~buteeConv, converge=buteeConv; end,
      else, converge=0;
			end,
      
%       if udata.ini.Options.IterationPlot, %RPx_optIterPlot,
%         %mise à jour du plot
%         rep=reconst_mvt(model,dim,posture);
%         h=plot_rep(model,rep,h,1);
%         rem=reconst_rem(model,dim,rep);
%         plot_rem(model,rem,rep,h,1,1);
%         plot_cnt(model,dim,posture,rep,h,IK,ifr);
%         plot_ObjRel(model,dim,posture,rep,IK,ifr,h,1);
%         if plotSkin,% affichage de la peau a la place
%           recSkin=reconstSkin(model,rep,posture,dim,dim.bodSkin,dim.NextPrev,dim.bdlist);
%           XYZ=addPoints(recSkin);
%           fv=struct('faces',dim.tri,'vertices',XYZ);
%           if isfield(dim,'triColor'), fv.facevertexcdata=dim.triColor; end,
%           plot_patch(fv,'Skin',h,1);
%         end,
%         if ~isempty(StatEPlotData),
%           [FMax,StatEPlotData]=CalcMaxForce(model,dim,posture,IK(ich).Efforts);
%           plot_efforts(StatEPlotData,h);
%           fprintf(1,'%f\n',FMax);
%         end,
%         drawnow;%pause(0.01);
%         if createAvi & ifr==1, F=getframe(h); mov = addframe(mov,F); end,
%       end,
      boucle=boucle+1; postureP=posture; % posture à l'itération précédente.
%       if isequal(modeTrait,'Reconstitution') & ifr==1 & boucle<6, converge=0*converge; end,
    end, %converge
    
    KTErr=KTErr/2; boucle2=boucle2+1;
    end, %boucle2
    %%%%%%%%%%%%%%% boucle pour la convergence %%%%%%%%%%%%%%%%%%%%%%%%
    
    for iPr=1:nPr,
      if ~isfield(IK(ich).Priority,'Constraint'), continue, end,
      Cnt=IK(ich).Priority(iPr).Constraint;
      if isempty(Cnt), continue, end,
    
      eff={Cnt.EndEffector};
      
      [ref_joint,joints]=getRefJoint2(model,eff);
      
      rep=reconst_mvt(model,dim,posture,joints);
      
      P=reconst_eff(model,dim,posture,rep,eff);
      
     
      for ic=1:length(Cnt),
        dims=fieldnames(Cnt(ic).Target);
        for id=1:length(dims),
          tmp=Cnt(ic).Target.(dims{id});
          if isequal(tmp,'referential'), continue, end,
          Dx=tmp(ifr)-P(ic).(dims{id});
          outConv.Chains(ich).Priority(iPr).Effector(ic).Constraint.(dims{id})(ifr)=Dx;
        end, %id
      end,
    end,
    outConv.Chains(ich).Iteration(ifr)=boucle;
  end, %ich
  
  %mise à jour du plot après la convergence
%   if ~udata.ini.Options.IterationPlot, %RPx_optIterPlot,
%   rep=reconst_mvt(model,dim,posture);
%   h=plot_rep(model,rep,h,1);
%   rem=reconst_rem(model,dim,rep);
%   plot_rem(model,rem,rep,h,1,1)
%   plot_cnt(model,dim,posture,rep,h,IK,ifr);
%   plot_ObjRel(model,dim,posture,rep,IK,ifr,h,1);
%   if plotSkin,% affichage de la peau a la place
%     recSkin=reconstSkin(model,rep,posture,dim,dim.bodSkin,dim.NextPrev,dim.bdlist);
%     XYZ=addPoints(recSkin);
%     fv=struct('faces',dim.tri,'vertices',XYZ);
%     if isfield(dim,'triColor'), fv.facevertexcdata=dim.triColor; end,
%     plot_patch(fv,'Skin',h,1);
%   end,
%   if ~isempty(StatEPlotData),
%     [FMax,StatEPlotData]=CalcMaxForce(model,dim,posture,IK(ich).Efforts);
%     plot_efforts(StatEPlotData,h);
%     fprintf(1,'%f\n',FMax);
%   end,
% 
%   drawnow;%pause(0.01);
%   if createAvi, F=getframe(h); mov = addframe(mov,F); end,
%   end,
  
  %on ajoute la posture en cours à la succession de posture déja calculées
  if ifr==1, angsim=posture;
  else, angsim=addPosture(angsim,posture);
  end,
	
	%mise à jour de la barre d'attente
  if ~isequal(modeTrait,'PerKey') & ~isequal(modeTrait,'Posture'),
		try,
		%waitbar(ifr/nFrames,hwait,...
			%['Adaptation module: Inverse Kinematics... Frame ' num2str(ifr) '/' num2str(nFrames)]);
%     fprintf(1,'%4i ',ifr);
% 	  if (ifr/10 == floor(ifr/10)), fprintf(1,'\n'); end,
    catch, if createAvi, mov=close(mov); end, error('Simulation Cancelled'); end,
	end,
end, %ifr
% if ~isequal(modeTrait,'Posture'), fprintf(1,'\r\n'); end,

%%%%%%%%%%%%%%%%%%% si creation d'avi %%%%%%%%%%%%%%%%%%%%%%%%%%%%
if createAvi,
  mov = close(mov);
  [Im,map] = imread('RPx-icone.ico','bmp');
  msgbox('Avi successfully created','RPxSoft message','custom',Im,map);
end,
%%%%%%%%%%%%%%%%%%% si creation d'avi %%%%%%%%%%%%%%%%%%%%%%%%%%%%

if ~isequal(modeTrait,'PerKey') & ~isequal(modeTrait,'Posture'),
  try, 
      %close(hwait); 
  end,
end,

% %%%%%%%%%%% mise à jour de la variable outConv %%%%%%%%%%%%%%%%
% %%%%%%% seule la donnée iteration n'est pas mise à jour %%%%%%%
% joints=fieldnames(model.kinematic);
% for ijt=1:length(joints),
% 	rep.(joints{ijt})=ones(4,4,angref.nFrames);
% end, %ijt
% for ifr=unique([1:10:angsim.nFrames,angsim.nFrames]),
% 	jfr=min(ifr+9,angsim.nFrames);
%     posture=onePosture(angsim,ifr:jfr);
% 	repfr=reconst_mvt(model,dim,posture);
% 	rep=addrep(rep,repfr,ifr:jfr,joints);
% %	disp([num2str(ifr) ' / ' num2str(angsim.nFrames)]);
% end,
% %rep=reconst_mvt(model,dim,angsim);
% outConv.Version='2.0';
% for ich=1:length(IK),
%   outConv.Chains(ich).ChainName=IK(ich).ChainName;
%   for iPr=1:length(IK(ich).Priority),
%     if ~isfield(IK(ich).Priority,'Constraint'), continue, end,
%     Cnt=IK(ich).Priority(iPr).Constraint;
%     for ic=1:length(Cnt),
%       outConv.Chains(ich).Priority(iPr).Effector(ic).Name=Cnt(ic).EndEffector.Name;
%       dims=fieldnames(Cnt(ic).Target);
%       P=reconst_eff(model,dim,angsim,rep,Cnt(ic).EndEffector);
%       for id=1:length(dims),
%         outConv.Chains(ich).Priority(iPr).Effector(ic).Constraint.(dims{id})=...
%           Cnt(ic).Target.(dims{id})(:)-P.(dims{id})(:);
%       end, %id
%     end, %ic
%   end, %iPr
% end, %ich
% %%%%%%%%%%% mise à jour de la variable outConv %%%%%%%%%%%%%%%%
return,
