#include "meshOptimizing.h"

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
    namespace meshoptimizing {
using namespace hbm;
using namespace piper::meshoptimizer;

TableQualityModel::TableQualityModel(std::map<std::string, double>& listnames, QObject *parent) : QAbstractListModel(parent) {
	//construct( listnames);
}

int TableQualityModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 3;
}

int TableQualityModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
	return items.count();
}

QVariant TableQualityModel::data(const QModelIndex &index, int role) const {
    switch (role) {
    case PartId: return items[index.row()]->m_partid;
    case PartName: return items[index.row()]->m_partname;
    case NumBefore: return items[index.row()]->m_critbefore;
    }
}

QHash<int, QByteArray> TableQualityModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[PartId] = "Part Id";
    roles[PartName] = "Part Name";
    roles[NumBefore] = "Number of elements before Optimization";

    return roles;
}

bool TableQualityModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
    case PartId: items[index.row()]->m_partid = value.toInt(); break;
    case PartName: items[index.row()]->m_partname = value.toString(); break;
    case NumBefore: items[index.row()]->m_critbefore = value.toInt(); break;
    }
    emit dataChanged(index, index);
    return true;
}

//void TableQualityModel::construct( const std::set<std::string>& listnames) {
//	items.clear();
//	for (auto it=listnames.begin(); it!=listnames.end(); ++it) {
//		items.append( new TableQualityItem(QString::fromStdString(*it), 1.0));
//	}
//	this->beginResetModel();
//	this->endResetModel();
//}

void TableQualityModel::construct(hbm::VId& vid, std::vector<std::string>& vname, std::vector<int>& vnum) {
	items.clear();
    for (size_t n = 0; n < vid.size(); n++) {
        items.append(new TableQualityItem(vid[n], QString::fromStdString(vname[n]), vnum[n]));

	}
	this->beginResetModel();
	this->endResetModel();
}

Qt::ItemFlags TableQualityModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if (index.column() > 0)
        flags |= Qt::ItemIsEditable;
    return flags;
}

void TableQualityModel::clear() {
	items.clear();
	this->beginResetModel();
	this->endResetModel();
}


MeshOptimizing::MeshOptimizing(): m_tablemodel( new TableQualityModel( ))
{
    connect(&Context::instance(), &Context::modelChanged, this, &MeshOptimizing::init);
    init();
}

QString MeshOptimizing::info() const
{
    return m_info;
}

void MeshOptimizing::init()
{
	m_info.clear();
	m_tablemodel->clear();
	m_scalefactor.clear();
    m_vid.clear();
    m_vnum.clear();
    m_vpartid.clear();
    m_vpartname.clear();

	QTextStream out(&m_info, QIODevice::WriteOnly);

    meshoptimizer::meshOptimizerInterface myoptimizer;
    myoptimizer.initialize(Context::instance().model());
    myoptimizer.computeMeshQuality();
    myoptimizer.identifyLowQualityGroup(0.2, m_vid, m_vnum);

    hbm::FEModel const& fem = Context::instance().model().fem();
    hbm::Id curid;
    std::string curname;
    std::string curkeyword;
    if (m_vid.size() > 0) {
        for (hbm::VId::const_iterator it = m_vid.begin(); it != m_vid.end(); ++it) {
            fem.getInfoId<hbm::GroupElements3D>(*it, curkeyword, curid, curname);
            m_vpartid.push_back(curid);
            m_vpartname.push_back(fem.get<hbm::GroupElements3D>(*it)->getName());
            m_vpartkeywords.push_back(curkeyword);
        }
    }


    m_tablemodel->construct(m_vpartid, m_vpartname, m_vnum);
    emit infoChanged();

}


TableQualityModel* MeshOptimizing::getModel(  )  {	
	return m_tablemodel;
}

void MeshOptimizing::doMeshOptim(){
     QTextStream out(&m_info, QIODevice::WriteOnly);
	//Context::log() << START << QStringLiteral("Apply Scaling values to parameters...") << lendl;

	//out << START << " Apply Scaling values to parameters..." << lendl;

	//for (auto it = m_tablemodel->items.begin() ; it != m_tablemodel->items.end() ; ++it ) {
	//	m_scalefactor[(*it)->m_name.toStdString()] = (*it)->m_scalefactor;
	//	//std::cout << (*it)->m_name.toStdString() << " - " << (*it)->m_scalefactor << std::endl;
	//}

	//Metadata::HbmParameterCont& hbmparam = Context::instance().model().metadata().hbmParameters();
	//for (Metadata::HbmParameterCont::iterator it = hbmparam.begin(); it != hbmparam.end(); ++it) {
	//	it->second.setScaleFactor(m_scalefactor[it->first]);
	//}


	out << DONE << " Apply Scaling values to parameters..." <<  lendl;

    emit infoChanged();

	Context::log() << DONE << QStringLiteral("Apply Scaling values to parameters...") << lendl;
    return;
}


}

}