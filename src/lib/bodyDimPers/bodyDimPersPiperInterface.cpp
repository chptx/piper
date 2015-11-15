#include "bodyDimPersPiperInterface.h"
#include <Eigen/SVD> 

#include <ctime>
#include <cstdlib>
#include <sstream>
#include <memory>
#include "mathtools.h"
#define _USE_MATH_DEFINES
#include <cmath>

#ifdef _OPENMP
#include "omp.h"
#endif

#ifdef WIN32
#ifndef __func__
#define __func__ __FUNCTION__
#endif
#endif

BodyDimPersPiperInterface::BodyDimPersPiperInterface()//:krigingDeformer(nullptr)
{
    _lastTargetDimensionResult = nullptr;
    _srcCtrlPt = std::make_shared<std::vector<VectorXd > >();//<double,Dynamic,Dynamic,ColMajor> >();
    _destCtrlPt = std::make_shared<std::vector<VectorXd > >();

    srcMesh = std::make_shared<MatrixXd>();
    destMesh = std::make_shared<MatrixXd>();
    ctrlPtWeight = std::make_shared<ArrayXd>();
}

BodyDimPersPiperInterface::~BodyDimPersPiperInterface()
{
    _srcCtrlPt->resize(0); 
    _destCtrlPt->resize(0);

    srcMesh->resize(0,0);
    destMesh->resize(0,0); 
    ctrlPtWeight->resize(0);
}


