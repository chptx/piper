#include "Kriging.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <utility>
#include <functional>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Metadata.h"
#include "hbm/Landmark.h"
#include "hbm/Helper.h"

#include <vtkProperty.h>

namespace piper {
    namespace kriging {
using namespace hbm;


ModelTableSimple::ModelTableSimple(std::set<std::string>& listnames, QObject *parent) : QAbstractListModel(parent) {
    construct(listnames);
}

int ModelTableSimple::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 1;
}

int ModelTableSimple::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return items.count();
}

QVariant ModelTableSimple::data(const QModelIndex &index, int role) const {
    switch (role) {
    case NameRole:
    default:
        return items[index.row()]->m_name;
    }
}

QHash<int, QByteArray> ModelTableSimple::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";

    return roles;
}

bool ModelTableSimple::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
    case NameRole: items[index.row()]->m_name = value.toString(); break;
    }
    emit dataChanged(index, index);
    return true;
}

void ModelTableSimple::construct(const std::set<std::string>& listnames) {
    items.clear();
    this->beginResetModel();
    for (auto it = listnames.begin(); it != listnames.end(); ++it)
        items.append(new ModeItem(QString::fromStdString(*it)));
    this->endResetModel();
}


Qt::ItemFlags ModelTableSimple::flags(const QModelIndex &index) const {
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void ModelTableSimple::clear() {
    items.clear();
    this->beginResetModel();
    this->endResetModel();
}



Kriging::Kriging()
    : model_controlPointsSource(new ModelTableSimple())
    , m_currentControlPointSource("")
{
    connect(&Context::instance(), &Context::modelChanged, this, &Kriging::kriging);
    connect(this, &Kriging::modelChanged, &Context::instance(), &Context::modelChanged);
    connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::availableControlPointsChanged);
    connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::updateDisplayControlPointsSource);
    
    kriging();
}

Kriging::~Kriging() {
    m_nodes.clear();
    if (model_controlPointsSource != nullptr) {
        model_controlPointsSource->clear();
        delete model_controlPointsSource;
    }
}


void Kriging::kriging()
{
}

