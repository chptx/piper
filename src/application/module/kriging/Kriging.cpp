#include "Kriging.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <utility>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Metadata.h"
#include "hbm/Landmark.h"

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"


namespace piper {
    namespace kriging {
using namespace hbm;

Kriging::Kriging()
{
    connect(&Context::instance(), &Context::modelChanged, this, &Kriging::kriging);
    connect(this, &Kriging::modelChanged, &Context::instance(), &Context::modelChanged);
    kriging();
}

Kriging::~Kriging() {
    m_nodes.clear();
}


QString Kriging::info() const
{
    return m_info;
}

void Kriging::kriging()
{
}

bool Kriging::doKriging(){
   // m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
   
    emit infoChanged();

    if(Context::instance().project().model().empty()){
        out << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully."<<endl;
        pCritical() << QStringLiteral("while trying to apply kriging deformation : no model.") ;
        emit infoChanged();
        return false;
    }
    HumanBodyModel& hbmref=Context::instance().project().model();
    Metadata::InteractionControlPointCont  & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    InteractionControlPoint  * ctrlPtSrc;
    InteractionControlPoint  * ctrlPtTarget;
    std::vector<double> * ctrlPtWeight=nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if(ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt=ctrlPtCont.end();

    if(hbmref.fem().getNbNode()==0 ||  itFirstCtrlPt==ctrlPtCont.end() || itSecondCtrlPt==ctrlPtCont.end() 
        || (*itFirstCtrlPt).second.getNbControlPt()==0 || (*itFirstCtrlPt).second.getNbControlPt() != (*itSecondCtrlPt).second.getNbControlPt()){
        out << FAILEDMSG << "The model provided does not contain either nodes or ControlPoints, or the number of source and target controlpoints do not match."<<endl;
        pCritical() << QStringLiteral("while trying to apply kriging deformation : no control points.") ;
        emit infoChanged();
        return false;
    }
    
    if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET){
        ctrlPtSrc=&(*itFirstCtrlPt).second;
        ctrlPtTarget=&(*itSecondCtrlPt).second;
    }
    else if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
        ctrlPtSrc=&(*itSecondCtrlPt).second;
        ctrlPtTarget=&(*itFirstCtrlPt).second;
    }
    else{
        out << FAILEDMSG << "The model provided does not properly specify source and target controlpoints sets."<<endl;
        pCritical() << QStringLiteral("while trying to apply kriging deformation : no control points.") ;
        emit infoChanged();
        return false;
    }

    out << SUCCESS << "Loaded model and control points."<<endl;
    emit infoChanged();
    
    if (ctrlPtSrc->getWeight().size()>0 || ctrlPtTarget->getWeight().size()>0){
        if(ctrlPtTarget->getWeight().size()==0)
            ctrlPtWeight=&ctrlPtSrc->getWeight();
        else if (ctrlPtSrc->getWeight().size()==0)
            ctrlPtWeight=&ctrlPtTarget->getWeight();
        else {
            ctrlPtWeight=nullptr;
            out << FAILEDMSG << "Ignoring weights because both source and target control points are defining weights. Please define only one set of weights."<<endl;
            emit infoChanged();
        }
    }

    if(ctrlPtWeight != nullptr)
        if(ctrlPtWeight->size() != ctrlPtSrc->getNbControlPt() && ctrlPtWeight->size() != ctrlPtSrc->getGroupNodeId().size())
        {
            ctrlPtWeight=nullptr;
            out << FAILEDMSG << "Ignoring weights because size mismatch with control points."<<endl;
            emit infoChanged();
        }