void BodyDimPersPiperInterface::setControlPoints(std::vector<Coord> const& piperSrcCtrlPt)
{
    try{
        if(piperSrcCtrlPt.size()!=0 ){
            _srcCtrlPt->clear();
            _destCtrlPt->clear();
            _srcCtrlPt->resize(piperSrcCtrlPt.size(),VectorXd::Zero(4));
            _destCtrlPt->resize(piperSrcCtrlPt.size(),VectorXd::Zero(4));
                for(int i = 0 ; i < piperSrcCtrlPt.size() ; ++i){
                    _srcCtrlPt->at(i)(0) = piperSrcCtrlPt[i][0];
					_srcCtrlPt->at(i)(1) = piperSrcCtrlPt[i][1];
                    _srcCtrlPt->at(i)(2) = piperSrcCtrlPt[i][2];
                    _srcCtrlPt->at(i)(3) = 1.0;
                } 
        }
    }
    catch(std::bad_alloc e)
    {
            std::string msg("Bad Alloc creating _srcCtrlPt / _destCtrlPt in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
            throw std::runtime_error(msg.c_str());
    }
}

void BodyDimPersPiperInterface::setControlPoints(piper::hbm::FEModel const& model, piper::hbm::SId const& piperSrcCtrlPt)
{
    try{
        if(piperSrcCtrlPt.size()!=0 ){
            _srcCtrlPt->clear();
            _destCtrlPt->clear();
            _srcCtrlPt->resize(piperSrcCtrlPt.size(),VectorXd::Zero(4));
            _destCtrlPt->resize(piperSrcCtrlPt.size(),VectorXd::Zero(4));
          

#ifdef _OPENMP 
            int max_threads = omp_get_max_threads();
#else
            int max_threads = 1;
#endif
            
            std::vector<std::pair<piper::hbm::SId::iterator, piper::hbm::SId::iterator> > chunkSrcCtrlPts;
            std::vector<int> chunkId;
            chunkSrcCtrlPts.reserve(max_threads); 

            size_t chunk_size= piperSrcCtrlPt.size() / max_threads;

            auto cur_iter_srcCtrlPt = piperSrcCtrlPt.begin();

            int id=0;
            for(int i = 0; i < max_threads - 1; ++i)
            {
               auto last_iter_srcCtrlPt = cur_iter_srcCtrlPt;
               std::advance(cur_iter_srcCtrlPt, chunk_size);
               chunkSrcCtrlPts.push_back(std::make_pair(last_iter_srcCtrlPt, cur_iter_srcCtrlPt));
               chunkId.push_back(id);
               id+=chunk_size;
            }
            chunkSrcCtrlPts.push_back(std::make_pair(cur_iter_srcCtrlPt, piperSrcCtrlPt.end()));
            chunkId.push_back(id);


            #pragma omp parallel shared(chunkSrcCtrlPts)
            {
                #pragma omp for schedule(dynamic) 
                for(int k=0; k < max_threads; ++k){
                    int i=chunkId[k];
                    for(auto it = chunkSrcCtrlPts[k].first; it != chunkSrcCtrlPts[k].second ; ++i, ++it){
                        _srcCtrlPt->at(i)(0) = model.getNode(*it).getCoordX();
                        _srcCtrlPt->at(i)(1) = model.getNode(*it).getCoordY();
                        _srcCtrlPt->at(i)(2) = model.getNode(*it).getCoordZ();
                        _srcCtrlPt->at(i)(3) = 1.0;
                    }
                }
            }
        }
    }
    catch(std::bad_alloc e)
    {
            std::string msg("Bad Alloc creating _srcCtrlPt / _destCtrlPt in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
            throw std::runtime_error(msg.c_str());
    }
    
}

void BodyDimPersPiperInterface::init(piper::hbm::HumanBodyModel const& model, std::shared_ptr<BodyDimensionDataBase> bodyDimDBPtr){
    _bodyDimDB=bodyDimDBPtr;
    _bodyDimDB->_conv.outputLengthUnit= model.metadata().lengthUnit(); // lengthUnitArg.getValue();//std::string("mm");
    _bodyDimDB->_conv.outputWeightUnit=std::string("kg"); //TODOThomasD : ajouter ces unit au modele HBM
	_bodyDimDB->_conv.outputAgeUnit=std::string("month"); //TODOThomasD : ajouter ces unit au modele HBM

	*_destCtrlPt = *_srcCtrlPt; //TODOThomasD : deplacer cette copie dans la boucle parallelise lors de setctrlpt
	_bodyGraph._ctrlPtSrcCoordsVecPtr = _srcCtrlPt;
    _bodyGraph._ctrlPtTargetCoordsVecPtr = _destCtrlPt;
   
    //TEMP BIG DEMO HACK
    if(_srcCtrlPt->size()!=204){
        throw std::runtime_error("[ERROR] The module is for now only designed to work with the 204  ctrl points set provided along with the model.");
    }
   
    _metadata.mapPtIdsToLandmarks(_bodyGraph.m_landmarkNameIds);
    _metadata.mapPtIdsToEntities(_bodyGraph.m_entitiesCtrlPtIds);

    createGraph();
}

void BodyDimPersPiperInterface::createGraph(){
    //faire une fonction qui tente d'ajouter l'entite/dimension a l'arbre et qui retourne une erreur si le landmark n'existe pas

    BodyGraphNode& n_trunk = _bodyGraph.addNode(*_bodyGraph._root,_metadata.TRUNK->first,"SITTING_SURFACE_ORIGIN",false);
    //entitydim child of trunk
    BodyGraphNode& n_spine = _bodyGraph.addNode(n_trunk,_metadata.SPINE->first,"SITTING_SURFACE_ORIGIN",false);
    BodyGraphNode& n_spinecentroids = _bodyGraph.addNode(n_trunk,_metadata.SPINE_CENTROIDS->first,"SITTING_SURFACE_ORIGIN",false);
    BodyGraphNode& n_headheight = _bodyGraph.addNode(n_trunk,_metadata.HEAD_HEIGHT->first,"HEAD_ORIGIN",true);
    BodyGraphNode& n_head = _bodyGraph.addNode(n_headheight,_metadata.HEAD->first,"HEAD_ORIGIN",false);

    // au final fabien applique un scale sur toutes les dim pour trunk et ne l'applique pas sur les child du trunk (sauf les jambes ??), donc on fait pareil au moins dans un premier temps
    // et donc les elements deviennent orphan child
    BodyGraphNode& n_neck = _bodyGraph.addNode(n_trunk,_metadata.NECK->first,"NECK_CIRCUMFERENCE_CENTER",true); //premier vrai questionnement sur la méthode : doit on scaler les points de la circonference avec le spine ou pas ? => le scale de spine doit il vraiment etre selon Y ? et aussi par rapport à orphan ou pas 
    BodyGraphNode& n_thorax = _bodyGraph.addNode(n_trunk,_metadata.THORAX->first,"CHEST_DEPTH_POSTERIOR",true); //revoir le centre de ces points transformation car il faut en faire faire comme fabien et utiliser une projection d'un point de la colone dans le plan afin de centrer la transformation sur la colone ? d'ailleurs pas sur que ce soit vrai ??
    BodyGraphNode& n_waist = _bodyGraph.addNode(n_trunk,_metadata.WAIST->first,"WAIST_DEPTH_POSTERIOR",true);
    BodyGraphNode& n_pelvis = _bodyGraph.addNode(n_trunk,_metadata.PELVIS->first,"BUTTOCK_DEPTH_POSTERIOR",true);
    BodyGraphNode& n_shoulderheight = _bodyGraph.addNode(n_trunk,_metadata.SHOULDER_HEIGHT->first,"SITTING_SURFACE_ORIGIN",true); 
    BodyGraphNode& n_shoulder = _bodyGraph.addNode(n_shoulderheight,_metadata.SHOULDER->first,"SHOULDER_ORIGIN",false); 
    BodyGraphNode& n_rightupperleg = _bodyGraph.addNode(n_trunk,_metadata.RIGHT_UPPER_LEG->first,"RIGHT_LEG_ORIGIN",true); // revoir ce que fait fabien avec les legs et le rapport entre buttock depth et knee height ?? et surtout voir si la hauteur et la profondeur de positionnement de ce point de leg  origin ne devrait pas etre dependant du scale sur le pelvis 
    BodyGraphNode& n_leftupperleg = _bodyGraph.addNode(n_trunk,_metadata.LEFT_UPPER_LEG->first,"LEFT_LEG_ORIGIN",true); // revoir ce que fait fabien avec les legs et le rapport entre buttock depth et knee height ?? et surtout voir si la hauteur et la profondeur de positionnement de ce point de leg  origin ne devrait pas etre dependant du scale sur le pelvis 
                
    // il faudra revoir la transformation de cette entitedim, notamment verifier que ce ne serait pas plutot un truc du type standing height - sitting height - knee height = tigh length
    BodyGraphNode& n_righttigh = _bodyGraph.addNode(n_rightupperleg,_metadata.RIGHT_THIGH->first,"RIGHT_LEG_ORIGIN",true); //reverifier si la longueur de la tigh n'existe pas qqpart ? et si ce n'est pas le parent de tight circumference
    BodyGraphNode& n_lefttigh = _bodyGraph.addNode(n_leftupperleg,_metadata.LEFT_THIGH->first,"LEFT_LEG_ORIGIN",true); //attention, le centre du scale devrait plutot etre barycentre des points de circumference : => faut il utiliser une autre origine ou un autre graphnode pour positionner la transfo de tigh correctement ?
                
    BodyGraphNode& n_righttighcircum = _bodyGraph.addNode(n_righttigh,_metadata.RIGHT_THIGH_CIRCUMFERENCE->first,"RIGHT_LEG_ORIGIN",false); //reverifier si la longueur de la tigh n'existe pas qqpart ? et si ce n'est pas le parent de tight circumference
    BodyGraphNode& n_lefttighcircum = _bodyGraph.addNode(n_lefttigh,_metadata.LEFT_THIGH_CIRCUMFERENCE->first,"LEFT_LEG_ORIGIN",false); //attention, le centre du scale devrait plutot etre barycentre des points de circumference : => faut il utiliser une autre origine ou un autre graphnode pour positionner la transfo de tigh correctement ?

    BodyGraphNode& n_righknee = _bodyGraph.addNode(n_rightupperleg,_metadata.RIGHT_KNEE->first,"RIGHT_MIDPATELLA_LANDMARK",true);
    BodyGraphNode& n_leftknee = _bodyGraph.addNode(n_leftupperleg,_metadata.LEFT_KNEE->first,"LEFT_MIDPATELLA_LANDMARK",true);

    BodyGraphNode& n_rightkneeheight = _bodyGraph.addNode(n_rightupperleg,_metadata.RIGHT_KNEE_HEIGHT->first,"RIGHT_MIDPATELLA_LANDMARK",true);
    BodyGraphNode& n_leftkneeheight = _bodyGraph.addNode(n_leftupperleg,_metadata.LEFT_KNEE_HEIGHT->first,"LEFT_MIDPATELLA_LANDMARK",true);
                            
    BodyGraphNode& n_rightupperlegcircumference = _bodyGraph.addNode(n_righttigh,_metadata.RIGHT_UPPER_LEG_CIRCUMFERENCE->first,"RIGHT_UPPER_LEG_CIRCUMFERENCE_ORIGIN",false); //verifier que cette origine ne serait pas plutot le centre de gravite des point de la circonference plutot que ce point a l'exterieur ?
    BodyGraphNode& n_leftupperlegcircumference = _bodyGraph.addNode(n_lefttigh,_metadata.LEFT_UPPER_LEG_CIRCUMFERENCE->first,"LEFT_UPPER_LEG_CIRCUMFERENCE_ORIGIN",false); //verifier que cette origine ne serait pas plutot le centre de gravite des point de la circonference plutot que ce point a l'exterieur ?

    BodyGraphNode& n_rightcalf = _bodyGraph.addNode(n_rightkneeheight,_metadata.RIGHT_CALF->first,"RIGHT_CALF_LANDMARK",true); //verifier si on ne peut pas plutot prendre une meilleure origine = centre du barycentre de la circonfrerence
    BodyGraphNode& n_leftcalf = _bodyGraph.addNode(n_leftkneeheight,_metadata.LEFT_CALF->first,"LEFT_CALF_LANDMARK",true); //verifier si on ne peut pas plutot prendre une meilleure origine = centre du barycentre de la circonfrerence

    BodyGraphNode& n_rightankle = _bodyGraph.addNode(n_rightkneeheight,_metadata.RIGHT_ANKLE->first,"RIGHT_ANKLE_LANDMARK",true); //verifier si on ne peut pas plutot prendre une meilleure origine = centre du barycentre de la circonfrerence
    BodyGraphNode& n_leftankle = _bodyGraph.addNode(n_leftkneeheight,_metadata.LEFT_ANKLE->first,"LEFT_ANKLE_LANDMARK",true); //verifier si on ne peut pas plutot prendre une meilleure origine = centre du barycentre de la circonfrerence

    BodyGraphNode& n_rightfoot = _bodyGraph.addNode(n_rightkneeheight,_metadata.RIGHT_FOOT->first,"RIGHT_EEL",true); //verifier si on ne peut pas plutot prendre une meilleure origine = centre du barycentre de la circonfrerence
    BodyGraphNode& n_leftfoot = _bodyGraph.addNode(n_leftkneeheight,_metadata.LEFT_FOOT->first,"LEFT_EEL",true); //verifier si on ne peut pas plutot prendre une meilleure origine = centre du barycentre de la circonfrerence

    BodyGraphNode& n_rightarm = _bodyGraph.addNode(n_shoulder,_metadata.RIGHT_ARM->first,"RIGHT_ACROMIALE_LANDMARK",true);
    BodyGraphNode& n_leftarm = _bodyGraph.addNode(n_shoulder,_metadata.LEFT_ARM->first,"LEFT_ACROMIALE_LANDMARK",true);

    BodyGraphNode& n_rightbiceps = _bodyGraph.addNode(n_rightarm,_metadata.RIGHT_BICEPS->first,"RIGHT_BICEPS_LANDMARK",true);
    BodyGraphNode& n_leftbiceps = _bodyGraph.addNode(n_leftarm,_metadata.LEFT_BICEPS->first,"LEFT_BICEPS_LANDMARK",true);

    BodyGraphNode& n_rightelbow = _bodyGraph.addNode(n_rightarm,_metadata.RIGHT_ELBOW->first,"RIGHT_ELBOW_TIP",true);
    BodyGraphNode& n_leftelbow = _bodyGraph.addNode(n_leftarm,_metadata.LEFT_ELBOW->first,"LEFT_ELBOW_TIP",true);

    BodyGraphNode& n_rightarmpit = _bodyGraph.addNode(n_shoulder,_metadata.RIGHT_ARMPIT->first,"RIGHT_ACROMIALE_LANDMARK",true); //encore : l'origine de la transformation est certainement plutot le barycentre de la circonference 
    BodyGraphNode& n_leftarmpit = _bodyGraph.addNode(n_shoulder,_metadata.LEFT_ARMPIT->first,"LEFT_ACROMIALE_LANDMARK",true);//encore : l'origine de la transformation est certainement plutot le barycentre de la circonference 
                
    //verifier que radiale landmark et les stylion landmark sont bien redimensionnes par les parents respectifs : arm et forearm

    BodyGraphNode& n_rightforearm = _bodyGraph.addNode(n_rightelbow,_metadata.RIGHT_FOREARM->first,"RIGHT_RADIALE_LANDMARK",true); //reverifier si cette dimension anatomique existe et si on est capable de calculer ca ??
    BodyGraphNode& n_leftforearm = _bodyGraph.addNode(n_leftelbow,_metadata.LEFT_FOREARM->first,"LEFT_RADIALE_LANDMARK",true);

    BodyGraphNode& n_rightforearmcircumference = _bodyGraph.addNode(n_rightforearm,_metadata.RIGHT_FOREARM_CIRCUMFERENCE->first,"RIGHT_FOREARM_LANDMARK",true); //encore : l'origine de la transformation est certainement plutot le barycentre de la circonference 
    BodyGraphNode& n_leftforearmcircumference = _bodyGraph.addNode(n_leftforearm,_metadata.LEFT_FOREARM_CIRCUMFERENCE->first,"LEFT_FOREARM_LANDMARK",true); //encore : l'origine de la transformation est certainement plutot le barycentre de la circonference 

    BodyGraphNode& n_righthand = _bodyGraph.addNode(n_rightforearm,_metadata.RIGHT_HAND->first,"RIGHT_WRIST_LANDMARK",true);
    BodyGraphNode& n_lefthand = _bodyGraph.addNode(n_leftforearm,_metadata.LEFT_HAND->first,"LEFT_WRIST_LANDMARK",true);

    BodyGraphNode& n_rightwrist = _bodyGraph.addNode(n_rightforearm,_metadata.RIGHT_WRIST->first,"RIGHT_STYLION_LANDMARK",true);
    BodyGraphNode& n_leftwrist = _bodyGraph.addNode(n_leftforearm,_metadata.LEFT_WRIST->first,"LEFT_STYLION_LANDMARK",true);
}

void BodyDimPersPiperInterface::queryDB(std::string subjectType, bool use_percentile, bool isTransformAbsolute, std::string equationName, std::vector<std::pair<std::string,double > >& valuesVect, std::vector<std::pair<std::string,double > >& initialValuesVect  ){
    _lastTargetDimensionResult=nullptr;
    //subject type exists in db
    if(_bodyDimDB->m_subjects.find(subjectType)!=_bodyDimDB->m_subjects.end()){ //TODOThomasD : use tolower when creating db and here
        BodyDimensionDataBase::Subject &subject = _bodyDimDB->m_subjects.at(subjectType);
	    if(use_percentile){
            //TODOThomasD : compute values out of percentile - see how gebod does
            //and replace the values vec with it ?
	    }
	    else{
            //maybe do nothing ?
        }
        //equation exists in database
        if(subject.m_equations.find(equationName)!=subject.m_equations.end()){
            //TODOThomasD : make smthg easier for multiple variables
            BodyDimensionDataBase::Equation &equation = subject.m_equations.at(equationName);
                                    
            if(isTransformAbsolute){
                equation.computeDimensions(valuesVect);
            }
            else
            {
                equation.computeDimensions(initialValuesVect, valuesVect);
            }
            _lastTargetDimensionResult= &equation.m_dimensionTargetResult;
        }
        else
            throw std::runtime_error("BodyDimension DataBase does not contain input equation "+equationName);
    }
    else
        throw std::runtime_error("BodyDimension DataBase does not contain input subject "+subjectType);

}

void BodyDimPersPiperInterface::generateTransformations(std::string subjectType, bool isTransformAbsolute, bool isPosSeated){
    //reset target 
    *_bodyGraph._ctrlPtTargetCoordsVecPtr=*_bodyGraph._ctrlPtSrcCoordsVecPtr;

    //subjectType

    if(isTransformAbsolute){
        if(isPosSeated){
            //TODOThomas : faire des fonction : verifie que les ids (landmark et dimension) existent + genere les calculs + 
            // mets a jour le bon bodygraphnode
            
            //cosmetic pointers to write more readable code
            auto coords = _bodyGraph._ctrlPtSrcCoordsVecPtr;
            auto destCoords = _bodyGraph._ctrlPtTargetCoordsVecPtr;
            std::map<std::string,unsigned int>& landmark = _bodyGraph.m_landmarkNameIds;
            

            //------------------seated height--------------------
            //pour être plus fidele à la définition, il faudrait prendre la plan de sitting surface (a definir par landmark) + la longueur projetee sur la normale de ce plan entre le plan et "top of the head"("vertical distance")
            //dans un premier temps on reste sur les approximations faite par fabien
            //computing initial distance = distance from the source control point
            // TODOThomas : Absolument calculer la transformation dans le repere local lie au bassin et plus dans le repere global sur xyz ? voir si c'est pertinent quand on scale toutes les dimensions..
            // EN FAIT NON => (c'est juste necessaire si on calcule la projection de la longueur sur le vecteur normal au plan hz (sittingplane) mais pas necessaire ici puisqu'on calcule la distance entre 2 pt et qu'on resize toutes les dim
			

            //------------------<seated height
            MatrixXd points4(4,3);
            MatrixXd base(3,3);
            Vector3d v1(3),v2(3),v3(3);
            std::shared_ptr<VectorXd> planeNormal = std::make_shared<VectorXd>(VectorXd::Zero(3));
            std::shared_ptr<VectorXd> circleCenter = std::make_shared<VectorXd>(VectorXd::Zero(3));
            std::shared_ptr<MatrixXd> projectedPoints = std::make_shared<MatrixXd>(5,3);
            std::shared_ptr<MatrixXd> projectedPoints4 = std::make_shared<MatrixXd>(4,3);
            MatrixXd points(5,3);
            double D;
            double R;
            double radius;

            points4<<coords->at(landmark.at("SITTING_PLANE_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("SITTING_PLANE_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("SITTING_PLANE_LEFT")).topRows(3).transpose(),coords->at(landmark.at("SITTING_PLANE_POSTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            VectorXd vec =  coords->at(landmark.at("HEAD_ORIGIN"))-coords->at(landmark.at("SITTING_SURFACE_ORIGIN"));
            vec.row(3)<<1;

            double length = abs(planeNormal->dot(vec.topRows(3)) / planeNormal->norm());
			std::cout<<"length : "<<length<<std::endl;
			std::cout<<"planenormal : "<<std::endl<<(*planeNormal)<<std::endl;
            v1 = (planeNormal->normalized());
			std::cout<<"v1 : "<<std::endl<<v1<<std::endl;
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = (v1).cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
             _bodyGraph.getNode(_metadata.TRUNK->first)->setFrame(base);
             _bodyGraph.getNode(_metadata.TRUNK->first)->recomputeMatricesNPointsLocalCoord();
            MatrixXd transform = MatrixXd::Identity(4,4);
            //ratio coming from Fabien's script with no more explanation.
            double scale_factor = (_lastTargetDimensionResult->at("SEATED_HEIGHT") - 0.7605 * _lastTargetDimensionResult->at("HEAD_TO_CHIN_HEIGHT")) / length;

            transform.diagonal().topRows(3)<<scale_factor,scale_factor,scale_factor; 
            
            _bodyGraph.getNode(_metadata.TRUNK->first)->setTransform(transform);
            //-----------------seated height/>
			
            //--------------<headheight--------------
            points4<<coords->at(landmark.at("FRANKFORT_PLANE_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("FRANKFORT_PLANE_POSTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("FRANKFORT_PLANE_LEFT")).topRows(3).transpose(),coords->at(landmark.at("FRANKFORT_PLANE_ANTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = v1.cross(v2);
                                                                        
            base<<v1,v2.normalized(),v3.normalized();
             _bodyGraph.getNode(_metadata.HEAD_HEIGHT->first)->setFrame(base);
             _bodyGraph.getNode(_metadata.HEAD_HEIGHT->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            vec =  coords->at(landmark.at("HEAD_TOP"))-coords->at(landmark.at("HEAD_MENTON_LANDMARK"));
            vec.row(3)<<1;
            length = abs(planeNormal->dot(vec.topRows(3)) / planeNormal->norm());


            scale_factor = _lastTargetDimensionResult->at("HEAD_TO_CHIN_HEIGHT") / length;
            transform.diagonal().row(0)<<scale_factor; 
             _bodyGraph.getNode(_metadata.HEAD_HEIGHT->first)->setTransform(transform);
            //--------------headheight />-------------

            //--------------<head--------------
            points4<<coords->at(landmark.at("HEAD_MAXIMUM_HZ_BREADTH_ABOVE_EAR_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("HEAD_OCCIPUT")).topRows(3).transpose(),
                coords->at(landmark.at("HEAD_MAXIMUM_HZ_BREADTH_ABOVE_EAR_LEFT")).topRows(3).transpose(),coords->at(landmark.at("HEAD_GLABELLA_LANDMARK")).topRows(3).transpose();
            //utiliser les projections des occiput / glabella / breadth right left dans le plan et pas la projection de frankfort plane pour etre indep de ce second jeux de point
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = v1.cross(v2);
                                                                        
            base<<v1,v2.normalized(),v3.normalized();
             _bodyGraph.getNode(_metadata.HEAD->first)->setFrame(base);
             _bodyGraph.getNode(_metadata.HEAD->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            vec.topRows(3) =  projectedPoints4->row(0) - projectedPoints4->row(2);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();


            scale_factor = _lastTargetDimensionResult->at("HEAD_BREADTH") / length;
            transform.diagonal().row(1)<<scale_factor; 

            vec.topRows(3) =  projectedPoints4->row(3) - projectedPoints4->row(1);
            vec.row(3)<<1;
            length = abs(v3.dot(vec.topRows(3))/v3.norm());


            scale_factor = _lastTargetDimensionResult->at("HEAD_LENGTH") / length;
            transform.diagonal().row(2)<<scale_factor; 
                                    

             _bodyGraph.getNode(_metadata.HEAD->first)->setTransform(transform);
            //--------------head />-------------
            
            //---------------<rightbiceps circumference----------------
            points<<coords->at(landmark.at("RIGHT_BICEPS_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_BICEPS_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_BICEPS_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_BICEPS_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_BICEPS_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_BICEPS->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_BICEPS->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("BICEPS_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_BICEPS->first)->setTransform(transform);
            //---------------rightbiceps circumference/>----------------

            //---------------<leftbiceps circumference----------------
            points<<coords->at(landmark.at("LEFT_BICEPS_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_BICEPS_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_BICEPS_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_BICEPS_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_BICEPS_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_BICEPS->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_BICEPS->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("BICEPS_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_BICEPS->first)->setTransform(transform);
            //---------------leftbiceps circumference/>----------------

            //---------------<neck circumference-------------------
            points<<coords->at(landmark.at("NECK_LANDMARK_FRONTAL_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("NECK_LANDMARK_MEDIASAGITAL_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("NECK_LANDMARK_FRONTAL_LEFT")).topRows(3).transpose(),coords->at(landmark.at("NECK_LANDMARK_MEDIASAGITAL_POSTERIOR")).topRows(3).transpose(),coords->at(landmark.at("NECK_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.NECK->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.NECK->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("NECK_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.NECK->first)->setTransform(transform);
            //---------------neck circumference/>------------------
            std::cout<<"neck"<<std::endl;

            //---------------<rightelbow circumference-------------
            points<<coords->at(landmark.at("RIGHT_ELBOW_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_ELBOW_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_ELBOW_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_ELBOW_TIP")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_ELBOW_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_ELBOW->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_ELBOW->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("ELBOW_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_ELBOW->first)->setTransform(transform);
            //--------------rightelbow circumference/>-------------
            std::cout<<"rightelbow"<<std::endl;
            //---------------<leftelbow circumference-------------
            points<<coords->at(landmark.at("LEFT_ELBOW_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_ELBOW_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_ELBOW_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_ELBOW_TIP")).topRows(3).transpose(),coords->at(landmark.at("LEFT_ELBOW_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_ELBOW->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_ELBOW->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("ELBOW_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_ELBOW->first)->setTransform(transform);
            //--------------leftelbow circumference/>-------------
            std::cout<<"leftelbow"<<std::endl;
            //---------------<rightforearm circumference-------------
            points<<coords->at(landmark.at("RIGHT_FOREARM_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_FOREARM_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_FOREARM_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_FOREARM_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_FOREARM_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_FOREARM_CIRCUMFERENCE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_FOREARM_CIRCUMFERENCE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("FOREARM_CIRCUMFERENCE")  / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_FOREARM_CIRCUMFERENCE->first)->setTransform(transform);
            //--------------rightforearm circumference/>-------------
            std::cout<<"rightforearm"<<std::endl;
            //---------------<leftforearm circumference-------------
            points<<coords->at(landmark.at("LEFT_FOREARM_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_FOREARM_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_FOREARM_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_FOREARM_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_FOREARM_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_FOREARM_CIRCUMFERENCE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_FOREARM_CIRCUMFERENCE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("FOREARM_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_FOREARM_CIRCUMFERENCE->first)->setTransform(transform);
            //--------------leftforearm circumference/>-------------
            std::cout<<"leftforearm"<<std::endl;
            //---------------<rightwrist circumference-------------
            points<<coords->at(landmark.at("RIGHT_WRIST_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_WRIST_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_WRIST_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_WRIST_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_WRIST_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_WRIST->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_WRIST->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("WRIST_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_WRIST->first)->setTransform(transform);
            //--------------rightwrist circumference/>-------------
            std::cout<<"rightwrist"<<std::endl;
            //---------------<leftwrist circumference-------------
            points<<coords->at(landmark.at("LEFT_WRIST_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_WRIST_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_WRIST_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_WRIST_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_WRIST_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_WRIST->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_WRIST->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("WRIST_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_WRIST->first)->setTransform(transform);
            //--------------leftwrist circumference/>-------------
            std::cout<<"leftwrist"<<std::endl;
            //---------------<rightthigh circumference-------------
            points<<coords->at(landmark.at("RIGHT_THIGH_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_THIGH_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_THIGH_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_LEG_ORIGIN")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_THIGH_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_THIGH_CIRCUMFERENCE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_THIGH_CIRCUMFERENCE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("THIGH_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_THIGH_CIRCUMFERENCE->first)->setTransform(transform);
            //--------------rightthigh circumference/>-------------
            std::cout<<"rightthigh"<<std::endl;
            //---------------<leftthigh circumference-------------
            points<<coords->at(landmark.at("LEFT_THIGH_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_THIGH_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_THIGH_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_LEG_ORIGIN")).topRows(3).transpose(),coords->at(landmark.at("LEFT_THIGH_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_THIGH_CIRCUMFERENCE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_THIGH_CIRCUMFERENCE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("THIGH_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_THIGH_CIRCUMFERENCE->first)->setTransform(transform);
            //--------------leftthigh circumference/>-------------
            std::cout<<"leftthigh"<<std::endl;

            //---------------<rightupperleg circumference-------------
            points<<coords->at(landmark.at("RIGHT_UPPER_LEG_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_UPPER_LEG_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_UPPER_LEG_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_UPPER_LEG_CIRCUMFERENCE_ORIGIN")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_UPPER_LEG_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_UPPER_LEG_CIRCUMFERENCE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_UPPER_LEG_CIRCUMFERENCE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("UPPER_LEG_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_UPPER_LEG_CIRCUMFERENCE->first)->setTransform(transform);
            //--------------rightupperleg circumference/>-------------
            std::cout<<"rightupperleg"<<std::endl;
            //---------------<leftupperleg circumference-------------
            points<<coords->at(landmark.at("LEFT_UPPER_LEG_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_UPPER_LEG_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_UPPER_LEG_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_UPPER_LEG_CIRCUMFERENCE_ORIGIN")).topRows(3).transpose(),coords->at(landmark.at("LEFT_UPPER_LEG_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_UPPER_LEG_CIRCUMFERENCE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_UPPER_LEG_CIRCUMFERENCE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("UPPER_LEG_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_UPPER_LEG_CIRCUMFERENCE->first)->setTransform(transform);
            //--------------leftupperleg circumference/>-------------
            std::cout<<"leftupperleg"<<std::endl;

            //---------------<rightknee circumference-------------
            points<<coords->at(landmark.at("RIGHT_KNEE_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_KNEE_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_KNEE_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_SUPRAPATELLA_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_KNEE_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_KNEE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_KNEE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("KNEE_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_KNEE->first)->setTransform(transform);
            //--------------rightknee circumference/>-------------
            std::cout<<"rightknee"<<std::endl;

            //---------------<leftknee circumference-------------
            points<<coords->at(landmark.at("LEFT_KNEE_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_KNEE_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_KNEE_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_SUPRAPATELLA_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_KNEE_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_KNEE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_KNEE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("KNEE_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_KNEE->first)->setTransform(transform);
            //--------------leftknee circumference/>-------------
            std::cout<<"leftknee"<<std::endl;
            //---------------<rightcalf circumference-------------
            points<<coords->at(landmark.at("RIGHT_CALF_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_CALF_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_CALF_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_CALF_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_CALF_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_CALF->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_CALF->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("CALF_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_CALF->first)->setTransform(transform);
            //--------------rightcalf circumference/>-------------
            std::cout<<"rightcalf"<<std::endl;
            //---------------<leftcalf circumference-------------
            points<<coords->at(landmark.at("LEFT_CALF_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_CALF_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_CALF_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_CALF_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_CALF_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_CALF->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_CALF->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("CALF_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_CALF->first)->setTransform(transform);
            //--------------leftcalf circumference/>-------------
            std::cout<<"leftcalf"<<std::endl;

            //---------------<rightankle circumference-------------
            points<<coords->at(landmark.at("RIGHT_ANKLE_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_ANKLE_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_ANKLE_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_ANKLE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_ANKLE_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_ANKLE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_ANKLE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("ANKLE_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_ANKLE->first)->setTransform(transform);
            //--------------rightankle circumference/>-------------
            std::cout<<"rightankle"<<std::endl;

            //---------------<leftankle circumference-------------
            points<<coords->at(landmark.at("LEFT_ANKLE_CIRCUMFERENCE1")).topRows(3).transpose(),coords->at(landmark.at("LEFT_ANKLE_CIRCUMFERENCE2")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_ANKLE_CIRCUMFERENCE3")).topRows(3).transpose(),coords->at(landmark.at("LEFT_ANKLE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_ANKLE_CIRCUMFERENCE_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(0) - projectedPoints->bottomRows(1)).transpose();
            v3 = v1.cross(v2);
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_ANKLE->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_ANKLE->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = _lastTargetDimensionResult->at("ANKLE_CIRCUMFERENCE") / ( 2*M_PI*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_ANKLE->first)->setTransform(transform);
            //--------------LEFTankle circumference/>-------------
            std::cout<<"LEFTankle"<<std::endl;

            //---------------<right arm-------------
            vec = (coords->at(landmark.at("RIGHT_ACROMIALE_LANDMARK")) - coords->at(landmark.at("RIGHT_RADIALE_LANDMARK")));
            MatrixXd frameMat(4,4);
			scale_factor = (_lastTargetDimensionResult->at("SHOULDER_TO_ELBOW_LENGTH") -  _lastTargetDimensionResult->at("ELBOW_CIRCUMFERENCE") / ( 2*M_PI )) / vec.topRows(3).norm();

            Eigen::Transform<double,3,TransformTraits::Projective> t1(Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1)));
            Eigen::Transform<double,3,TransformTraits::Projective> t2(Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0)));

            frameMat=(t1*t2).matrix();

            _bodyGraph.getNode(_metadata.RIGHT_ARM->first)->setFrame(frameMat.topLeftCorner(3,3));
            _bodyGraph.getNode(_metadata.RIGHT_ARM->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);

            transform.diagonal().topRows(3)<<scale_factor,1,1;
            

            _bodyGraph.getNode(_metadata.RIGHT_ARM->first)->setTransform(transform);
            //--------------right arm/>-------------

            //---------------<LEFT arm-------------
            vec = (coords->at(landmark.at("LEFT_ACROMIALE_LANDMARK")) - coords->at(landmark.at("LEFT_RADIALE_LANDMARK")));
            
			scale_factor = (_lastTargetDimensionResult->at("SHOULDER_TO_ELBOW_LENGTH")-  _lastTargetDimensionResult->at("ELBOW_CIRCUMFERENCE") / ( 2*M_PI )) / vec.topRows(3).norm();

            t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
            t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

            frameMat=(t1*t2).matrix();

            _bodyGraph.getNode(_metadata.LEFT_ARM->first)->setFrame(frameMat.topLeftCorner(3,3));
            _bodyGraph.getNode(_metadata.LEFT_ARM->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);

            transform.diagonal().topRows(3)<<scale_factor,1,1;

            _bodyGraph.getNode(_metadata.LEFT_ARM->first)->setTransform(transform);
            //--------------left arm/>-------------
            
            //---------------<right forearm-------------
            vec = (coords->at(landmark.at("RIGHT_RADIALE_LANDMARK")) - coords->at(landmark.at("RIGHT_STYLION_LANDMARK")));
            VectorXd vec2 = (coords->at(landmark.at("RIGHT_WRIST_LANDMARK")) - coords->at(landmark.at("RIGHT_DACTYLION")));
            vec.row(3)<<1; vec2.row(3)<<1;
            
            length = vec.topRows(3).norm()+vec2.topRows(3).norm();
            scale_factor = (_lastTargetDimensionResult->at("FOREARM-HAND_LENGTH")-  _lastTargetDimensionResult->at("ELBOW_CIRCUMFERENCE") / ( 2*M_PI ))  / length;

            t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
            t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

            frameMat=(t1*t2).matrix();
            _bodyGraph.getNode(_metadata.RIGHT_FOREARM->first)->setFrame(frameMat.topLeftCorner(3,3));
            _bodyGraph.getNode(_metadata.RIGHT_FOREARM->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.RIGHT_FOREARM->first)->setTransform(transform);

            t1=Eigen::AngleAxis<double>(atan(vec2.y()/vec2.x()),Vector3d(0,0,1));
            t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec2).z()/(t1.matrix().inverse()*vec2).x()),Vector3d(0,1,0));

            frameMat=(t1*t2).matrix();
            _bodyGraph.getNode(_metadata.RIGHT_HAND->first)->setFrame(frameMat.topLeftCorner(3,3));
            _bodyGraph.getNode(_metadata.RIGHT_HAND->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.RIGHT_HAND->first)->setTransform(transform);
            //--------------right forearm/>-------------
            

            //---------------<left forearm-------------
            vec = (coords->at(landmark.at("LEFT_RADIALE_LANDMARK")) - coords->at(landmark.at("LEFT_STYLION_LANDMARK")));
            vec2 = (coords->at(landmark.at("LEFT_WRIST_LANDMARK")) - coords->at(landmark.at("LEFT_DACTYLION")));
            vec.row(3)<<1; vec2.row(3)<<1;
            
            length = vec.topRows(3).norm()+vec2.topRows(3).norm();
            scale_factor =( _lastTargetDimensionResult->at("FOREARM-HAND_LENGTH")-  _lastTargetDimensionResult->at("ELBOW_CIRCUMFERENCE") / ( 2*M_PI ))  / length;

            t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
            t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

            frameMat=(t1*t2).matrix();
            _bodyGraph.getNode(_metadata.LEFT_FOREARM->first)->setFrame(frameMat.topLeftCorner(3,3));
            _bodyGraph.getNode(_metadata.LEFT_FOREARM->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.LEFT_FOREARM->first)->setTransform(transform);

            t1=Eigen::AngleAxis<double>(atan(vec2.y()/vec2.x()),Vector3d(0,0,1));
            t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec2).z()/(t1.matrix().inverse()*vec2).x()),Vector3d(0,1,0));

            frameMat=(t1*t2).matrix();
            _bodyGraph.getNode(_metadata.LEFT_HAND->first)->setFrame(frameMat.topLeftCorner(3,3));
            _bodyGraph.getNode(_metadata.LEFT_HAND->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.LEFT_HAND->first)->setTransform(transform);
            //--------------left forearm/>-------------

            //---------------<right upperleg-------------
           vec = ( coords->at(landmark.at("RIGHT_SUPRAPATELLA_LANDMARK")) - coords->at(landmark.at("RIGHT_LEG_ORIGIN")));
           vec.row(3)<<1; vec2.row(3)<<1; 
        
            length = vec.topRows(3).norm();
			scale_factor = (_lastTargetDimensionResult->at("STANDING_HEIGHT")-_lastTargetDimensionResult->at("SEATED_HEIGHT")+_lastTargetDimensionResult->at("BUTTOCK_DEPTH")/2-_lastTargetDimensionResult->at("BUTTOCK_DEPTH")/2-_lastTargetDimensionResult->at("KNEE_HEIGHT_SEATED")) / length;
           
           t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
           t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

           frameMat=(t1*t2).matrix();

           _bodyGraph.getNode(_metadata.RIGHT_UPPER_LEG->first)->setFrame(frameMat.topLeftCorner(3,3));

            _bodyGraph.getNode(_metadata.RIGHT_UPPER_LEG->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);

            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.RIGHT_UPPER_LEG->first)->setTransform(transform);
            //--------------right upperleg/>-------------


            //---------------<left upperleg-------------
            vec = ( coords->at(landmark.at("LEFT_SUPRAPATELLA_LANDMARK")) - coords->at(landmark.at("LEFT_LEG_ORIGIN")));
            vec.row(3)<<1; vec2.row(3)<<1; 
            
        
            length = vec.topRows(3).norm();
			scale_factor = (_lastTargetDimensionResult->at("STANDING_HEIGHT")-_lastTargetDimensionResult->at("SEATED_HEIGHT")+_lastTargetDimensionResult->at("BUTTOCK_DEPTH")/2-_lastTargetDimensionResult->at("BUTTOCK_DEPTH")/2-_lastTargetDimensionResult->at("KNEE_HEIGHT_SEATED")) / length;
           
            t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
            t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

            frameMat=(t1*t2).matrix();

            _bodyGraph.getNode(_metadata.LEFT_UPPER_LEG->first)->setFrame(frameMat.topLeftCorner(3,3));

            _bodyGraph.getNode(_metadata.LEFT_UPPER_LEG->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);

            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.LEFT_UPPER_LEG->first)->setTransform(transform);
            //--------------left upperleg/>-------------

            //---------------<right lowerleg-------------
           vec = ( coords->at(landmark.at("RIGHT_EEL")) -  coords->at(landmark.at("RIGHT_SUPRAPATELLA_LANDMARK")));
           vec.row(3)<<1; vec2.row(3)<<1; 
            
        
            length = vec.topRows(3).norm();
			scale_factor = (_lastTargetDimensionResult->at("KNEE_HEIGHT_SEATED")) / length;
           
           t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
           t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

           frameMat=(t1*t2).matrix();

           _bodyGraph.getNode(_metadata.RIGHT_KNEE_HEIGHT->first)->setFrame(frameMat.topLeftCorner(3,3));

           _bodyGraph.getNode(_metadata.RIGHT_KNEE_HEIGHT->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);

            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.RIGHT_KNEE_HEIGHT->first)->setTransform(transform);
            //--------------right lowerleg/>-------------

            //---------------<left lowerleg-------------
           vec = ( coords->at(landmark.at("LEFT_EEL")) -  coords->at(landmark.at("LEFT_SUPRAPATELLA_LANDMARK")));
           vec.row(3)<<1; vec2.row(3)<<1; 
            
        
            length = vec.topRows(3).norm();
			scale_factor = (_lastTargetDimensionResult->at("KNEE_HEIGHT_SEATED")) / length;
           
           t1=Eigen::AngleAxis<double>(atan(vec.y()/vec.x()),Vector3d(0,0,1));
           t2=Eigen::AngleAxis<double>(atan(-(t1.matrix().inverse()*vec).z()/(t1.matrix().inverse()*vec).x()),Vector3d(0,1,0));

           frameMat=(t1*t2).matrix();

           _bodyGraph.getNode(_metadata.LEFT_KNEE_HEIGHT->first)->setFrame(frameMat.topLeftCorner(3,3));

            _bodyGraph.getNode(_metadata.LEFT_KNEE_HEIGHT->first)->recomputeMatricesNPointsLocalCoord();

            transform = MatrixXd::Identity(4,4);

            transform.diagonal().topRows(3)<<scale_factor,1,1;
            _bodyGraph.getNode(_metadata.LEFT_KNEE_HEIGHT->first)->setTransform(transform);
            //--------------left lowerleg/>-------------


            std::cout<<std::endl<<std::endl<<"rightfoot"<<std::endl;
            //---------------<rightfoot-------------
            points4<<coords->at(landmark.at("RIGHT_FOOT_MEDIAL_METATARSALJOINT")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_FOOT_LATERAL_METATARSALJOINT")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_TIP_BIG_TOE")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_EEL")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            vec.topRows(3) =  projectedPoints4->row(2) -  projectedPoints4->row(3);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(2) - projectedPoints4->bottomRows(1)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_FOOT->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_FOOT->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = _lastTargetDimensionResult->at("FOOT_LENGTH") / length;
            transform.diagonal().row(1)<<scale_factor; 

            vec2.topRows(3)=  projectedPoints4->row(0) -  projectedPoints4->row(1);
            vec2.row(3)<<1;
            length = vec2.topRows(3).norm();
            scale_factor = _lastTargetDimensionResult->at("FOOT_BREADTH") / length;
            transform.diagonal().row(2)<<scale_factor; 

            _bodyGraph.getNode(_metadata.RIGHT_FOOT->first)->setTransform(transform);
            //--------------rightfoot/>-------------

            std::cout<<std::endl<<std::endl<<"leftfoot"<<std::endl;
            //---------------<leftfoot-------------
            points4<<coords->at(landmark.at("LEFT_FOOT_MEDIAL_METATARSALJOINT")).topRows(3).transpose(),coords->at(landmark.at("LEFT_FOOT_LATERAL_METATARSALJOINT")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_TIP_BIG_TOE")).topRows(3).transpose(),coords->at(landmark.at("LEFT_EEL")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            vec.topRows(3) =  projectedPoints4->row(2) -  projectedPoints4->row(3);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(2) - projectedPoints4->bottomRows(1)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_FOOT->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_FOOT->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = _lastTargetDimensionResult->at("FOOT_LENGTH") / length;
            transform.diagonal().row(1)<<scale_factor; 

            vec2.topRows(3)=  projectedPoints4->row(0) -  projectedPoints4->row(1);
            vec2.row(3)<<1;
            length = vec2.topRows(3).norm();
            scale_factor = _lastTargetDimensionResult->at("FOOT_BREADTH") / length;
            transform.diagonal().row(2)<<scale_factor; 

            _bodyGraph.getNode(_metadata.LEFT_FOOT->first)->setTransform(transform);
            //--------------leftfoot/>-------------

           //--------------<pelvis--------------
            points4<<coords->at(landmark.at("HIP_BREADTH_STANDING_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("BUTTOCK_DEPTH_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("HIP_BREADTH_STANDING_LEFT")).topRows(3).transpose(),coords->at(landmark.at("BUTTOCK_DEPTH_POSTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            //compute distance of points from the set to plane (here spine to pelvic plane)
            std::map<double,unsigned int> distanceToPlaneMap;
            unsigned int pointA,pointB; 
            std::shared_ptr<VectorXd> pointC = std::make_shared<VectorXd>(VectorXd::Zero(3));
            piper::BodyDimPers::distancePointsSetToPlane(_metadata.SPINE_CENTROIDS->second, coords,  planeNormal,  D, distanceToPlaneMap);        
            if(piper::BodyDimPers::getClosestOpposingSidePointsToPlane(distanceToPlaneMap, coords,  planeNormal, D, pointA, pointB )){
                 piper::BodyDimPers::computeLinePlaneIntersection(pointA,pointB, coords, planeNormal, D, pointC);
            }
            _bodyGraph.getNode(_metadata.PELVIS->first)->setOrigin(*pointC);

            vec.topRows(3) =  projectedPoints4->row(0) -  projectedPoints4->row(2);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.PELVIS->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.PELVIS->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = _lastTargetDimensionResult->at("HIP_BREADTH_STANDING") / length;
            transform.diagonal().row(1)<<scale_factor; 

            vec2.topRows(3)=  projectedPoints4->row(1) -  projectedPoints4->row(3);
            vec2.row(3)<<1;
            length = vec2.topRows(3).norm();
            scale_factor = _lastTargetDimensionResult->at("BUTTOCK_DEPTH") *0.9 / length;
            transform.diagonal().row(2)<<scale_factor; 

            _bodyGraph.getNode(_metadata.PELVIS->first)->setTransform(transform);
            //--------------pelvis />-------------

            //--------------<WAIST--------------
            points4<<coords->at(landmark.at("WAIST_BREADTH_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("WAIST_DEPTH_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("WAIST_BREADTH_LEFT")).topRows(3).transpose(),coords->at(landmark.at("WAIST_DEPTH_POSTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            //compute distance of points from the set to plane (here spine to pelvic plane)
            //std::map<double,unsigned int> distanceToPlaneMap;
            //unsigned int pointA,pointB; 
            //std::shared_ptr<VectorXd> pointC = std::make_shared<VectorXd>(VectorXd::Zero(3));
            distancePointsSetToPlane(_metadata.SPINE_CENTROIDS->second, coords,  planeNormal,  D, distanceToPlaneMap);        
            if(getClosestOpposingSidePointsToPlane(distanceToPlaneMap, coords,  planeNormal, D, pointA, pointB )){
                 computeLinePlaneIntersection(pointA,pointB, coords, planeNormal, D, pointC);
            }
            _bodyGraph.getNode(_metadata.WAIST->first)->setOrigin(*pointC);

            vec.topRows(3) =  projectedPoints4->row(0) -  projectedPoints4->row(2);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.WAIST->first)->setFrame(base);
             _bodyGraph.getNode(_metadata.WAIST->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = _lastTargetDimensionResult->at("WAIST_BREADTH") / length;
            transform.diagonal().row(1)<<scale_factor; 

            vec2.topRows(3)=  projectedPoints4->row(1) -  projectedPoints4->row(3);
            vec2.row(3)<<1;
            length = vec2.topRows(3).norm();
            scale_factor = _lastTargetDimensionResult->at("WAIST_DEPTH") / length;
            transform.diagonal().row(2)<<scale_factor; 

            _bodyGraph.getNode(_metadata.WAIST->first)->setTransform(transform);
            //--------------WAIST />-------------

            //--------------<THORAX--------------
            points4<<coords->at(landmark.at("CHEST_BREADTH_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("CHEST_DEPTH_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("CHEST_BREADTH_LEFT")).topRows(3).transpose(),coords->at(landmark.at("CHEST_DEPTH_POSTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            //compute distance of points from the set to plane (here spine to pelvic plane)
          //  std::map<double,unsigned int> distanceToPlaneMap;
           // unsigned int pointA,pointB; 
           // std::shared_ptr<VectorXd> pointC = std::make_shared<VectorXd>(VectorXd::Zero(3));
            distancePointsSetToPlane(_metadata.SPINE_CENTROIDS->second, coords,  planeNormal,  D, distanceToPlaneMap);        
            if(getClosestOpposingSidePointsToPlane(distanceToPlaneMap, coords,  planeNormal, D, pointA, pointB )){
                 computeLinePlaneIntersection(pointA,pointB, coords, planeNormal, D, pointC);
            }
            _bodyGraph.getNode(_metadata.THORAX->first)->setOrigin(*pointC);

            vec.topRows(3) =  projectedPoints4->row(0) -  projectedPoints4->row(2);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.THORAX->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.THORAX->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = _lastTargetDimensionResult->at("CHEST_BREADTH") / length;
            transform.diagonal().row(1)<<scale_factor; 

            vec2.topRows(3)=  projectedPoints4->row(1) -  projectedPoints4->row(3);
            vec2.row(3)<<1;
            length = vec2.topRows(3).norm();
            scale_factor = _lastTargetDimensionResult->at("CHEST_DEPTH") / length;
            transform.diagonal().row(2)<<scale_factor; 

            _bodyGraph.getNode(_metadata.THORAX->first)->setTransform(transform);
            //--------------THORAX />-------------

            //--------------<shoulderbreadth--------------
            points4<<coords->at(landmark.at("RIGHT_ACROMIALE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("SHOULDER_DEPTH_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_ACROMIALE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("SHOULDER_DEPTH_POSTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            //compute distance of points from the set to plane (here spine to pelvic plane)
          //  std::map<double,unsigned int> distanceToPlaneMap;
           // unsigned int pointA,pointB; 
            //std::shared_ptr<VectorXd> pointC = std::make_shared<VectorXd>(VectorXd::Zero(3));
            distancePointsSetToPlane(_metadata.SPINE_CENTROIDS->second, coords,  planeNormal,  D, distanceToPlaneMap);        
            if(getClosestOpposingSidePointsToPlane(distanceToPlaneMap, coords,  planeNormal, D, pointA, pointB )){
                 computeLinePlaneIntersection(pointA,pointB, coords, planeNormal, D, pointC);
            }
            _bodyGraph.getNode(_metadata.SHOULDER->first)->setOrigin(*pointC);

            vec.topRows(3) =  projectedPoints4->row(0) -  projectedPoints4->row(2);
            vec.row(3)<<1;
            length = vec.topRows(3).norm();

            v1 = planeNormal->normalized();
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.SHOULDER->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.SHOULDER->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = _lastTargetDimensionResult->at("SHOULDER_BREADTH") / length;
            transform.diagonal().row(1)<<scale_factor; 
            
            //using the same scale factor to resize shoulder depth since the dimension is not provided by gebod ?
            transform.diagonal().row(2)<<scale_factor; 

            _bodyGraph.getNode(_metadata.SHOULDER->first)->setTransform(transform);

            //--------------shoulderbreadth />-------------
			
				
            //--------------<shoulderheight--------------
            points4<<coords->at(landmark.at("SITTING_PLANE_RIGHT")).topRows(3).transpose(),coords->at(landmark.at("SITTING_PLANE_ANTERIOR")).topRows(3).transpose(),
                coords->at(landmark.at("SITTING_PLANE_LEFT")).topRows(3).transpose(),coords->at(landmark.at("SITTING_PLANE_POSTERIOR")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points4,planeNormal,D,R,projectedPoints4);

            vec = coords->at(landmark.at("RIGHT_ACROMIALE_LANDMARK"))-coords->at(landmark.at("SITTING_SURFACE_ORIGIN"));
            vec.row(3)<<1;

            length = abs(planeNormal->dot(vec.topRows(3)) / planeNormal->norm());
			std::cout<<"length : "<<length<<std::endl;
			std::cout<<"planenormal : "<<std::endl<<(*planeNormal)<<std::endl;

            v1 = ((length>0)?1:-1)*(planeNormal->normalized());
				std::cout<<"v1 : "<<std::endl<<v1<<std::endl;
            v2 = (projectedPoints4->row(0) - projectedPoints4->row(2)).transpose();
            v3 = (((length>0)?1:-1)*v1).cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.SHOULDER_HEIGHT->first)->setFrame(base);
             _bodyGraph.getNode(_metadata.SHOULDER_HEIGHT->first)->recomputeMatricesNPointsLocalCoord();
            transform=MatrixXd::Identity(4,4);

            scale_factor = (_lastTargetDimensionResult->at("SEATED_HEIGHT")+_lastTargetDimensionResult->at("SHOULDER_HEIGHT")-_lastTargetDimensionResult->at("STANDING_HEIGHT")) / length;
            transform.diagonal().row(0)<<scale_factor; 

            _bodyGraph.getNode(_metadata.SHOULDER_HEIGHT->first)->setTransform(transform);
            //--------------shoulderheight />-------------
			
            
            //--------------<rightArmpit------------------
            points<<coords->at(landmark.at("RIGHT_ANTERIOR_SCYE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("RIGHT_POSTERIOR_SCYE_LANDMARK")).topRows(3).transpose(),
                coords->at(landmark.at("RIGHT_ACROMIALE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("ARMPIT_RIGHT_CIRCUMFERENCE_4")).topRows(3).transpose(),coords->at(landmark.at("ARMPIT_RIGHT_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(4) - projectedPoints->row(2)).transpose();
            v3 = v1.cross(v2);
            double initShoulderHeight=length;
            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.RIGHT_ARMPIT->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.RIGHT_ARMPIT->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = (_lastTargetDimensionResult->at("SHOULDER_HEIGHT")-_lastTargetDimensionResult->at("ARMPIT_HEIGHT")) / ( 2*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.RIGHT_ARMPIT->first)->setTransform(transform);
            //--------------rightArmpit/>-----------------
            
            //--------------<leftArmpit------------------
            points<<coords->at(landmark.at("LEFT_ANTERIOR_SCYE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("LEFT_POSTERIOR_SCYE_LANDMARK")).topRows(3).transpose(),
                coords->at(landmark.at("LEFT_ACROMIALE_LANDMARK")).topRows(3).transpose(),coords->at(landmark.at("ARMPIT_LEFT_CIRCUMFERENCE_4")).topRows(3).transpose(),coords->at(landmark.at("ARMPIT_LEFT_CENTER")).topRows(3).transpose();
            piper::BodyDimPers::leastSquarePlane(points,planeNormal,D,R,projectedPoints);
            fitCircle(projectedPoints->topRows(4),circleCenter,radius);
            v1 = planeNormal->normalized();
            v2 = (projectedPoints->row(4) - projectedPoints->row(2)).transpose();
            v3 = v1.cross(v2);

            base<<v1,v2.normalized(),v3.normalized();
            _bodyGraph.getNode(_metadata.LEFT_ARMPIT->first)->setFrame(base);
            _bodyGraph.getNode(_metadata.LEFT_ARMPIT->first)->recomputeMatricesNPointsLocalCoord();
            scale_factor = (_lastTargetDimensionResult->at("SHOULDER_HEIGHT")-_lastTargetDimensionResult->at("ARMPIT_HEIGHT")) / ( 2*radius );
            transform=MatrixXd::Identity(4,4);
            transform.diagonal().topRows(3)<<1,scale_factor,scale_factor; 
            _bodyGraph.getNode(_metadata.LEFT_ARMPIT->first)->setTransform(transform);
            //--------------leftArmpit/>-----------------

			
			/*MatrixXd pts;
			std::shared_ptr<VectorXd> ABC=std::make_shared<VectorXd>();
			std::shared_ptr<MatrixXd> ptsP=std::make_shared<MatrixXd>();
			double D,R;

			pts.resize(4,3);
			pts.row(0)=coords->at(83).topRows(3);
			pts.row(1)=coords->at(64).topRows(3);
			pts.row(2)=coords->at(93).topRows(3);
			pts.row(3)=coords->at(94).topRows(3);
			std::cout<<pts<<std::endl;
			leastSquarePlane(pts,ABC,D,R,ptsP);
            */
        }
        else{
            throw std::runtime_error("not yet implemented");        
        }
    }
    else{
        if(isPosSeated){
            throw std::runtime_error("not yet implemented");        
        }
        else
        {
            throw std::runtime_error("not yet implemented");        
        }
    }
}

void BodyDimPersPiperInterface::updateTargetControlPoints(){
    _bodyGraph._root->update(MatrixXd::Identity(4,4));
}

void BodyDimPersPiperInterface::exportTargetControlPoints(piper::hbm::FEModel & model, piper::hbm::SId const & piperTargetCtrlPt){
    

    if(piperTargetCtrlPt.size()!=0 && piperTargetCtrlPt.size() == _bodyGraph._ctrlPtTargetCoordsVecPtr->size()){

#ifdef _OPENMP 
        int max_threads = omp_get_max_threads();
#else
        int max_threads = 1;
#endif
            
        std::vector<std::pair<piper::hbm::SId::iterator, piper::hbm::SId::iterator> > chunkTargetCtrlPts;
        std::vector<int> chunkId;
        chunkTargetCtrlPts.reserve(max_threads); 

        size_t chunk_size= piperTargetCtrlPt.size() / max_threads;

        auto cur_iter_targetCtrlPt = piperTargetCtrlPt.begin();

        int id=0;
        for(int i = 0; i < max_threads - 1; ++i)
        {
            auto last_iter_srcCtrlPt = cur_iter_targetCtrlPt;
            std::advance(cur_iter_targetCtrlPt, chunk_size);
            chunkTargetCtrlPts.push_back(std::make_pair(last_iter_srcCtrlPt, cur_iter_targetCtrlPt));
            chunkId.push_back(id);
            id+=chunk_size;
        }
        chunkTargetCtrlPts.push_back(std::make_pair(cur_iter_targetCtrlPt, piperTargetCtrlPt.end()));
        chunkId.push_back(id);


        #pragma omp parallel shared(chunkTargetCtrlPts)
        {
            #pragma omp for schedule(dynamic) 
            for(int k=0; k < max_threads; ++k){
                int i=chunkId[k];
                for(auto it = chunkTargetCtrlPts[k].first; it != chunkTargetCtrlPts[k].second ; ++i, ++it){
                   model.getNode(*it).getCoordX() =_bodyGraph._ctrlPtTargetCoordsVecPtr->at(i)(0) ;
                   model.getNode(*it).getCoordY() =_bodyGraph._ctrlPtTargetCoordsVecPtr->at(i)(1);
                   model.getNode(*it).getCoordZ() =_bodyGraph._ctrlPtTargetCoordsVecPtr->at(i)(2);
                }
            }
        }
    }
    else
        throw std::runtime_error("[BodyDimPers] export target control point ; error number of control points to export do not match hbm target control points");
}
/*
void BodyDimPersPiperInterface::compute(bool autoRemoveCtrlPtDuplication, double minDuplicationDist)
{
    if(_srcCtrlPt->size() != _destCtrlPt->size() || _srcCtrlPt->size()==0){
        std::string msg("Error, Source and Target ControlPoints number do not match or are empty, in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
        throw std::runtime_error(msg.c_str());
    }
    try
    {
      /*  if(ctrlPtWeight->size()==0)
            krigingDeformer.reset(new KrigingDeformation(_srcCtrlPt,_destCtrlPt));
        else
            krigingDeformer.reset(new KrigingDeformation(_srcCtrlPt,_destCtrlPt,ctrlPtWeight));
        //krigingDeformer->SetSolverType(KrigingDeformation::partialPivLU);
        krigingDeformer->FillSystemMatrixDense(autoRemoveCtrlPtDuplication,minDuplicationDist);
        krigingDeformer->SolveSystemMatrixDense();*/
   
/*}
    catch(std::exception &e){
        throw ;
    }
}*/
    /*
void BodyDimPersPiperInterface::reCompute()
{
    try
    {
       /* if(!krigingDeformer->SolveSystemMatrixDense())
        {        
            std::string msg("Error, run compute first - system not initialised."+std::string(__func__)+" in "+std::string(__FILE__)); 
            throw std::runtime_error(msg.c_str());
        }*/
    /*}
    catch(std::exception &e){
        throw ;
    }
}
*/
/*void BodyDimPersPiperInterface::applyDeformation(Nodes& srcNodes, Nodes* outputNodes)
{
   /* if(srcNodes.size()==0 || krigingDeformer==nullptr)
        throw std::runtime_error("Error, srcNodes matrix is empty or compute was not performed");
        */
  /*  try{
        srcMesh->resize(srcNodes.size(),3);
        destMesh->resize(srcNodes.size(),3);
    }
    catch(std::bad_alloc e)
    {
        std::string msg("Bad Alloc creating srcMesh destMesh in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
        throw std::runtime_error(msg.c_str());
    }

#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
    int max_threads = omp_get_max_threads();
    std::vector<std::tuple<Nodes::const_iterator,Nodes::const_iterator,int> > chunks;
    chunks.reserve(max_threads); 
    size_t chunk_size= srcNodes.size() / max_threads;
    auto cur_iter = srcNodes.begin();
    for(int i = 0; i < max_threads - 1; ++i)
    {
        auto last_iter = cur_iter;
        std::advance(cur_iter, chunk_size);
        chunks.push_back(std::make_tuple(last_iter, cur_iter,i*chunk_size));
    }
    chunks.push_back(std::make_tuple(cur_iter, srcNodes.end(),(max_threads - 1)*chunk_size));

    #pragma omp parallel shared(chunks)
    {
        #pragma omp for
        for(int i = 0; i < max_threads; ++i){
            int j = std::get<2>(chunks[i]);
            for(auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it,++j){
                (*srcMesh)(j,0) = (*it).second->getCoordX();
                (*srcMesh)(j,1) = (*it).second->getCoordY();
                (*srcMesh)(j,2) = (*it).second->getCoordZ();
            }
        }
    }
#else
    int i=0;
    for(Nodes::const_iterator it = srcNodes.begin() ; it!= srcNodes.end() ; ++it,++i){
        (*srcMesh)(i,0) = (*it).second->getCoordX();
        (*srcMesh)(i,1) = (*it).second->getCoordY();
        (*srcMesh)(i,2) = (*it).second->getCoordZ();
    }
#endif

   /* if(!krigingDeformer->ApplyDeformationDense(srcMesh,destMesh))
           throw std::runtime_error("Error, one or more matrix is empty (_srcCtrlPt, _destCtrlPt, srcMesh) or compute was not performed");
           */
    /*
#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
    chunks.clear();
    chunks.reserve(max_threads); 
    chunk_size= outputNodes->size() / max_threads;
    cur_iter = outputNodes->begin();
    for(int i = 0; i < max_threads - 1; ++i)
    {
        auto last_iter = cur_iter;
        std::advance(cur_iter, chunk_size);
        chunks.push_back(std::make_tuple(last_iter, cur_iter,i*chunk_size));
    }
    chunks.push_back(std::make_tuple(cur_iter, outputNodes->end(),(max_threads - 1)*chunk_size));

    #pragma omp parallel shared(chunks)
    {
        #pragma omp for
        for(int i = 0; i < max_threads; ++i){
            int j = std::get<2>(chunks[i]);
            for(auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it,++j)
                (*it).second->setCoord((*destMesh)(j,0),(*destMesh)(j,1),(*destMesh)(j,2)) ;
        }
    }
#else
    i=0;
    for(Nodes::const_iterator it = outputNodes->begin() ; it!= outputNodes->end() ; ++it,++i){
        (*it).second->setCoord((*destMesh)(i,0),(*destMesh)(i,1),(*destMesh)(i,2)) ;
    }
#endif

}
*/
/*
void leastSquarePlane(Ref<MatrixXd> pts, std::shared_ptr<VectorXd> ABC, double& D, double& R, std::shared_ptr<MatrixXd > ptsP ){
	MatrixXd centroid = pts.rowwise() - pts.colwise().mean();
	JacobiSVD<MatrixXd> svd(centroid, ComputeThinU | ComputeThinV);
	MatrixXd::Index minIndex;
	double minSingularValue = svd.singularValues().minCoeff(&minIndex);
	*ABC = svd.matrixV().col(minIndex);
	D=-pts.colwise().mean()*(*ABC);
	R=(svd.matrixU().col(minIndex)*minSingularValue).norm();
	*ptsP = pts - ((pts * (*ABC) ).rowwise()+(VectorXd::Ones((*ABC).cols())*D).transpose())*ABC->transpose();
}

*/