bool Kriging::doKriging(){
   

    if(Context::instance().project().model().empty()){
        pInfo() << ERRORMSG << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
        pCritical() << QStringLiteral("while trying to apply kriging deformation : no model.") ;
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
        pInfo() << FAILEDMSG << "The model provided does not contain either nodes or ControlPoints, or the number of source and target controlpoints do not match.";
        pCritical() << QStringLiteral("while trying to apply kriging deformation : no control points.") ;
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
        pInfo() << FAILEDMSG << "The model provided does not properly specify source and target controlpoints sets.";
        pCritical() << QStringLiteral("while trying to apply kriging deformation : no control points.") ;
        return false;
    }

    pInfo() << SUCCESS << "Loaded model and control points." ;
    
    if (ctrlPtSrc->getWeight().size()>0 || ctrlPtTarget->getWeight().size()>0){
        if(ctrlPtTarget->getWeight().size()==0)
            ctrlPtWeight=&ctrlPtSrc->getWeight();
        else if (ctrlPtSrc->getWeight().size()==0)
            ctrlPtWeight=&ctrlPtTarget->getWeight();
        else {
            ctrlPtWeight=nullptr;
            pInfo() << FAILEDMSG << "Ignoring weights because both source and target control points are defining weights. Please define only one set of weights.";
        }
    }

    if(ctrlPtWeight != nullptr)
        if(ctrlPtWeight->size() != ctrlPtSrc->getNbControlPt() && ctrlPtWeight->size() != ctrlPtSrc->getGroupNodeId().size())
        {
            ctrlPtWeight=nullptr;
            pInfo() << FAILEDMSG << "Ignoring weights because size mismatch with control points.";
        }

    try{
    KrigingPiperInterface kriging;
    pInfo() << INFO << "Preparing system matrices for " << ctrlPtSrc->getNbControlPt() << " controlpoints";
    if(ctrlPtWeight!=nullptr){
        pInfo() << " and " << ctrlPtWeight->size() << " weights.";
        if(ctrlPtSrc->getControlPt3dCont().size()>0 && ctrlPtTarget->getControlPt3dCont().size()>0)
            kriging.setControlPoints(ctrlPtSrc->getControlPt3dCont(),ctrlPtTarget->getControlPt3dCont(),*ctrlPtWeight);
        else if (ctrlPtSrc->getGroupNodeId().size()>0 && ctrlPtTarget->getGroupNodeId().size()>0)
            kriging.setControlPoints(piper::Context::instance().project().model().fem(),ctrlPtSrc->getGroupNodeId(),ctrlPtTarget->getGroupNodeId(),*ctrlPtWeight);
    }
    else{
        pInfo() << ".";
        if(ctrlPtSrc->getControlPt3dCont().size()>0 && ctrlPtTarget->getControlPt3dCont().size()>0)
            kriging.setControlPoints(ctrlPtSrc->getControlPt3dCont(),ctrlPtTarget->getControlPt3dCont());
        else if (ctrlPtSrc->getGroupNodeId().size()>0 && ctrlPtTarget->getGroupNodeId().size()>0)
            kriging.setControlPoints(piper::Context::instance().project().model().fem(),ctrlPtSrc->getGroupNodeId(),ctrlPtTarget->getGroupNodeId());

    }
    pInfo() << SUCCESS << "Prepared system matrices.";
    kriging.compute();
    pInfo() << SUCCESS << "Computed Kriging sytem.";
    pInfo() << INFO << "Applying deformation to " << hbmref.fem().getNodes().size() << " nodes.";
    kriging.clearSystemMatrix();
    // copy fem nodes
    m_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
    kriging.applyDeformation(hbmref.fem().getNodes(), &m_nodes);
    pInfo() << SUCCESS << "Applied deformation to " << hbmref.fem().getNodes().size() << " nodes.";
    pInfo() << DONE << QStringLiteral("Applied Kriging deformation to the model.") ;
    }
    catch(std::exception e){
        pInfo() << FAILEDMSG << e.what();
        pCritical() << QStringLiteral("Error while applying kriging deformation to the model.") ;
        return false;
    }


  

    return true;
}

void Kriging::loadCtrlPtSrc(std::string const& filename, std::string const& name) {

    CtrlPtLoader myLoader(filename);
    HumanBodyModel& hbmref = Context::instance().project().model();
    Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();

    InteractionControlPoint  * ctrlPtSrc = nullptr;
    InteractionControlPoint  * ctrlPtTarget = nullptr;
    std::vector<double> const* ctrlPtWeight = nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if (ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt = ctrlPtCont.end();

    //store data in a ctrlptset
    InteractionControlPoint ctrlPt(name);
    ctrlPt.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE);
    auto it = myLoader.getData().begin();
    int i = 0;
    hbm::Coord tempCoord;
    while (it != myLoader.getData().end()){
        if (i == 0){
            tempCoord[0] = *it;
        }
        else if (i == 1){
            tempCoord[1] = *it;
        }
        else if (i >= 2){
            tempCoord[2] = *it;
            ctrlPt.getControlPt3dCont().push_back(tempCoord);
        }

        if (i >= 2)
            i = 0;
        else
            ++i;
        ++it;
    }

    ctrlPt.move3DPointsToFEModel(hbmref.fem());
    hbmref.metadata().addInteractionControlPoint(ctrlPt);

}


void Kriging::loadCtrlPtSrc(QUrl filename, QString const& name){
  
    if(Context::instance().project().model().empty()){
        pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
        pCritical() << QStringLiteral("while loading control points : no  model.") ;
        return;
    }

    loadCtrlPtSrc(filename.toLocalFile().toStdString(), name.toStdString());
    m_controlPointsSource.insert(name.toStdString());
    if (Context::instance().project().model().metadata().hasInteractionControlPoint(name.toStdString())) {
        size_t nb = Context::instance().project().model().metadata().interactionControlPoint(name.toStdString()).getNbControlPt();
        pInfo() << SUCCESS << "loaded source control points: " << name << " with " << nb << " control points.";
    }
    emit this->controlPointsSourceChanged();

}

