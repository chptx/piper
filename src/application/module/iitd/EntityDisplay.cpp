#include "EntityDisplay.h"
#include "common/message.h"



namespace piper {
    namespace Web {
using namespace hbm;


 

TableEntityDisplayModel::TableEntityDisplayModel( std::set<std::string> listnames, QObject *parent): QAbstractListModel (parent) {
	construct( listnames);
}


int TableEntityDisplayModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 2;
}


int TableEntityDisplayModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	return items.count();
}


QVariant TableEntityDisplayModel::data(const QModelIndex &index, int role) const {
    switch (role) {
        case NameRole: return items[index.row()]->m_frameID;
        case ValueRole: 
        default:
            return items[index.row()]->m_frameOriginID;
    }
}


QHash<int, QByteArray> TableEntityDisplayModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[NameRole] = "NameRole";
    roles[ValueRole] = "ValueRole";

    return roles;
}

bool TableEntityDisplayModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
        case NameRole: items[index.row()]->m_frameID = value.toInt(); break;
        case ValueRole: items[index.row()]->m_frameOriginID = value.toInt(); break;
    }
    emit dataChanged(index, index);
    return true;
}

void TableEntityDisplayModel::construct( const std::set<std::string>& listnames) {
	items.clear();
	int i = 0;
	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
		items.append( new ModelParameterItem(i++, QString::fromStdString(*it)));
	}
	this->beginResetModel();
	this->endResetModel();
}


void TableEntityDisplayModel::construct( std::map<std::string, double> mapvalues) {
	for (auto it=mapvalues.begin(); it!=mapvalues.end(); ++it) {
		QString frmnam = QString::fromStdString(it->first);
		// change value for this name
		for (auto itt = this->items.begin() ; itt != this->items.end() ; ++itt ) {
				(*itt)->m_frameOriginID = it->second;
		}
	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableEntityDisplayModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void TableEntityDisplayModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


EntityDisplay::EntityDisplay(): m_tablemodel( new TableEntityDisplayModel( ))
{
    connect(&Context::instance(), &Context::modelChanged, this, &EntityDisplay::EntityDisplayEntities);
    EntityDisplayEntities(); 
}


QString EntityDisplay::info() const
{
    return m_info;
}

void EntityDisplay::EntityDisplayEntities(void){
	m_info.clear();
	m_tablemodel->clear();
	QTextStream out(&m_info, QIODevice::WriteOnly);
	
    if (!Context::instance().project().model().empty()) {
            hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
			piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
			m_listparamnames.clear();
            Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for(Metadata::EntityCont::const_iterator it = entities.begin() ; it != entities.end() ; ++it) {
                    out << QString::fromStdString(it->second.name()) ;
					std::string frameoriginstr = it->second.name();
					m_listparamnames.insert(frameoriginstr);
             }
        }

	m_tablemodel->construct( m_listparamnames);
    emit infoChanged();
 }



TableEntityDisplayModel* EntityDisplay::getModel(  )  {	
	return m_tablemodel;
} 
}

}
