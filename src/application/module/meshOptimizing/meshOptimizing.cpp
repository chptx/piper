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



int TableQualityModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return 4;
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
    case NumAfter: return items[index.row()]->m_critafter;
    }
}

QHash<int, QByteArray> TableQualityModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[PartId] = "Part Id";
    roles[PartName] = "Part Name";
    roles[NumBefore] = "Number of elements before Optimization";
    roles[NumAfter] = "Number of elements after Optimization";

    return roles;
}

bool TableQualityModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    switch (role) {
    case PartId: items[index.row()]->m_partid = value.toInt(); break;
    case PartName: items[index.row()]->m_partname = value.toString(); break;
    case NumBefore: items[index.row()]->m_critbefore = value.toInt(); break;
    case NumAfter: {
        //if (value.toInt() >= 0)
        items[index.row()]->m_critafter = value.toInt();
        break;
        }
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


MeshOptimizing::MeshOptimizing() : m_tablemodel(new TableQualityModel()), m_threshold(0.2)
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
    m_vid.clear();
    m_vnum.clear();
    m_vpartid.clear();
    m_vpartname.clear();

	QTextStream out(&m_info, QIODevice::WriteOnly);

    myoptimizer.reset();
    out << START << " Init mesh optimization to " << lendl;
    emit infoChanged();
    myoptimizer.initialize(Context::instance().model());
    out << DONE << " Init mesh optimization to " << lendl;
    out << START << " Compute mesh quality " << lendl;
    emit infoChanged();
    myoptimizer.computeMeshQuality();
    out << DONE << " Compute mesh quality " << lendl;
    emit infoChanged();
    myoptimizer.identifyLowQualityGroup(m_threshold, m_vid, m_vnum);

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
    Context::log() << START << QStringLiteral("Apply mesh optimization...") << lendl;
   
     QTextStream out(&m_info, QIODevice::WriteOnly);
     hbm::Id curid;
     std::string curname;
     std::string curkeyword;
     hbm::FEModel const& fem = Context::instance().model().fem();
     for (size_t n = 0; n < m_vid.size(); n++) {
         fem.getInfoId<hbm::GroupElements3D>(m_vid[n], curkeyword, curid, curname);
         out << INFO << " Apply mesh optimization to " << QString::fromStdString(fem.get<hbm::GroupElements3D>(m_vid[n])->getName()) <<
             " -" << curid << lendl;
         emit infoChanged();
         myoptimizer.optimizeMeshQuality(m_vid[n]);
     }
     myoptimizer.computeMeshQuality();
     myoptimizer.identifyLowQualityGroup(m_threshold, m_vidafter, m_vnumafter);


     hbm::VId::const_iterator itv;
     for (size_t n = 0; n < m_vid.size(); ++n) {
         itv = std::find(m_vidafter.begin(), m_vidafter.end(), m_vid[n]);
         if (itv != m_vidafter.end()) {
             size_t nn = itv - m_vidafter.begin();
             m_tablemodel->setData(n, 3, m_vnumafter[nn]);
         }
         else
             m_tablemodel->setData(n, 3, 0);
     }


	//out << DONE << " Apply Scaling values to parameters..." <<  lendl;

    //emit infoChanged();

	Context::log() << DONE << QStringLiteral("Apply mesh optimization...") << lendl;
    return;
}


}

}