void  Kriging::loadCtrlPtDest(QUrl filename){
  
    if(Context::instance().project().model().empty()){
        pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully." ;
        pCritical() << QStringLiteral("while loading control points : no  model.") ;
        return;
    }
    //CtrlPtLoader myLoader(filename.toLocalFile().toStdString());


    //HumanBodyModel& hbmref=Context::instance().project().model();
    //Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    //
    //InteractionControlPoint  * ctrlPtSrc=nullptr;
    //InteractionControlPoint  * ctrlPtTarget=nullptr;
    //std::vector<double> const* ctrlPtWeight=nullptr;
    //auto itFirstCtrlPt = ctrlPtCont.begin();
    //auto itSecondCtrlPt = ctrlPtCont.begin();
    //if(ctrlPtCont.size()>1)
    //    ++itSecondCtrlPt;
    //else
    //    itSecondCtrlPt=ctrlPtCont.end();

    ////store data in a ctrlptset
    //InteractionControlPoint ctrlPt;
    //ctrlPt.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET);
    //auto it=myLoader.getData().begin();
    //int i=0;
    //hbm::Coord tempCoord;
    //while(it!=myLoader.getData().end()){
    //    if(i==0){
    //        tempCoord[0]=*it;}
    //    else if(i==1){
    //        tempCoord[1]=*it;}
    //    else if(i>=2){
    //        tempCoord[2]=*it;
    //        ctrlPt.getControlPt3dCont().push_back(tempCoord);
    //    }
    //    
    //    if(i>=2)
    //        i=0;
    //    else
    //        ++i;
    //    ++it;
    //}

    ////add ctrl pt to hbm
    //if(itSecondCtrlPt==ctrlPtCont.end()){
    //    if( itFirstCtrlPt==ctrlPtCont.end()) //no ctrl pt defined
    //    {
    //        Id id=0;    
    //        ctrlPt.reSetControlPtId(id);
    //        auto result = ctrlPtCont.insert(std::make_pair(id,ctrlPt));
    //        ctrlPtTarget = &(*result.first).second;
    //        std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtCont.begin()).second.getControlPt3dCont().size()<<std::endl;
    //    }
    //    else{ //first ctrl pt already defined
    //        if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET 
    //            || (*itFirstCtrlPt).second.getControlPointRole()!=InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){ // first ctrlpt is target or undefined or whatever
    //                Id id=0;    
    //                ctrlPt.reSetControlPtId(id);
    //                (*itFirstCtrlPt).second.clearCtrlPtFromFEModel(Context::instance().project().model().fem());
    //                (*itFirstCtrlPt).second=ctrlPt;
    //                ctrlPtTarget=&(*itFirstCtrlPt).second;
    //                std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*itFirstCtrlPt).second.getControlPt3dCont().size()<<std::endl;
    //        }
    //        else{ //first ctrl pt is source
    //            Id id;
    //            auto idIt=(*itFirstCtrlPt).second.getContrPtId().begin();
    //            if (idIt!=(*itFirstCtrlPt).second.getContrPtId().end()){
    //                if(*idIt==1)
    //                    id=0;
    //                else
    //                    id=1;
    //            }
    //            ctrlPt.reSetControlPtId(id);
    //            auto ret =  ctrlPtCont.insert(std::make_pair(id,ctrlPt));
    //            if (!ret.second)
    //                std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
    //            ctrlPtTarget = &(*ret.first).second;
    //            std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*(++ctrlPtCont.begin())).second.getControlPt3dCont().size()<<std::endl;
    //        }
    //    }
    //}
    //else if(itFirstCtrlPt!=ctrlPtCont.end()){ // second ctrl pt defined and first as well
    //    if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
    //        ctrlPtSrc=&(*itSecondCtrlPt).second;
    //        ctrlPtTarget=&(*itFirstCtrlPt).second;
    //    }
    //    else {
    //        ctrlPtSrc=&(*itFirstCtrlPt).second;
    //        ctrlPtTarget=&(*itSecondCtrlPt).second;
    //    }
    //    Id id;
    //    auto idIt=ctrlPtTarget->getContrPtId().begin();
    //    if (idIt!=ctrlPtTarget->getContrPtId().end()) //if target already has an id, takeit
    //        id=*idIt;    
    //    else{
    //        auto idIt2=ctrlPtSrc->getContrPtId().begin();
    //        if (idIt2!=ctrlPtSrc->getContrPtId().end() && *idIt2!=0) //if source has an id and its not 0 use 0, otherwise use 1
    //            id=0;
    //        else
    //            id=1;
    //    }
    //    ctrlPt.reSetControlPtId(id);
    //    ctrlPtSrc->moveFEModelNodeSIdTo3DPoints(Context::instance().project().model().fem()); //hack to temporarily free potential ids used by ctrlptsrc and keep id list contiguous
    //    ctrlPtTarget->clearCtrlPtFromFEModel(Context::instance().project().model().fem());
    //    *ctrlPtTarget=ctrlPt;
    //    (*ctrlPtSrc).setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE);
    //            std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtSrc).getControlPt3dCont().size()<<std::endl;
    //            std::cerr<<"ctrlPtsize : "<<ctrlPtCont.size()<<" nbCtrPt "<<(*ctrlPtTarget).getControlPt3dCont().size()<<std::endl;
    //}

    //if(ctrlPtSrc!=nullptr && ctrlPtSrc->getControlPt3dCont().size()>0)
    //    ctrlPtSrc->move3DPointsToFEModel(Context::instance().project().model().fem()); //reverting previous hack
    //if(ctrlPtTarget!=nullptr)
    //    ctrlPtTarget->move3DPointsToFEModel(Context::instance().project().model().fem());


    pInfo() << SUCCESS << "Loaded model and control points."<<endl;
}

