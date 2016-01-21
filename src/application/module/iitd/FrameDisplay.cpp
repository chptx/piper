#include "FrameDisplay.h"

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
//#include "ModelDisplayGLWidget.h"

#include <fstream>


namespace piper {
    namespace Webbed {
using namespace hbm;
using namespace iit;


 

TableFrameDisplayModel::TableFrameDisplayModel( std::set<std::string> listnames, QObject *parent): QAbstractListModel (parent) {
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
	construct( listnames);
}


int TableFrameDisplayModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 2;
}


int TableFrameDisplayModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	return items.count();
}


QVariant TableFrameDisplayModel::data(const QModelIndex &index, int role) const {
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
	std::cout <<"At line : "<< __LINE__ << "Role : " << role << "\r\n";
	std::cout <<  items[index.row()]->m_frameID <<"\r\n";
	//std::cout <<  items[index.row()]->m_frameOriginID <<"\r\n"; ;
    switch (role) {
        case NameRole: return items[index.row()]->m_frameID;
        case ValueRole: return items[index.row()]->m_frameOriginID;
    }
}


QHash<int, QByteArray> TableFrameDisplayModel::roleNames() const {
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";
    roles[ValueRole] = "ValueRole";

    return roles;
}

bool TableFrameDisplayModel::setData(const QModelIndex &index, const QVariant &value, int role) {
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
    switch (role) {
        case NameRole: items[index.row()]->m_frameID = value.toInt(); break;
        case ValueRole: items[index.row()]->m_frameOriginID = value.toInt(); break;
    }
    emit dataChanged(index, index);
    return true;
}

void TableFrameDisplayModel::construct( const std::set<std::string>& listnames) {
	items.clear();
	int i = 0;
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
		items.append( new FrameParameterItem(i++, QString::fromStdString(*it)));
	}
	this->beginResetModel();
	this->endResetModel();
}


void TableFrameDisplayModel::construct( std::map<std::string, double> mapvalues) {
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
	for (auto it=mapvalues.begin(); it!=mapvalues.end(); ++it) {
		QString frmnam = QString::fromStdString(it->first);
		// change value for this name
		for (auto itt = this->items.begin() ; itt != this->items.end() ; ++itt ) {
			//if ((*itt)->m_frameID == frmnam) {
				//std::cout << curnam.toStdString() << " - " << it->second << std::endl;
				(*itt)->m_frameOriginID = it->second;
			//}
		}
	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableFrameDisplayModel::flags(const QModelIndex &index) const {
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void TableFrameDisplayModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


FrameDisplay::FrameDisplay(): m_tablemodel( new TableFrameDisplayModel( )),modelDisplayGLWidget(0)
{
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
    connect(&Context::instance(), &Context::modelChanged, this, &FrameDisplay::FrameDisplayFrames);
	//modelDisplayGLWidget = new ModelDisplayGLWidget;
    FrameDisplayFrames();
	modelDisplayGLWidget = new ModelDisplayGLWidget;
}


QString FrameDisplay::info() const
{
    return m_info;
}

void FrameDisplay::FrameDisplayFrames(void){
	m_info.clear();
	m_tablemodel->clear();
	QTextStream out(&m_info, QIODevice::WriteOnly);
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
	
    if (!Context::instance().project().model().empty()) {
			//std::cout <<"At line : "<< __LINE__ << endl;
            hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
			//std::cout <<"At line : "<< __LINE__ << endl;
			piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
			m_listparamnames.clear();
			std::cout <<"At line : "<< __LINE__ << endl;
			const Frames& coordframes = m_fem.getFrames();
			std::cout <<"At line : "<< __LINE__ << endl;
			if (m_fem.getNbFrames() > 0) {
				std::cout << "Nb of  frames: " << m_fem.getNbFrames()
				<< " |" << endl;
			}
			std::cout <<"At line : "<< __LINE__ << endl;
			out << INFO << " Parsing Frame data" << endl;
			for (Frames::const_iterator it = coordframes.begin(); it != coordframes.end(); ++it)
			{
				const Id& id = coordframes.curId(it);
				//std::cout <<"At line : "<< __LINE__ << endl;
				const Frame* pFrame = coordframes.curDef(it);
				//std::cout <<"At line : "<< __LINE__ << endl;
				const Id& m_origin = pFrame->getOriginId();
				//std::cout <<"At line : "<< __LINE__ << endl;
				std::string frameoriginstr = std::to_string(m_origin);
				//std::cout << __LINE__ <<endl;
				out << QString::fromStdString(frameoriginstr);
				m_listparamnames.insert(frameoriginstr);
			}

        }

	m_tablemodel->construct( m_listparamnames);
    emit infoChanged();
 }



TableFrameDisplayModel* FrameDisplay::getModel(  )  {	
	return m_tablemodel;
}


void FrameDisplay::LoadFrames(void){
	QTextStream out(&m_info, QIODevice::WriteOnly);
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
    if (!Context::instance().project().model().empty()) {
			std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
            hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
			std::cout <<"At line : "<< __LINE__ << endl;
			piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
			std::cout <<"At line : "<< __LINE__ << endl;
			const Frames& coordframes = m_fem.getFrames();
			std::cout <<"At line : "<< __LINE__ << endl;
			if (m_fem.getNbFrames() > 0) {
				std::cout << "Nb of  frames: " << m_fem.getNbFrames()
				<< " |" << endl;
			}
			//std::cout <<"At line : "<< __LINE__ << endl;
			out << INFO << " Parsing Frame data" << endl;
			for (Frames::const_iterator it = coordframes.begin(); it != coordframes.end(); ++it)
			{
				const Id& id = coordframes.curId(it);
				//std::cout <<"At line : "<< __LINE__ << endl;
				const Frame* pFrame = coordframes.curDef(it);
				//std::cout <<"At line : "<< __LINE__ << endl;
				const Id& m_origin = pFrame->getOriginId();
				//std::cout <<"At line : "<< __LINE__ << endl;
				std::string frameoriginstr = std::to_string(m_origin);
				//std::cout <<"At line : "<< __LINE__ << endl;
				out << QString::fromStdString(frameoriginstr);
			}

        }
	std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
	m_tablemodel->construct( m_listparamnames);
    emit infoChanged();
 }


}

}