    try{
    KrigingPiperInterface kriging;
    out << INFO << "Preparing system matrices for " <<ctrlPtSrc->getNbControlPt()<<" controlpoints";
    if(ctrlPtWeight!=nullptr){
        out << " and " <<ctrlPtWeight->size()<<" weights."<<endl;
        if(ctrlPtSrc->getControlPt3dCont().size()>0 && ctrlPtTarget->getControlPt3dCont().size()>0)
            kriging.setControlPoints(ctrlPtSrc->getControlPt3dCont(),ctrlPtTarget->getControlPt3dCont(),*ctrlPtWeight);
        else if (ctrlPtSrc->getGroupNodeId().size()>0 && ctrlPtTarget->getGroupNodeId().size()>0)
            kriging.setControlPoints(piper::Context::instance().project().model().fem(),ctrlPtSrc->getGroupNodeId(),ctrlPtTarget->getGroupNodeId(),*ctrlPtWeight);
    }
    else{
        out << "."<<endl;
        if(ctrlPtSrc->getControlPt3dCont().size()>0 && ctrlPtTarget->getControlPt3dCont().size()>0)
            kriging.setControlPoints(ctrlPtSrc->getControlPt3dCont(),ctrlPtTarget->getControlPt3dCont());
        else if (ctrlPtSrc->getGroupNodeId().size()>0 && ctrlPtTarget->getGroupNodeId().size()>0)
            kriging.setControlPoints(piper::Context::instance().project().model().fem(),ctrlPtSrc->getGroupNodeId(),ctrlPtTarget->getGroupNodeId());

    }
    out << SUCCESS << "Prepared system matrices."<<endl;
    emit infoChanged();
    kriging.compute();
    out << SUCCESS << "Computed Kriging sytem."<<endl;
    out << INFO << "Applying deformation to "<<hbmref.fem().getNodes().size()<<" nodes."<<endl;
    emit infoChanged();
    kriging.clearSystemMatrix();
    // copy fem nodes
    m_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
    kriging.applyDeformation(hbmref.fem().getNodes(), &m_nodes);
    out << SUCCESS << "Applied deformation to "<<hbmref.fem().getNodes().size()<<" nodes."<<endl;
    emit infoChanged();
    pInfo() << DONE << QStringLiteral("Applied Kriging deformation to the model.") ;
    }
    catch(std::exception e){
        out << FAILEDMSG << e.what() <<endl;
        pCritical() << QStringLiteral("Error while applying kriging deformation to the model.") ;
        emit infoChanged();
        return false;
    }


  

