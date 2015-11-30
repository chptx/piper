#include "BodyDimTargetGen.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <utility>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"

//#include "bodyDimPers/bodyDimPersPiperInterface.h"

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Metadata.h"
#include "hbm/Landmark.h"


namespace piper {
    namespace BodyDimTargetGen {
using namespace hbm;

BodyDimTargetGen::BodyDimTargetGen()
{
    //connect(&Context::instance(), &Context::modelChanged, this, &BodyDimTargetGen::bodyDimTargetGen);
    connect(&Context::instance(), &Context::projectFileChanged, this, &BodyDimTargetGen::bodyDimTargetGen);
    bodyDimTargetGen();
}

QString BodyDimTargetGen::info() const
{
    return m_info;
}

void BodyDimTargetGen::bodyDimTargetGen()
{
    _bodyDb = std::make_shared<BodyDimDB::BodyDimDB>();
    if (!Context::instance().bodyDimDBFileName().toStdString().empty()){
        loadDB(QUrl::fromLocalFile(Context::instance().bodyDimDBFileName()));
    }
    else
    {
        loadDB(QUrl::fromLocalFile(QCoreApplication::applicationDirPath() + "/" + "gebod_dimdata.xml"));
        Context::instance().setBodyDimDBFileName(std::string(""));  //avoid storing database filename in piperproject as the one used is the default one in the application directory, therefore not relative to the project
    }
}

void BodyDimTargetGen::doBodyDimTargetGen(QString const& subjectType, QVariant const & use_percentile, QVariant const & isTransformAbsolute, QVariant const & isPosSeated, QString const& equationName, QStringList const& valuesNameVect, QVariant const& valuesQList, QVariant const& initialValuesQList ){
   // m_info.clear();
    /*

    QTextStream out(&m_info, QIODevice::WriteOnly);
    out << INFO << "test bodydimpers"<<endl;
    Context::log() << ERRORMSG << QStringLiteral("body dimension personalizing module") << lendl;

    emit infoChanged();

	if(!_reader.isDbLoaded()){
		out << INFO << "No DataBase - make sure that a DataBase is successfuly loaded."<<endl;
        Context::log() << ERRORMSG << QStringLiteral("while trying to apply BodyDimTargetGenonalization : no DataBase.") << lendl;
        emit infoChanged();
        return;
	}
    
   
    HumanBodyModel& hbmref=Context::instance().model();
    Metadata::InteractionControlPointCont  & ctrlPtCont = hbmref.metadata().interactionControlPoints();
    
    InteractionControlPoint  * ctrlPtSrc;
    InteractionControlPoint  * ctrlPtTarget;
   
    auto itFirstCtrlPt = ctrlPtCont.begin();
    auto itSecondCtrlPt = ctrlPtCont.begin();
    if(ctrlPtCont.size()>1)
        ++itSecondCtrlPt;
    else
        itSecondCtrlPt=ctrlPtCont.end();

    if((itFirstCtrlPt==ctrlPtCont.end() && itSecondCtrlPt==ctrlPtCont.end())
        ||(itFirstCtrlPt!=ctrlPtCont.end() && itSecondCtrlPt!=ctrlPtCont.end() && 
        ((*itFirstCtrlPt).second.getNbControlPt()==0 && (*itSecondCtrlPt).second.getNbControlPt()==0))
        ||((itFirstCtrlPt!=ctrlPtCont.end() && (*itFirstCtrlPt).second.getNbControlPt()==0))
        ){
        out << FAILEDMSG << "The model provided does not contain ControlPoints."<<endl;
        Context::log() << ERRORMSG << QStringLiteral("while trying to apply kriging BodyDimPersonalization : no control points.") << lendl;
        emit infoChanged();
        return;
    }

    //create + insert a second control point set in hbm
    if (itSecondCtrlPt==ctrlPtCont.end() && (*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
        ctrlPtSrc=&(*itFirstCtrlPt).second;
        
        InteractionControlPoint tempCtrlPtTarget = *ctrlPtSrc;
        //make sure we create new nodes in hbm for the new control points :
        tempCtrlPtTarget.duplicateCtrlPtFromFEModel(hbmref.fem());


        tempCtrlPtTarget.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET);
        Id id;
        auto idIt=ctrlPtSrc->getContrPtId().begin();
        if (idIt!=ctrlPtSrc->getContrPtId().end()){
            if(*idIt==1)
                id=0;
            else
                id=1;
        }
        tempCtrlPtTarget.reSetControlPtId(id);
        auto ret =  ctrlPtCont.insert(std::make_pair(id,tempCtrlPtTarget));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
        ctrlPtTarget = &(*ret.first).second;
        emit modelChanged();
    }
    else if(itFirstCtrlPt!=ctrlPtCont.end() && itSecondCtrlPt!=ctrlPtCont.end() 
        && (*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE 
        && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET){
        ctrlPtSrc=&(*itFirstCtrlPt).second;
        ctrlPtTarget=&(*itSecondCtrlPt).second;
    }
    else if(itFirstCtrlPt!=ctrlPtCont.end() && itSecondCtrlPt!=ctrlPtCont.end() 
        && (*itFirstCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET 
        && (*itSecondCtrlPt).second.getControlPointRole()==InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
        ctrlPtSrc=&(*itSecondCtrlPt).second;
        ctrlPtTarget=&(*itFirstCtrlPt).second;
    }
    else{
        out << FAILEDMSG << "The model provided does not properly specify source controlpoints sets."<<endl;
        Context::log() << ERRORMSG << QStringLiteral("while trying to apply kriging deformation : no source control points set.") << lendl;
        emit infoChanged();
        return;
    }

	if(ctrlPtSrc->getGroupNodeId().size()!=0 && ctrlPtTarget->getGroupNodeId().size()!= ctrlPtSrc->getGroupNodeId().size()){
		ctrlPtTarget->clearCtrlPtFromFEModel(hbmref.fem());
		ctrlPtTarget->getControlPt3dCont().resize(ctrlPtSrc->getGroupNodeId().size());
		ctrlPtTarget->move3DPointsToFEModel(hbmref.fem());
	}
	else if(ctrlPtSrc->getControlPt3dCont().size()!=0 && ctrlPtTarget->getControlPt3dCont().size()!= ctrlPtSrc->getControlPt3dCont().size()){
		ctrlPtTarget->getControlPt3dCont().resize(ctrlPtSrc->getControlPt3dCont().size());
	}


     Context::log() << SUCCESS << "Loaded DataBase and control points."<<endl;
    emit infoChanged();
    
    //ICI
	//revoir la maniere d'ajouter les control point a l'objet bodydimpers : 
    try{
    BodyDimPersPiperInterface bodyDimPers;
       if(ctrlPtSrc->getControlPt3dCont().size()>0 )
            bodyDimPers.setControlPoints(ctrlPtSrc->getControlPt3dCont());//,ctrlPtTarget->getControlPt3dCont());
        else if (ctrlPtSrc->getGroupNodeId().size()>0 )
            bodyDimPers.setControlPoints(piper::Context::instance().model().fem(),ctrlPtSrc->getGroupNodeId());//,ctrlPtTarget->getGroupNodeId());


       std::vector<std::pair<std::string, double > > valuesVect;
       std::vector<std::pair<std::string, double > > initialValuesVect;
		
	   for(int i=0;i<valuesNameVect.size();i++){
		   if(i<valuesNameVect.size() && i<valuesQList.toList().size())
				valuesVect.push_back(std::make_pair(valuesNameVect.at(i).toStdString(),valuesQList.toList().at(i).toDouble()));
	   	   if(i<valuesNameVect.size() && i<initialValuesQList.toList().size())
				initialValuesVect.push_back(std::make_pair(valuesNameVect.at(i).toStdString(),initialValuesQList.toList().at(i).toDouble()));

	   }



	bodyDimPers.init(piper::Context::instance().model(),_bodyDb); //passer la db en param
	bodyDimPers.queryDB(subjectType.toStdString(),use_percentile.toBool(),isTransformAbsolute.toBool(),equationName.toStdString(),valuesVect,initialValuesVect);
	bodyDimPers.generateTransformations(subjectType.toStdString(),isTransformAbsolute.toBool(),isPosSeated.toBool());
	bodyDimPers.updateTargetControlPoints();
    bodyDimPers.exportTargetControlPoints(hbmref.fem(),ctrlPtTarget->getGroupNodeId());
    	
	out << SUCCESS << "Generated target control points from anthropometric dimensions. ("<<hbmref.fem().getNodes().size()<<" control points)"<<endl;
    emit infoChanged();
    Context::log() << DONE << QStringLiteral("Generated target control points from anthropometric dimensions.") << lendl;
    }
    catch(std::exception e){
        out << FAILEDMSG << e.what() <<endl;
        Context::log() << FAILEDMSG << QStringLiteral("Error while Generating target control points from anthropometric dimensions : ")<<  e.what() << lendl ;
        emit infoChanged();
        return;
    }*/
    return;
}

void BodyDimTargetGen::loadDB(QUrl filename){
      //m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
  
    
	try{
		_reader.read(filename.toLocalFile().toStdString(), *_bodyDb);
	}
	    catch(std::exception e){
        out << FAILEDMSG << e.what() <<endl;
		Context::log() << FAILEDMSG << QStringLiteral("Error while loading database file ")<<filename.toLocalFile()<<" : "<<e.what()<< lendl;
        emit infoChanged();
        return;
    }

        if (_reader.isDbLoaded()){
            Context::instance().setBodyDimDBFileName(filename.toLocalFile().toStdString());
            Context::log() << SUCCESS << " BodyDimDB : " + filename.toLocalFile() + " successfully loaded" << lendl;
        }
}

}

}