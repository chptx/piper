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
    
    if(hbmref.fem().getNbNode()==0 || ctrlPtCont.size()<2 || ctrlPtCont.at(0).getPoint3dCont().size()==0 || ctrlPtCont.at(0).getPoint3dCont().size() != ctrlPtCont.at(1).getPoint3dCont().size()){
        out << FAILED << "The model provided does not contain either nodes or ControlPoints, or the number of source and target controlpoints do not match."<<endl;
        emit infoChanged();
        return;
    }
    
    if(ctrlPtCont.at(0).getControlPointRole()==InteractionControlPoint::CONTROLPOINT_SOURCE && ctrlPtCont.at(1).getControlPointRole()==InteractionControlPoint::CONTROLPOINT_TARGET){
    }
    else if(ctrlPtCont.at(0).getControlPointRole()==InteractionControlPoint::CONTROLPOINT_TARGET && ctrlPtCont.at(1).getControlPointRole()==InteractionControlPoint::CONTROLPOINT_SOURCE){
    }
    else{
        out << FAILED << "The model provided does not properly specify source and target controlpoints sets."<<endl;
        emit infoChanged();
        return;
    }

    out << SUCCESS << "Loaded model and control points."<<endl;
    emit infoChanged();

    try{
    KrigingPiperInterface kriging;
    out << INFO << "Preparing system matrices for " <<hbmref.metadata().interactionControlPoints().at(0).getPoint3dCont().size()<<" controlpoints."<<endl;
    kriging.setControlPoints(hbmref.metadata().interactionControlPoints().at(0).getPoint3dCont(),hbmref.metadata().interactionControlPoints().at(1).getPoint3dCont());
    out << SUCCESS << "Prepared system matrices."<<endl;
    emit infoChanged();
    kriging.compute();
    out << SUCCESS << "Computed Kriging sytem."<<endl;
    out << INFO << "Applying deformation to "<<hbmref.fem().getNodes()->getSize()<<" nodes."<<endl;
    emit infoChanged();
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