void  Kriging::loadCtrlPtNugget(QUrl filename){
  
    if(Context::instance().project().model().empty()){
        pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
        pCritical() << QStringLiteral("while loading control points : no  model.") ;
        return;
    }
    CtrlPtLoader myLoader(filename.toLocalFile().toStdString());


    HumanBodyModel& hbmref=Context::instance().project().model();
    Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    std::vector<double> * ctrlPtWeight=nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if(ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt=ctrlPtCont.end();

    if(itFirstCtrlPt==ctrlPtCont.end() && itSecondCtrlPt==ctrlPtCont.end()){
        pInfo() << FAILEDMSG << "Cannot set weight if no control points defined.";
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
       
  
    
    pInfo() << SUCCESS << "Loaded model and control points.";

      
    }

void Kriging::setResultinHistory(QString const& historyName) {
    FEModel& femodel = Context::instance().project().model().fem(); //shortcut
    // to date, kriging breaks history as it add odes as metadata inside kriging module instead inside the upcoming metadata module
    Context::instance().addNewHistory(historyName);
    // copy new nodes coordinates in the current model in history
    for (auto it = m_nodes.begin(); it != m_nodes.end(); ++it) {
        femodel.getNode((*it)->getId()).set((*it)->get());
    }
    std::string curmodel = Context::instance().project().model().fem().getcurrentModelId();
    pInfo() << DONE << "Model after Kriging deformation is saved in histoy as " << curmodel;
    emit modelChanged();
}


QString Kriging::getValidControlPointSetName() const {

    Metadata::InteractionControlPointCont & ctrlPtCont = Context::instance().project().model().metadata().interactionControlPoints();
    std::string trame("ControlPoints");
    std::string validname(trame);
    // find history name that starts with trame
    std::vector<unsigned int> storenumber;
    for (auto const& ctrlpt : ctrlPtCont) {
        if (trame == ctrlpt.first)
            storenumber.push_back(0);
        else {
            std::size_t pos = ctrlpt.first.find_last_of("_");
            if (pos != std::string::npos && trame == ctrlpt.first.substr(0, pos)) {// possibliy an auto increment name
                std::string check = ctrlpt.first.substr(pos + 1, std::string::npos);
                bool poscheck1 = check.find_last_not_of("0123456789") == std::string::npos;
                bool poscheck2 = check.find_first_of("0123456789") == 0;
                if (poscheck1 && poscheck2) {
                    int number;
                    std::stringstream os(check);
                    os >> number;
                    storenumber.push_back(number);
                }
            }
        }
    }
    if (storenumber.size() > 0) {
        std::sort(storenumber.begin(), storenumber.end());
        unsigned int number = storenumber.back();
        std::stringstream ss;
        number += 1;
        ss << number;
        std::string newnumber;
        ss >> newnumber;
        validname = trame + "_" + newnumber;
    }
    else
        validname = trame + "_0";
    return QString::fromStdString(validname);
}

QStringList Kriging::availableControlPoints() const {
    Metadata::InteractionControlPointCont & ctrlPtCont = Context::instance().project().model().metadata().interactionControlPoints();
    QStringList list;
    list.append("Select");
    for (auto const& cur : ctrlPtCont) {
        if (m_controlPointsSource.find(cur.first) == m_controlPointsSource.end())
            list.append(QString::fromStdString(cur.first));
    }
    return list;
}

ModelTableSimple* Kriging::controlPointsSource() const {
    model_controlPointsSource->clear();
    if (m_controlPointsSource.size() > 0)
        model_controlPointsSource->construct(m_controlPointsSource);
    return model_controlPointsSource;
}

void Kriging::addControlPointsSource(QString const& name) {
    m_controlPointsSource.insert(name.toStdString());
    emit this->controlPointsSourceChanged();
}

void Kriging::removeControlPointsSource(QString const& name) {
    m_controlPointsSource.erase(name.toStdString());
    emit this->controlPointsSourceChanged();
}

void Kriging::updateDisplayControlPointsSource() {
    resetActorsControlPointsSource();
    piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
    piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
    //
    for (auto const& curset : m_controlPointsSource)  {
        std::vector<Coord> curvcoord;
        metadata.interactionControlPoint(curset).getCoordControlPoint(fem, curvcoord);
        //
        if (curvcoord.size() > 0) {
            int n = 0;
            for (auto const& curcoord : curvcoord) {
                vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curcoord[0], curcoord[1], curcoord[2], SPHERE_SIZE);
                pointActor->SetName(curset + std::to_string(n));
                drawnControlPointsSource[curset].push_back(pointActor);
                Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, true);
                Context::instance().display().SetObjectColor(pointActor->GetName(), 1, 1, 1);
                n++;
            }
        }
    }
    Context::instance().display().Refresh();
}

