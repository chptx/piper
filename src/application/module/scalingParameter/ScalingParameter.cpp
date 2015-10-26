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

#include "hbm/IdGenerator.h"

#include <fstream>

namespace piper {
    namespace scalingparameter {
using namespace hbm;


TableParameterModel::TableParameterModel(std::map<std::string, double>& listnames, QObject *parent) : QAbstractListModel(parent) {
	construct( listnames);
}

int TableParameterModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 2;
}

int TableParameterModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	return items.count();
}

QVariant TableParameterModel::data(const QModelIndex &index, int role) const {
    switch (role) {
        case NameRole: return items[index.row()]->m_name;
        case ValueRole: return items[index.row()]->m_scalefactor;
    }
}

QHash<int, QByteArray> TableParameterModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";
    roles[ValueRole] = "ValueRole";

    return roles;
}

bool TableParameterModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
        case NameRole: items[index.row()]->m_name = value.toString(); break;
        case ValueRole: items[index.row()]->m_scalefactor = value.toDouble(); break;
    }
    emit dataChanged(index, index);
    return true;
}

//void TableParameterModel::construct( const std::set<std::string>& listnames) {
//	items.clear();
//	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
//		items.append( new ModelParameterItem(QString::fromStdString(*it), 1.0));
//	}
//	this->beginResetModel();
//	this->endResetModel();
//}

void TableParameterModel::construct( std::map<std::string, double> mapvalues) {
	items.clear();
	for (auto it=mapvalues.begin(); it!=mapvalues.end(); ++it) {
		items.append(new ModelParameterItem(QString::fromStdString(it->first), it->second));

		//QString curnam = QString::fromStdString(it->first);
		//// change value for this name
		//for (auto itt = this->items.begin() ; itt != this->items.end() ; ++itt ) {
		//	//if ((*itt)->m_name == curnam) {
		//		//std::cout << curnam.toStdString() << " - " << it->second << std::endl;
		//		(*itt)->m_scalefactor = it->second;
		//	//}
		//}
	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableParameterModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void TableParameterModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


ScalingParameter::ScalingParameter(): m_tablemodel( new TableParameterModel( ))
{
    connect(&Context::instance(), &Context::modelChanged, this, &ScalingParameter::scaling);
    scaling(); 
}

QString ScalingParameter::info() const
{
    return m_info;
}

void ScalingParameter::scaling()
{
	m_info.clear();
	m_tablemodel->clear();
	m_scalefactor.clear();

	QTextStream out(&m_info, QIODevice::WriteOnly);

	const Metadata::HbmParameterCont& hbmparam = Context::instance().model().metadata().hbmParameters();
	for (Metadata::HbmParameterCont::const_iterator it = hbmparam.begin(); it != hbmparam.end(); ++it) {
		m_scalefactor[it->first] = it->second.scaleFactor();
		std::cout << it->first << " - " << it->second.scaleFactor() << std::endl;

	}

	//HumanBodyModel& hbmref=Context::instance().model();
	//std::map<std::string, SId> listparam = hbmref.fem().getParameters().getListParameters();
	//m_listparamnames.clear();

	//out << INFO << " Parameter defined in the model:" << endl;
	//if (listparam.size()>0) {
	//	for (auto it = listparam.begin() ; it != listparam.end() ; ++it ) {
	//		out << QString::fromStdString(it->first) << "(" << it->second.size() << "), ";
	//		m_listparamnames.insert( it->first);
	//	}
	//	out << endl;
	//}
	//else
	//	out<< "No parameter is defined."<<endl;
	m_tablemodel->construct(m_scalefactor);
    emit infoChanged();

}


TableParameterModel* ScalingParameter::getModel(  )  {	
	return m_tablemodel;
}

void ScalingParameter::doScaling(){
    QTextStream out(&m_info, QIODevice::WriteOnly);
	Context::log() << START << QStringLiteral("Apply Scaling values to parameters...") << lendl;

	out << START << " Apply Scaling values to parameters..." << lendl;

	for (auto it = m_tablemodel->items.begin() ; it != m_tablemodel->items.end() ; ++it ) {
		m_scalefactor[(*it)->m_name.toStdString()] = (*it)->m_scalefactor;
		//std::cout << (*it)->m_name.toStdString() << " - " << (*it)->m_scalefactor << std::endl;
	}

	Metadata::HbmParameterCont& hbmparam = Context::instance().model().metadata().hbmParameters();
	for (Metadata::HbmParameterCont::iterator it = hbmparam.begin(); it != hbmparam.end(); ++it) {
		it->second.setScaleFactor(m_scalefactor[it->first]);
	}

	//HumanBodyModel& hbmref=Context::instance().model();
	//std::map<std::string, SId> listparam = hbmref.fem().getParameters().getListParameters();
	//out << START << " Apply Scaling values to parameters..." <<  lendl;
	//if (m_scalingvalues.size()>0) {
	//	for (auto it = m_scalingvalues.begin() ; it != m_scalingvalues.end() ; ++it ) {
	//		std::string curname=it->first;
	//		std::transform(curname.begin(), curname.end(), curname.begin(), ::tolower);
	//		if ((listparam.find( curname) != listparam.end()) && (m_scalingvalues[it->first]!=1)) {
	//			applyscaling( hbmref, curname, listparam[curname], m_scalingvalues[it->first]);
	//		}
	//		else if (listparam.find( curname) == listparam.end())
	//			out << WARNING << " Parameter " <<  QString::fromStdString(curname) << " is not defined in the model!" << lendl;
	//	}
	//}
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
    //std::cerr<<" open "<<filename.toLocalFile().toStdString()<<std::endl;
  
	std::map<std::string, double> scalingvalues;
	std::string name;
    double value;
    std::string myString;
    while(!myFile.eof())
    {
        getline(myFile, myString);
        std::stringstream elem(myString.c_str());
        if (elem >> name >> value){
			std::transform(name.begin(), name.end(), name.begin(), ::tolower);
			scalingvalues[name] = value;
        }
    }

	myFile.close();

	out << INFO << " Scaling values file : " << filename.fileName() << endl;
	out << INFO << " Defined Scaling values : "  << endl;
	if (scalingvalues.size()!=0) {
		for (auto it = scalingvalues.begin() ; it != scalingvalues.end() ; ++it ) {
			std::string curname=it->first;
			out << QString::fromStdString(curname) << " = " << it->second << " " << endl;
		}
	}
	else
		out<< "No scaling value is defined in the file."<<endl;


	m_tablemodel->construct( scalingvalues);

    emit infoChanged();


    return;
}

//void ScalingParameter::applyscaling( HumanBodyModel& hbm, std::string& name, SId& sid, double scalefactor) {
//    QTextStream out(&m_info, QIODevice::WriteOnly);
//	QString qname = QString::fromStdString( name);
//	FEModelParameters const& param = hbm.fem().getParameters();
//	for (auto it=sid.begin(); it!=sid.end(); ++it) {
//		out << INFO << "Apply Scaling factor for " << qname << ": " << QString::fromStdString(hbm.fem().infoId<FEModelParameter>(*it)) << lendl;
//		FEModelParameter* curparam = hbm.fem().get<FEModelParameter>( *it);
//		std::vector<double> curvalues = curparam->get( name);
//		for (std::vector<double>::iterator itv=curvalues.begin(); itv!=curvalues.end(); ++itv) {
//			*itv *= scalefactor;
//		}
//		curparam->setValue( name, curvalues);
//	}
//}


}

}