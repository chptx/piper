#include "ScalingParameter.h"

#include <QDebug>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QtQuick>
#include <utility>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/XMLValidationProcess.h"

#include <fstream>

namespace piper {
    namespace scalingparameter {
using namespace hbm;


TableParameterModel::TableParameterModel( std::set<std::string> listnames, QObject *parent): QAbstractListModel (parent) {
	construct( listnames);
}

int TableParameterModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    qDebug("columnCount");
    return 2;
}

int TableParameterModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	qDebug("columnCount");
	return items.count();
}

QVariant TableParameterModel::data(const QModelIndex &index, int role) const {
	std::cout << "data " << role << std::endl;
    switch (role) {
        case NameRole: return items[index.row()]->m_name;
        case ValueRole: return items[index.row()]->m_scalefactor;
    }
}

QHash<int, QByteArray> TableParameterModel::roleNames() const {
	std::cout << "roleNames "  << std::endl;
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";
    roles[ValueRole] = "ValueRole";

    return roles;
}

bool TableParameterModel::setData(const QModelIndex &index, const QVariant &value, int role) {
	std::cout << "setData "  << std::endl;
    switch (role) {
        case NameRole: items[index.row()]->m_name = value.toString(); break;
        case ValueRole: items[index.row()]->m_scalefactor = value.toDouble(); break;
    }
    emit dataChanged(index, index);
    return true;
}

void TableParameterModel::construct( const std::set<std::string>& listnames) {
	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
		items.append( new ModelParameterItem(QString::fromStdString(*it), 1.0));
	}
	emit dataChanged(index(0, 0), index(0, 0));
}


ScalingParameter::ScalingParameter(): m_tablemodel( nullptr)
{
	//why this?
    connect(&Context::instance(), &Context::modelFileChanged, this, &ScalingParameter::scaling);
    scaling(); 
}

QString ScalingParameter::info() const
{
    return m_info;
}

void ScalingParameter::scaling()
{
	QTextStream out(&m_info, QIODevice::WriteOnly);
	HumanBodyModel& hbmref=Context::instance().model();
	std::map<std::string, SId> listparam = hbmref.fem().getParameters().getListParameters();
	

	out << INFO << " Parameter defined in the model:" << endl;
	if (listparam.size()>0) {
		for (auto it = listparam.begin() ; it != listparam.end() ; ++it ) {
			out << QString::fromStdString(it->first) << "(" << it->second.size() << "), ";
			m_listparamnames.insert( it->first);
		}
		out << endl;
	}
	else
		out<< "No parameter is defined."<<endl;

    emit infoChanged();

}


TableParameterModel* ScalingParameter::getModel(  )  {
	std::cout << "pass model" << std::endl;
	 m_tablemodel=new TableParameterModel( m_listparamnames);
	// m_tablemodel->construct( m_listparamnames);
	return m_tablemodel;
}

void ScalingParameter::doScaling(){
   // m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
	Context::log() << START << QStringLiteral("Apply Scaling values to parameters...") << lendl;

	HumanBodyModel& hbmref=Context::instance().model();
	std::map<std::string, SId> listparam = hbmref.fem().getParameters().getListParameters();


	out << START << " Apply Scaling values to parameters..." <<  lendl;
	if (m_scalingvalues.size()>0) {
		for (auto it = m_scalingvalues.begin() ; it != m_scalingvalues.end() ; ++it ) {
			std::string curname=it->first;
			std::transform(curname.begin(), curname.end(), curname.begin(), ::tolower);
			if (listparam.find( curname) != listparam.end()) {
				applyscaling( hbmref, curname, listparam[curname], m_scalingvalues[it->first]);
			}
			else
				out << WARNING << " Parameter " <<  QString::fromStdString(curname) << "is not defined ni the model!" << lendl;
		}
	}


	out << DONE << " Apply Scaling values to parameters..." <<  lendl;

    emit infoChanged();

	Context::log() << DONE << QStringLiteral("Apply Scaling values to parameters...") << lendl;
    return;
}

void ScalingParameter::loadScaling( QUrl filename) {
   // m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
 

	std::ifstream myFile;
    myFile.open(filename.toLocalFile().toStdString());
    if(!myFile.is_open()){
        std::cerr<<" unable to open "<<filename.toLocalFile().toStdString()<<std::endl;
        return;
    }
    std::cerr<<" open "<<filename.toLocalFile().toStdString()<<std::endl;
  
	std::string name;
    double value;
    std::string myString;
    while(!myFile.eof())
    {
        getline(myFile, myString);
        std::stringstream elem(myString.c_str());
        if (elem >> name >> value){
			m_scalingvalues[name] = value;
        }
    }

	myFile.close();

	out << INFO << " Scaling values file : " << filename.fileName() << endl;
	out << INFO << " Defind Scaling values : "  << endl;
	if (m_scalingvalues.size()>0) {
		for (auto it = m_scalingvalues.begin() ; it != m_scalingvalues.end() ; ++it ) {
			std::string curname=it->first;
			std::transform(curname.begin(), curname.end(), curname.begin(), ::tolower);
			out << QString::fromStdString(curname) << " = " << it->second << " " << endl;
		}
	}
	else
		out<< "No scaling value is defined in the file."<<endl;

    emit infoChanged();


    return;
}

void ScalingParameter::applyscaling( HumanBodyModel& hbm, std::string& name, SId& sid, double scalefactor) {
	for (auto it=sid.begin(); it!=sid.end(); ++it) {
		std::cout << name << " - " << *it << std::endl;
		FEModelParameter* curparam = hbm.fem().get<FEModelParameter>( *it);
		std::set<std::string> listnames = curparam->getListParameterNames();
		for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
			std::cout << *it << " - " ;
		}
		std::cout << std::endl;



		std::vector<double> curvalues = curparam->get( name);
		for (std::vector<double>::iterator itv=curvalues.begin(); itv!=curvalues.end(); ++itv) {
			*itv *= scalefactor;
		}
		curparam->setValue( name, curvalues);
	}
}


}

}