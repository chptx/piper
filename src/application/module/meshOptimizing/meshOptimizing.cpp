#include "meshOptimizing.h"

#include <QDebug>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QtQuick>
#include <utility>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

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


        MeshOptimizing::MeshOptimizing() : m_tablemodel(new TableQualityModel()), m_threshold(0.15), m_busy(false),
            m_outMessage(), m_outStream(&m_outMessage, QIODevice::Append)
        {
            connect(&Context::instance(), &Context::modelChanged, this, &MeshOptimizing::reset);
            connect(this, &MeshOptimizing::modelChanged, this->m_tablemodel, &TableQualityModel::resetData);

            //connect(&Context::instance(), &Context::isBusyChanged, this, &MeshOptimizing::isBusyChanged);
            connect(&m_optimWatcher, SIGNAL(started()),
                SLOT(onOptimStarted()));
            connect(&m_optimWatcher, SIGNAL(finished()),
                SLOT(onOptimFinished()));

        }


        bool MeshOptimizing::isBusy() const {
            return m_busy;
        }

        void MeshOptimizing::setBusy(bool busy) {
            if (m_busy != busy) {
                m_busy = busy;
                Context::instance().setBusyModel(m_busy);
                emit isBusyChanged();
            }
        }

        void MeshOptimizing::clearLog()
        {
            m_outMessage.clear();
            emit optimMessageChanged();
        }

        void MeshOptimizing::onOptimStarted() {
            setBusy(true);
        }
        void MeshOptimizing::onOptimFinished() {
            setBusy(false);
            LogStream() << DONE << lendl;
            emit modelChanged();
            emit optimMessageChanged();
        }

        void MeshOptimizing::reset() {
            clearLog();
            LogStream() << START << QStringLiteral("Init mesh optimization...") << lendl;
            emit optimMessageChanged();
            LogStream() << INFO << QString::fromStdString("Compute quality and detect part with scaled Jacobian inferior to ") <<
                QString::number(0.05) << lendl;
            emit optimMessageChanged();
            m_optimWatcher.setFuture(QtConcurrent::run(this, &MeshOptimizing::init, &Context::instance().model()));
        }

        void MeshOptimizing::init(hbm::HumanBodyModel* hbm)
        {
            //Context::instance().setBusyProject(true);
            //emit Context::instance().isBusyChanged();
            m_tablemodel->clear();
            m_vid.clear();
            m_vnum.clear();
            m_vpartid.clear();
            m_vpartname.clear();


            myoptimizer.reset();
            //emit infooptimChanged();
            myoptimizer.initialize(hbm->fem());
            //std::cout << " Compute mesh quality " << std::endl;
            //emit infooptimChanged();
            myoptimizer.computeMeshQuality();
            //std::cout << " Compute mesh quality done " << std::endl;
            //emit infooptimChanged();
            myoptimizer.identifyLowQualityGroup(m_threshold, m_vid, m_vnum);

            //hbm::FEModel const& fem = Context::instance().model().fem();
            hbm::Id curid;
            std::string curname;
            std::string curkeyword;
            std::cout << m_vid.size() << std::endl;
            if (m_vid.size() > 0) {
                for (hbm::VId::const_iterator it = m_vid.begin(); it != m_vid.end(); ++it) {
                    hbm->fem().getInfoId<hbm::GroupElements3D>(*it, curkeyword, curid, curname);
                    m_vpartid.push_back(curid);
                    m_vpartname.push_back(hbm->fem().get<hbm::GroupElements3D>(*it)->getName());
                    m_vpartkeywords.push_back(curkeyword);
                }
            }

            //Context::instance().setBusyProject(false);
            //emit Context::instance().isBusyChanged();
            m_tablemodel->construct(m_vpartid, m_vpartname, m_vnum);
        }


        TableQualityModel* MeshOptimizing::getModel()  {
            return m_tablemodel;
        }

        void MeshOptimizing::doingMeshOptim(){
            LogStream() << START << QStringLiteral("Apply mesh optimization...") << lendl;
            m_optimWatcher.setFuture(QtConcurrent::run(this, &MeshOptimizing::doMeshOptim, &Context::instance().model()));

        }

        void MeshOptimizing::doMeshOptim(hbm::HumanBodyModel* hbm){
            //hbm::Id curid;
            //std::string curname;
            //std::string curkeyword;
            //for (size_t n = 0; n < m_vid.size(); n++) {
            //    hbm->fem().getInfoId<hbm::GroupElements3D>(m_vid[n], curkeyword, curid, curname);
            //    std::cout << " Apply mesh optimization to " << hbm->fem().get<hbm::GroupElements3D>(m_vid[n])->getName() <<
            //        " -" << m_vid[n] << std::endl;
            //    //out << INFO << " Apply mesh optimization to " << QString::fromStdString(fem.get<hbm::GroupElements3D>(m_vid[n])->getName()) <<
            //    //    " -" << m_vid[n] << lendl;
            //    //emit infooptimChanged();
            //    //
            //    hbm::FEModel femoptim;
            //    hbm::SId cur = hbm->fem().get<hbm::GroupElements3D>(m_vid[n])->get();
            //    hbm::VId nid;
            //    for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
            //        hbm::ElemDef& elem = hbm->fem().get<hbm::Element3D>(*ite)->get();
            //        nid.insert(nid.end(), elem.begin(), elem.end());
            //        femoptim.set<hbm::Element3D>(hbm->fem().get<hbm::Element3D>(*ite));
            //    }
            //    std::sort(nid.begin(), nid.end());
            //    hbm::VId::iterator it;
            //    it = std::unique(nid.begin(), nid.end());
            //    nid.resize(std::distance(nid.begin(), it));
            //    for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
            //        femoptim.set<hbm::Node>(hbm->fem().get<hbm::Node>(*itn));
            //    }
            //    femoptim.setMeshDef_INDEX();
            //    std::vector<ElemDef> elemedef;
            //    hbm::Elements3D const& elem3d = femoptim.getElements3D();
            //    for (hbm::Elements3D::const_iterator ite = elem3d.begin(); ite != elem3d.end(); ++ite)
            //        elemedef.push_back(elem3d.curDef(ite)->get());
            //    myoptimizer.optimizeMeshQuality(elemedef, femoptim.getNodes());
            //    femoptim.setMeshDef_NID();

            //}
            //myoptimizer.computeMeshQuality();
            //myoptimizer.identifyLowQualityGroup(m_threshold, m_vidafter, m_vnumafter);


            //hbm::VId::const_iterator itv;
            //for (size_t n = 0; n < m_vid.size(); ++n) {
            //    itv = std::find(m_vidafter.begin(), m_vidafter.end(), m_vid[n]);
            //    if (itv != m_vidafter.end()) {
            //        size_t nn = itv - m_vidafter.begin();
            //        m_tablemodel->setData(n, 3, m_vnumafter[nn]);
            //    }
            //    else
            //        m_tablemodel->setData(n, 3, 0);
            //}
            //return;
        }


    }
}