void Kriging::updateDisplayCurrentControlPointsSource() {
    piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
    piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
    // reset color
    for (auto const& curset : m_controlPointsSource)  {
        size_t ncoord = metadata.interactionControlPoint(curset).getNbControlPt();
        for (size_t n = 0; n < ncoord; n++)
            Context::instance().display().SetObjectColor(curset + std::to_string(n), 1, 1, 1);
    }
    //set curretn in red
    if (m_currentControlPointSource.size() > 0) {
        size_t ncoord = metadata.interactionControlPoint(m_currentControlPointSource).getNbControlPt();
        for (size_t n = 0; n < ncoord; n++)
            Context::instance().display().SetObjectColor(m_currentControlPointSource + std::to_string(n), 1, 0, 0);
    }
    Context::instance().display().Render();
}

void Kriging::setCurrentControlPointSource(QString const& name) {
    m_currentControlPointSource = name.toStdString();
    emit this->updateDisplayCurrentControlPointsSource();
}



void Kriging::resetActorsControlPointsSource() {
    for (auto const& cur : drawnControlPointsSource) {
        int n = 0;
        for (auto const& curcur : cur.second) {
            Context::instance().display().RemoveActor(cur.first + std::to_string(n));
            n++;
        }
    }
    drawnControlPointsSource.clear();
}



}

}
