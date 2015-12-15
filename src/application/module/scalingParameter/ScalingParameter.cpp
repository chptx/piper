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
#include <string>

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

void TableParameterModel::construct( const std::set<std::string>& listnames) {
	items.clear();
	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
		items.append( new ModelParameterItem(QString::fromStdString(*it), 1.0));
	}
	this->beginResetModel();
	this->endResetModel();
}

void TableParameterModel::construct( std::map<std::string, double> mapvalues) {
	items.clear();
	for (auto it=mapvalues.begin(); it!=mapvalues.end(); ++it) {
		items.append(new ModelParameterItem(QString::fromStdString(it->first), it->second));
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
	connect(&Context::instance(), &Context::targetChanged, this, &ScalingParameter::scaling);
    scaling(); 
}

//QString ScalingParameter::info() const
//{
//    return m_info;
//}

void ScalingParameter::scaling()
{
	//m_info.clear();
	m_tablemodel->clear();
	m_scalefactor.clear();

	//QTextStream out(&m_info, QIODevice::WriteOnly);

	Metadata::HbmParameterCont& hbmparam = Context::instance().model().metadata().hbmParameters();
	std::list<ScalingParameterTarget>& hbmparamtarget = Context::instance().target().scalingparameter;
    for (Metadata::HbmParameterCont::iterator it = hbmparam.begin(); it != hbmparam.end(); ++it) {
        std::list<ScalingParameterTarget>::iterator itt = hbmparamtarget.begin();
        bool spy = false;
        for (auto itt = hbmparamtarget.begin(); itt != hbmparamtarget.end(); ++itt) {
            if (itt->hbmparameter == it->first) {
                spy = true;
                m_scalefactor[it->first] = itt->value();
                it->second.setScaleFactor(itt->value());
            }
        }

        if (!spy) {
            m_scalefactor[it->first] = it->second.scaleFactor();
            // add target
            ScalingParameterTarget newtarget;
            newtarget.setName(it->first);
            newtarget.hbmparameter = it->first;
            newtarget.setValue(it->second.scaleFactor());
            hbmparamtarget.push_back(newtarget);
        }

    }
	//for (std::list<ScalingParameterTarget>::const_iterator it = hbmparamtarget.begin(); it != hbmparamtarget.end(); ++it) {
	//	m_scalefactor[it->hbmparameter] = it->value();
	//	//std::cout << it->hbmparameter << " - " << it->value() << std::endl;

	//}
	m_tablemodel->construct(m_scalefactor);
    //emit infoChanged();

}


TableParameterModel* ScalingParameter::getModel(  )  {	
	return m_tablemodel;
}

void ScalingParameter::doScaling(){
    //QTextStream out(&m_info, QIODevice::WriteOnly);
	Context::log() << START << QStringLiteral("Apply Scaling values to parameters...") << lendl;

	//out << START << " Apply Scaling values to parameters..." << lendl;

	for (auto it = m_tablemodel->items.begin() ; it != m_tablemodel->items.end() ; ++it ) {
		m_scalefactor[(*it)->m_name.toStdString()] = (*it)->m_scalefactor;
		std::cout << (*it)->m_name.toStdString() << " - " << (*it)->m_scalefactor << std::endl;
	}
    // update targets
	std::list<ScalingParameterTarget>& hbmparamtarget = Context::instance().target().scalingparameter;
	for (std::list<ScalingParameterTarget>::iterator it = hbmparamtarget.begin(); it != hbmparamtarget.end(); ++it) {
		it->setValue(m_scalefactor[it->hbmparameter]);
	}

    //update metadaa
    Metadata::HbmParameterCont& hbmparam = Context::instance().model().metadata().hbmParameters();
    for (auto it = hbmparam.begin(); it != hbmparam.end(); ++it) {
        it->second.setScaleFactor(m_scalefactor[it->second.name()]);
    }

	//out << DONE << " Apply Scaling values to parameters..." <<  lendl;

    //emit infoChanged();

	Context::log() << DONE << QStringLiteral("Apply Scaling values to parameters...") << lendl;
    return;
}

void ScalingParameter::loadScaling( QUrl filename) {
   // m_info.clear();
    //QTextStream out(&m_info, QIODevice::WriteOnly);
 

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
            if (scalingvalues.find(name) != scalingvalues.end())
                scalingvalues[name] = value;
            else
                Context::log() << WARNING << " Parameter ( " << QString::fromStdString(name) << " ) is not defined in metadata of the model!" << endl;
        }

    }

	myFile.close();

    Context::log() << INFO << " Scaling values file : " << filename.fileName() << endl;
    Context::log() << INFO << " Defined Scaling values : " << endl;
	if (scalingvalues.size()!=0) {
		for (auto it = scalingvalues.begin() ; it != scalingvalues.end() ; ++it ) {
			std::string curname=it->first;
            Context::log() << QString::fromStdString(curname) << " = " << it->second << " " << endl;
		}
	}
	else
        Context::log() << "No scaling value is defined in the file." << endl;


	m_tablemodel->construct( scalingvalues);

    //emit infoChanged();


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