    return true;
}

void Kriging::loadCtrlPtSrc(QUrl filename){
      //m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
  
    if(Context::instance().project().model().empty()){
        out << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully."<<endl;
        pCritical() << QStringLiteral("while loading control points : no  model.") ;
        emit infoChanged();
        return;
    }
    std::cerr<<filename.toLocalFile().toStdString()<<std::endl;
    CtrlPtLoader myLoader(filename.toLocalFile().toStdString());


    HumanBodyModel& hbmref=Context::instance().project().model();
    Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    InteractionControlPoint  * ctrlPtSrc=nullptr;
    InteractionControlPoint  * ctrlPtTarget=nullptr;
    std::vector<double> const* ctrlPtWeight=nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if(ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt=ctrlPtCont.end();

    //store data in a ctrlptset
    InteractionControlPoint ctrlPt;
    ctrlPt.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE);
    auto it=myLoader.getData().begin();
    int i=0;
    hbm::Coord tempCoord;
    while(it!=myLoader.getData().end()){
        if(i==0){
            tempCoord[0]=*it;
        }
        else if(i==1){
            tempCoord[1]=*it;
        }
        else if(i>=2){
            tempCoord[2]=*it;
            ctrlPt.getControlPt3dCont().push_back(tempCoord);
        }

        if(i>=2)
            i=0;
        else
            ++i;
        ++it;
    }

    //add ctrl pt to hbm
    if(itSecondCtrlPt==ctrlPtCont.end()){
        if( itFirstCtrlPt==ctrlPtCont.end()) //no ctrl pt defined
        {
            Id id=0;    
            ctrlPt.reSetControlPtId(id);
            auto result = ctrlPtCont.insert(std::make_pair(id,ctrlPt));
            ctrlPtSrc = &(*result.first).second;
            std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtCont.begin()).second.getControlPt3dCont().size()<<std::endl;
        }
        else{ //first ctrl pt already defined
            if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE 
                || (*itFirstCtrlPt).second.getControlPointRole()!=InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET){ // first ctrlpt is source or undefined or whatever
                    Id id=0;    
                    ctrlPt.reSetControlPtId(id);
                    (*itFirstCtrlPt).second.clearCtrlPtFromFEModel(Context::instance().project().model().fem());
                    (*itFirstCtrlPt).second=ctrlPt;
                    ctrlPtSrc= &(*itFirstCtrlPt).second;
                    std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*itFirstCtrlPt).second.getControlPt3dCont().size()<<std::endl;
            }
            else{ //first ctrl pt is target
                Id id;
                auto idIt=(*itFirstCtrlPt).second.getContrPtId().begin();
                if (idIt!=(*itFirstCtrlPt).second.getContrPtId().end()){
                    if(*idIt==1)
                        id=0;
                    else
                        id=1;
                }
                ctrlPt.reSetControlPtId(id);
                std::pair<Metadata::InteractionControlPointCont::iterator,bool> ret =  ctrlPtCont.insert(std::make_pair(id,ctrlPt));
                if (!ret.second)
                    std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
                ctrlPtSrc=&(*ret.first).second;
                std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*(++ctrlPtCont.begin())).second.getControlPt3dCont().size()<<std::endl;
            }
        }
    }
    else if(itFirstCtrlPt!=ctrlPtCont.end()){ // second ctrl pt defined and first as well
        if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
            ctrlPtSrc=&(*itSecondCtrlPt).second;
            ctrlPtTarget=&(*itFirstCtrlPt).second;
        }
        else {
            ctrlPtSrc=&(*itFirstCtrlPt).second;
            ctrlPtTarget=&(*itSecondCtrlPt).second;
        }
        Id id;
        auto idIt=ctrlPtSrc->getContrPtId().begin();
        if (idIt!=ctrlPtSrc->getContrPtId().end()) //if src already has an id, takeit
            id=*idIt;    
        else
            {
            auto idIt2=ctrlPtTarget->getContrPtId().begin();
            if (idIt2!=ctrlPtTarget->getContrPtId().end() && *idIt2!=1) //if source has an id and its not 0 use 0, otherwise use 1
                id=1;
            else
                id=0;
        }

        ctrlPt.reSetControlPtId(id);
        ctrlPtTarget->moveFEModelNodeSIdTo3DPoints(Context::instance().project().model().fem()); //hack to temporarily free potential ids used by ctrlptsrc and keep id list contiguous
        ctrlPtSrc->clearCtrlPtFromFEModel(Context::instance().project().model().fem());
        *ctrlPtSrc=ctrlPt;
        (*ctrlPtTarget).setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET);
        std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtSrc).getControlPt3dCont().size()<<std::endl;
                std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtTarget).getControlPt3dCont().size()<<std::endl;

    }
    if(ctrlPtTarget!=nullptr && ctrlPtTarget->getControlPt3dCont().size()>0)
        ctrlPtTarget->move3DPointsToFEModel(Context::instance().project().model().fem()); //reverting previous hack
    if(ctrlPtSrc!=nullptr)
        ctrlPtSrc->move3DPointsToFEModel(Context::instance().project().model().fem());

    out << SUCCESS << "Loaded model and control points."<<endl;
    pInfo() << SUCCESS << QStringLiteral("loaded source control points.") ;
    emit infoChanged();
}

