#include "EnvManager.h"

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
    namespace envmanager {
using namespace hbm;


TableEnvModel::TableEnvModel( const std::map<std::string, std::string>& mapvalues, QObject *parent): QAbstractListModel (parent) {
	construct( mapvalues);
}

int TableEnvModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 2;
}

int TableEnvModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	return items.count();
}

QVariant TableEnvModel::data(const QModelIndex &index, int role) const {
    switch (role) {
        case NameRole: return items[index.row()]->m_name;
        case ValueRole: return items[index.row()]->m_file;
    }
}

QVariantMap TableEnvModel::get(int idx) const {
	QVariantMap map;
	foreach(int k, roleNames().keys()) {
		map[roleNames().value(k)] = data(index(idx, 0), k);
	}
	return map;
}

QHash<int, QByteArray> TableEnvModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";
    roles[ValueRole] = "ValueRole";

    return roles;
}

bool TableEnvModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
        case NameRole: items[index.row()]->m_name = value.toString(); break;
        case ValueRole: items[index.row()]->m_file = value.toString(); break;
    }
    emit dataChanged(index, index);
    return true;
}


void TableEnvModel::construct( const std::map<std::string, std::string>& mapvalues) {
	items.clear();
	for (auto it=mapvalues.begin(); it!=mapvalues.end(); ++it) {
		std::cout << it->first << " - " << it->second << std::endl;
		items.append( new ModelParameterItem(QString::fromStdString(it->first), QUrl( QString::fromStdString( it->second))));
	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableEnvModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void TableEnvModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


EnvManager::EnvManager(): m_tablemodel( new TableEnvModel( ))
{
    connect(&Context::instance(), &Context::modelChanged, this, &EnvManager::update);
    update(); 
}

QString EnvManager::info() const
{
    return m_info;
}

void EnvManager::update()
{
	m_info.clear();
	m_tablemodel->clear();
	m_mapfile.clear();
	EnvironmentModels& env=Context::instance().environment();
	std::vector<std::string> list = env.getListNames();
	for(std::vector<std::string>::const_iterator it=list.begin(); it!=list.end(); ++it) {
		m_mapfile[*it]=env.getEnvironmentModel( *it).file();
	}

	m_tablemodel->construct( m_mapfile);
    emit infoChanged();

}

void EnvManager::addEnvModel( const QString& name, const QUrl& envmodelFile) {
	if (!name.isEmpty() && !envmodelFile.isEmpty()) {
		Context::instance().addenvModel( name, envmodelFile);
		update();
	}
}

void EnvManager::delEnvModel( const QString& name) {
	std::cout << "delete : " << name.toStdString() << std::endl;
	if (!name.isEmpty()) {
		Context::instance().environment().deleteEnvironmentModel( name.toStdString());
		update();
		emit Context::instance().modelChanged();
	}
}

TableEnvModel* EnvManager::getModel(  )  {	
	return m_tablemodel;
}



}

}