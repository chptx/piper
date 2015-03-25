#include "Kriging.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>

#include <tinyxml/tinyxml2.h>

#include "common/Context.h"
#include "common/XMLValidationProcess.h"

#include "kriging/KrigingPiperInterface.h"


namespace piper {
    namespace kriging {
using namespace hbm;

QTextStream& SUCCESS(QTextStream& out)
{
    return out << "<font color=\"green\">[SUCCESS]</font> ";
}

QTextStream& INFO(QTextStream& out)
{
    return out << "<font color=\"blue\">[INFO]</font> ";
}

QTextStream& FAILED(QTextStream& out)
{
    return out << "<font color=\"red\">[FAILED]</font> ";
}

QTextStream& endl(QTextStream& out)
{
    return out << "<br/>";
}

Kriging::Kriging()
{
    connect(&Context::instance(), &Context::modelFileChanged, this, &Kriging::kriging);
    kriging();
}

QString Kriging::info() const
{
    return m_info;
}

void Kriging::kriging()
{
    m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
   
    out <<INFO<<"Test print kriging hello"<<endl;
    emit infoChanged();

    if(Context::instance().model().empty()){
        out << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully."<<endl;
        emit infoChanged();
        return;
    }
    HumanBodyModel& hbmref=Context::instance().model();
    Metadata::InteractionControlPointCont const & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    InteractionControlPoint const * ctrlPtSrc;
    InteractionControlPoint const * ctrlPtTarget;
    std::vector<double> const* ctrlPtWeight=nullptr;
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    itSecondCtrlPt++;
    if(hbmref.fem().getNbNode()==0 ||  itFirstCtrlPt==ctrlPtCont.end() || itSecondCtrlPt==ctrlPtCont.end() || (*itFirstCtrlPt).second.getPoint3dCont().size()==0 || (*itFirstCtrlPt).second.getPoint3dCont().size() != (*itSecondCtrlPt).second.getPoint3dCont().size()){
        out << FAILED << "The model provided does not contain either nodes or ControlPoints, or the number of source and target controlpoints do not match."<<endl;
        emit infoChanged();
        return;
    }
    
    if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::CONTROLPOINT_SOURCE && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::CONTROLPOINT_TARGET){
        ctrlPtSrc=&(*itFirstCtrlPt).second;
        ctrlPtTarget=&(*itSecondCtrlPt).second;
    }
    else if((*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::CONTROLPOINT_TARGET && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::CONTROLPOINT_SOURCE){
        ctrlPtSrc=&(*itSecondCtrlPt).second;
        ctrlPtTarget=&(*itFirstCtrlPt).second;
    }
    else{
        out << FAILED << "The model provided does not properly specify source and target controlpoints sets."<<endl;
        emit infoChanged();
        return;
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
            out << FAILED << "Ignoring weights because both source and target control points are defining weights. Please define only one set of weights."<<endl;
            emit infoChanged();
        }
    }

    if(ctrlPtWeight != nullptr)
        if(ctrlPtWeight->size() != ctrlPtSrc->getPoint3dCont().size())
        {
            out << FAILED << "Ignoring weights because size mismatch with control points."<<endl;
            emit infoChanged();
        }

    try{
    KrigingPiperInterface kriging;
    out << INFO << "Preparing system matrices for " <<ctrlPtSrc->getPoint3dCont().size()<<" controlpoints";
    if(ctrlPtWeight!=nullptr){
        out << " and " <<ctrlPtWeight->size()<<" weights."<<endl;
        kriging.setControlPoints(ctrlPtSrc->getPoint3dCont(),ctrlPtTarget->getPoint3dCont(),*ctrlPtWeight);
    }
    else{
        out << "."<<endl;
        kriging.setControlPoints(ctrlPtSrc->getPoint3dCont(),ctrlPtTarget->getPoint3dCont());
    }
    out << SUCCESS << "Prepared system matrices."<<endl;
    emit infoChanged();
    kriging.compute();
    out << SUCCESS << "Computed Kriging sytem."<<endl;
    out << INFO << "Applying deformation to "<<hbmref.fem().getNodes()->getSize()<<" nodes."<<endl;
    emit infoChanged();
    kriging.clearSystemMatrix();
    kriging.applyDeformation(*hbmref.fem().getNodes(),hbmref.fem().getNodes());
    out << SUCCESS << "Applied deformation to "<<hbmref.fem().getNodes()->getSize()<<" nodes."<<endl;
    emit infoChanged();
    }
    catch(std::exception e){
        out << FAILED << e.what() <<endl;
        emit infoChanged();
        return;
    }


  

    return;
}
}
}