void  Kriging::loadCtrlPtDest(QUrl filename){
   // m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
  
    if(Context::instance().project().model().empty()){
        out << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully."<<endl;
        pCritical() << QStringLiteral("while loading control points : no  model.") ;
        emit infoChanged();
        return;
    }
    CtrlPtLoader myLoader(filename.toLocalFile().toStdString());


    HumanBodyModel& hbmref=Context::instance().project().model();
    Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    InteractionControlPoint  * ctrlPtSrc=nullptr;
    InteractionControlPoint  * ctrlPtTarget=nullptr;
    std::vector<double> const* ctrlPtWeight=nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if(ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt=ctrlPtCont.end();

    //store data in a ctrlptset
    InteractionControlPoint ctrlPt;
    ctrlPt.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET);
    auto it=myLoader.getData().begin();
    int i=0;
    hbm::Coord tempCoord;
    while(it!=myLoader.getData().end()){
        if(i==0){
            tempCoord[0]=*it;}
        else if(i==1){
            tempCoord[1]=*it;}
        else if(i>=2){
            tempCoord[2]=*it;
            ctrlPt.getControlPt3dCont().push_back(tempCoord);
        }
        
        if(i>=2)
            i=0;
        else
            ++i;
        ++it;
    }

    //add ctrl pt to hbm
    if(itSecondCtrlPt==ctrlPtCont.end()){
        if( itFirstCtrlPt==ctrlPtCont.end()) //no ctrl pt defined
        {
            Id id=0;    
            ctrlPt.reSetControlPtId(id);
            auto result = ctrlPtCont.insert(std::make_pair(id,ctrlPt));
            ctrlPtTarget = &(*result.first).second;
            std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtCont.begin()).second.getControlPt3dCont().size()<<std::endl;
        }
        else{ //first ctrl pt already defined
            if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET 
                || (*itFirstCtrlPt).second.getControlPointRole()!=InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){ // first ctrlpt is target or undefined or whatever
                    Id id=0;    
                    ctrlPt.reSetControlPtId(id);
                    (*itFirstCtrlPt).second.clearCtrlPtFromFEModel(Context::instance().project().model().fem());
                    (*itFirstCtrlPt).second=ctrlPt;
                    ctrlPtTarget=&(*itFirstCtrlPt).second;
                    std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*itFirstCtrlPt).second.getControlPt3dCont().size()<<std::endl;
            }
            else{ //first ctrl pt is source
                Id id;
                auto idIt=(*itFirstCtrlPt).second.getContrPtId().begin();
                if (idIt!=(*itFirstCtrlPt).second.getContrPtId().end()){
                    if(*idIt==1)
                        id=0;
                    else
                        id=1;
                }
                ctrlPt.reSetControlPtId(id);
                auto ret =  ctrlPtCont.insert(std::make_pair(id,ctrlPt));
                if (!ret.second)
                    std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
                ctrlPtTarget = &(*ret.first).second;
                std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*(++ctrlPtCont.begin())).second.getControlPt3dCont().size()<<std::endl;
            }
        }
    }
    else if(itFirstCtrlPt!=ctrlPtCont.end()){ // second ctrl pt defined and first as well
        if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
            ctrlPtSrc=&(*itSecondCtrlPt).second;
            ctrlPtTarget=&(*itFirstCtrlPt).second;
        }
        else {
            ctrlPtSrc=&(*itFirstCtrlPt).second;
            ctrlPtTarget=&(*itSecondCtrlPt).second;
        }
        Id id;
        auto idIt=ctrlPtTarget->getContrPtId().begin();
        if (idIt!=ctrlPtTarget->getContrPtId().end()) //if target already has an id, takeit
            id=*idIt;    
        else{
            auto idIt2=ctrlPtSrc->getContrPtId().begin();
            if (idIt2!=ctrlPtSrc->getContrPtId().end() && *idIt2!=0) //if source has an id and its not 0 use 0, otherwise use 1
                id=0;
            else
                id=1;
        }
        ctrlPt.reSetControlPtId(id);
        ctrlPtSrc->moveFEModelNodeSIdTo3DPoints(Context::instance().project().model().fem()); //hack to temporarily free potential ids used by ctrlptsrc and keep id list contiguous
        ctrlPtTarget->clearCtrlPtFromFEModel(Context::instance().project().model().fem());
        *ctrlPtTarget=ctrlPt;
        (*ctrlPtSrc).setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE);
                std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtSrc).getControlPt3dCont().size()<<std::endl;
                std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtTarget).getControlPt3dCont().size()<<std::endl;
    }

    if(ctrlPtSrc!=nullptr && ctrlPtSrc->getControlPt3dCont().size()>0)
        ctrlPtSrc->move3DPointsToFEModel(Context::instance().project().model().fem()); //reverting previous hack
    if(ctrlPtTarget!=nullptr)
        ctrlPtTarget->move3DPointsToFEModel(Context::instance().project().model().fem());


    out << SUCCESS << "Loaded model and control points."<<endl;
    pInfo() << SUCCESS << QStringLiteral("loaded target control points.") ;
    emit infoChanged();
}

void  Kriging::loadCtrlPtNugget(QUrl filename){

    // m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
  
    if(Context::instance().project().model().empty()){
        out << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully."<<endl;
        pCritical() << QStringLiteral("while loading control points : no  model.") ;
        emit infoChanged();
        return;
    }
    CtrlPtLoader myLoader(filename.toLocalFile().toStdString());


    HumanBodyModel& hbmref=Context::instance().project().model();
    Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    InteractionControlPoint  * ctrlPtSrc;
    InteractionControlPoint  * ctrlPtTarget;
    std::vector<double> * ctrlPtWeight=nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if(ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt=ctrlPtCont.end();

    if(itFirstCtrlPt==ctrlPtCont.end() && itSecondCtrlPt==ctrlPtCont.end()){
        out << FAILEDMSG << "Cannot set weight if no control points defined."<<endl;
        emit infoChanged();
        return;
    }
    else if(itSecondCtrlPt!=ctrlPtCont.end()){ //second control point defined 
        if((*itSecondCtrlPt).second.getWeight().size()>0){ // reset its weight if defined
            ctrlPtWeight=&(*itSecondCtrlPt).second.getWeight();
        }
        else{ //otherwise reset first control points weight
             ctrlPtWeight=&(*itFirstCtrlPt).second.getWeight();
        }
    }
    else{ //only one first control point defined
        ctrlPtWeight=&(*itFirstCtrlPt).second.getWeight();
    }

    //store data in a ctrlptset
    auto it=myLoader.getData().begin();
    ctrlPtWeight->clear();
    while(it!=myLoader.getData().end()){
        ctrlPtWeight->push_back(*it);
        ++it;
    }
       
  
    
    out << SUCCESS << "Loaded model and control points."<<endl;
    pInfo() << SUCCESS << QStringLiteral("loaded nuggets") ;
    emit infoChanged();

      
    }

void Kriging::setResultinHistory(QString const& name) {
    setResultinHistory(name.toStdString());
    std::string curmodel = Context::instance().project().model().fem().getcurrentModelId();
    pInfo() << DONE << "Model after Kriging deformation is saved in histoy as " + curmodel + ".";
    emit modelChanged();
}

void Kriging::setResultinHistory(std::string const& name) {
    FEModel& femodel = Context::instance().project().model().fem(); //shortcut
    std::string historyname = femodel.getAvailableNameHistory(name);
    // to date, kriging breaks history as it add odes as metadata inside kriging module instead inside the upcoming metadata module
    femodel.addNewHistory(historyname);
    // copy new nodes coordinates in the cuurent model in history
    for (auto it = m_nodes.begin(); it != m_nodes.end(); ++it) {
        femodel.getNode((*it)->getId()).set((*it)->get());
    }


}

void Kriging::doANSUR_controlpoint() {
    QTextStream out(&m_info, QIODevice::WriteOnly);

    // shortcut
    HumanBodyModel& hbmref = Context::instance().project().model();
    // check metadata
	bool check = true;
    std::vector<std::string> listlandmarks;
    listlandmarks.push_back("Center_of_posterior_calcaneal_face_of_left_foot");
    listlandmarks.push_back("Distal_extremity_of_first_left_phalanx");
    listlandmarks.push_back("Distal_extremity_of_fifth_left_phalanx");
    listlandmarks.push_back("Anterior_neck_of_left_talus");
    listlandmarks.push_back("Medial_tubercule_of_left_tibia");
    listlandmarks.push_back("Left_pelvis_joint");
    listlandmarks.push_back("Left_ischial_tuberosity");
    listlandmarks.push_back("Center_of_posterior_calcaneal_face_of_right_foot");
    listlandmarks.push_back("Distal_extremity_of_first_right_phalanx");
    listlandmarks.push_back("Distal_extremity_of_fifth_right_phalanx");
    listlandmarks.push_back("Anterior_neck_of_right_talus");
    listlandmarks.push_back("Medial_tubercule_of_right_tibia");
    listlandmarks.push_back("Right_pelvis_joint");
    listlandmarks.push_back("Right_ischial_tuberosity");
    for (auto const& landmark : listlandmarks) {
        std::vector<std::string> syn = anatomydb::getSynonymList(landmark);
        for (auto const& cur : syn) {
            if (hbmref.metadata().hasLandmark(cur)) {
                out << INFO << "Landmark " << QString::fromStdString(landmark) << " is defined (" << QString::fromStdString(cur) << ")." << endl;
                emit infoChanged();
                break;
            }
			check = false;
            out << ERRORMSG << "Landmark " << QString::fromStdString(landmark) << " is not defined." << endl;
            emit infoChanged();
        }
    }

    std::vector<std::string> listgenericmetadata;
    listgenericmetadata.push_back("Skin_thorax");
    listgenericmetadata.push_back("Skin_neck");
    listgenericmetadata.push_back("Skin_pelvis");
    listgenericmetadata.push_back("Skin_left_leg");
    listgenericmetadata.push_back("Skin_right_leg");
    listgenericmetadata.push_back("Skin_left_arm");
    listgenericmetadata.push_back("Skin_right_arm");
    for (auto const& genemetadata : listgenericmetadata) {
        if (hbmref.metadata().hasGenericmetadata(genemetadata)) {
            out << INFO << "Genericmetadata " << QString::fromStdString(genemetadata) << " is defined." << endl;
            emit infoChanged();
        }
        else {
			check = false;
			out << ERRORMSG << "Genericmetadata " << QString::fromStdString(genemetadata) << " is not defined." << endl;
            emit infoChanged();
        }
    }
	std::vector<std::string> listentity;
	listentity.push_back("Left_tibia");
	listentity.push_back("Right_tibia");
	listentity.push_back("Left_femur");
	listentity.push_back("Right_femur");
	for (auto const& entity : listentity) {
		std::vector<std::string> syn = anatomydb::getSynonymList(entity);
		for (auto const& cur : syn) {
			if (hbmref.metadata().hasEntity(cur)) {
				out << INFO << "Entity " << QString::fromStdString(entity) << " is defined (" << QString::fromStdString(cur) << ")." << endl;
				emit infoChanged();
				break;
			}
			check = false;
			out << ERRORMSG << "Entity " << QString::fromStdString(entity) << " is not defined." << endl;
			emit infoChanged();
		}
	}

	if (!check) {//some metada are missing
		out << ERRORMSG << "Metadata are incomplete to perform an ANSUR personnalisation." << endl;
		return;
	}

    anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
    ff.landmark().add("Lateral_epicondyle_of_left_femur", hbmref.metadata().landmark("Lateral_epicondyle_of_left_femur").position(hbmref.fem()));
    ff.landmark().add("Medial_epicondyle_of_left_femur", hbmref.metadata().landmark("Medial_epicondyle_of_left_femur").position(hbmref.fem()));
    ff.landmark().add("Lateral_point_lateral_condyle_of_left_tibia", hbmref.metadata().landmark("Lateral_point_lateral_condyle_of_left_tibia").position(hbmref.fem()));
    ff.landmark().add("Medial_point_medial_condyle_of_left_tibia", hbmref.metadata().landmark("Medial_point_medial_condyle_of_left_tibia").position(hbmref.fem()));
    ff.landmark().add("Tip_lateral_malleolus_of_left_fibula", hbmref.metadata().landmark("Tip_lateral_malleolus_of_left_fibula").position(hbmref.fem()));
    ff.landmark().add("Tip_medial_malleolus_of_left_tibia", hbmref.metadata().landmark("Tip_medial_malleolus_of_left_tibia").position(hbmref.fem()));

	definePlaneSection(hbmref, "Left_tibia", "Left_tibia_knee", "Medial_tubercule_of_left_tibia", "Anterior_neck_of_left_talus", "Skin_left_leg", 0.3);
}


void Kriging::definePlaneSection(piper::hbm::HumanBodyModel& model, std::string const& entityname, std::string const& entityframename, std::string const& proxlandmark, std::string const& distlandmark, std::string const& skin, double const position) {
    Eigen::Vector3d axis;
    
	Coord prox = model.metadata().landmark(proxlandmark).position(model.fem());
	Coord dist = model.metadata().landmark(distlandmark).position(model.fem());

    //Coord prox(0, 0, 10);
    //Coord dist(0, 0, 100);

    axis = prox - dist;
    double lengthaxis = axis.norm();
    axis.normalize();
    Coord localcenter = prox + axis * lengthaxis * position;

	anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
	anatomydb::Frame entityFrame;

    ff.computeFrame(entityframename, entityFrame);
    entityFrame.translation() = localcenter;
    //entityFrame.setIdentity();
    //Coord entitycenter = entityFrame.translation();

    // re-orient entityFrame with axis 
    Eigen::Vector3d axisref = axis.cross(entityFrame.linear().col(2));
    axisref.normalize();
    double angle = acos(axis.dot(entityFrame.linear().col(2)));
    Eigen::AngleAxisd realign(-angle, axisref);
    Eigen::Isometry3d transformation;
    transformation.setIdentity();
    transformation = realign * transformation;



    std::cout << "angle : " << angle * 180 / 3.14159265359 << std::endl;
    std::cout << "localcenter : " << localcenter << std::endl;
    std::cout << "entityFrame : " << entityFrame.linear() << std::endl;
    std::cout << "transformation : " << transformation.linear() << std::endl;
    std::cout << "axisref : " << axisref << std::endl;

    Eigen::Isometry3d sectionframe = transformation * entityFrame;
    Eigen::Isometry3d sectionframeInv = sectionframe.inverse();

    std::cout << "-----" << std::endl;
    std::cout << "sectionframe : " << sectionframe.linear() << std::endl;
    std::cout << "axis : " << axis << std::endl;
    std::cout << "sectionframeY : " << sectionframe.linear().col(1) << std::endl;



	VId skinnode,skine2d;
	std::vector<ElemDef> skinelemdef;
    VId vid = model.metadata().genericmetadata(skin).get_groupElement2D();
    for (auto const& cur : vid)
        skine2d.insert(skine2d.end(), model.fem().getGroupElements2D(cur).get().begin(), model.fem().getGroupElements2D(cur).get().end());
    for (auto const& cur : skine2d) {
        skinelemdef.push_back(model.fem().getElement2D(cur).get());
        skinnode.insert(skinnode.end(), model.fem().getElement2D(cur).get().begin(), model.fem().getElement2D(cur).get().end());
    }
    std::sort(skinnode.begin(), skinnode.end());
    VId::iterator it;
    it = std::unique(skinnode.begin(), skinnode.end());
    skinnode.resize(std::distance(skinnode.begin(), it));

    std::cout << "i am here 0 " << std::endl;
    Eigen::Matrix4Xi elemdef;
    elemdef.resize(4, skinelemdef.size());
    int countE = 0;
    for (auto const& cur : skinelemdef) {
        int countnid = 0;
        for (auto const& nid : cur) {
            elemdef(countnid, countE) = cur[countnid];
            countnid++;
        }
        if (countnid < 3)
            elemdef(countnid++, countE) = -1;
        countE++;
    }
    std::cout << "i am here 1 " << std::endl;


    // find nodes closest to the plan (< distcriterion)
    Eigen::Matrix3Xd coordnodes;
    coordnodes.resize(4, skinnode.size());
    int count = 0;
    for (auto const& cur : skinnode) {
        coordnodes(0, count) = cur;
        coordnodes.col(count).segment(1, 3) = sectionframeInv * model.fem().getNode(cur).get();
        count++;
    }
    std::cout << "i am here 2 " << std::endl;

    double distcriterion=10.0; 
    Eigen::Matrix<bool, Dynamic, 1> localdist = abs(coordnodes.col(2).array()) < distcriterion;
    std::cout << "max : " << coordnodes.col(3).cwiseAbs().maxCoeff() << std::endl;
    std::cout << "min : " << coordnodes.col(3).cwiseAbs().minCoeff() << std::endl;
    std::cout << "max : " << localdist.maxCoeff() << std::endl;
    std::cout << "min : " << localdist.minCoeff() << std::endl;
    VectorXi I = VectorXi::LinSpaced(localdist.size(), 0, localdist.size() - 1);
    I.conservativeResize(std::stable_partition(
        I.data(), I.data() + I.size(), [&localdist](int i){return localdist(i); }) - I.data());

    std::cout << "size coordnodes : " << coordnodes.size() << std::endl;
    std::cout << "size I : " << I.size() << std::endl;


    //// get element definition that include these nodes
    //for (size_t j = 0; j < I.size(); ++j) {
    //    int cur = coordnodes(0,I(j));


    //}


}



}

}
