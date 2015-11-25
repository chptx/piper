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

        TableQualityModel::TableQualityModel(QObject *parent): QAbstractListModel(parent), m_iscomputed(false) {}

        void TableQualityModel::setIsComputed(bool truefalse) {
            m_iscomputed = truefalse;
        }

        bool TableQualityModel::isComputed() const {
            return m_iscomputed;
        }


        TableQualityModelVTK::TableQualityModelVTK(QObject *parent) : TableQualityModel(parent) {
            m_threshold[meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN] = defautScaledJacobian;
        }

        int TableQualityModelVTK::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return 4;
        }

        int TableQualityModelVTK::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant TableQualityModelVTK::data(const QModelIndex &index, int role) const {
            switch (role) {
            case PartId: return items[index.row()]->m_partid;
            case PartName: return items[index.row()]->m_partname;
            case NumBefore: return items[index.row()]->m_critbefore[0];
            case NumAfter: return items[index.row()]->m_critafter[0];
            }
        }

        QHash<int, QByteArray> TableQualityModelVTK::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[PartId] = "Part Id";
            roles[PartName] = "Part Name";
            roles[NumBefore] = "Nb Elements before Optimization";
            roles[NumAfter] = "Nb Elements after Optimization";

            return roles;
        }

        bool TableQualityModelVTK::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case PartId: items[index.row()]->m_partid = value.toInt(); break;
            case PartName: items[index.row()]->m_partname = value.toString(); break;
            case NumBefore: items[index.row()]->m_critbefore[0] = value.toInt(); break;
            case NumAfter: {
                items[index.row()]->m_critafter[0] = value.toInt();
                break;
            }
            }
            emit dataChanged(index, index);
            return true;
        }

        Qt::ItemFlags TableQualityModelVTK::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void TableQualityModelVTK::clear() {
            qDeleteAll(items);
            items.clear();
        }

        void TableQualityModelVTK::construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum) {
            clear();
            for (size_t n = 0; n < vid.size(); n++) {
                items.append(new TableQualityItemVTK(vid[n], vidpart[n], QString::fromStdString(vname[n]), vnum[n]));
            }

        }

        void TableQualityModelVTK::setThreshold(QString& metric, const QVariant &value) {
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("scaledjacobian")){
                m_threshold[meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN] = value.toDouble();
            }
        }
        
        double TableQualityModelVTK::getThreshold(QString& metric) const {
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("scaledjacobian")){
                return m_threshold.at(meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN);
            }
        }

        void TableQualityModelVTK::resetThreshold() {
            m_threshold.clear();
            m_threshold[meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN] = defautScaledJacobian;
        }

        TableQualityModelMES::TableQualityModelMES(QObject *parent) : TableQualityModel(parent) {
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_Inverted] = 1;
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = defautMeanRatio;
        }

        int TableQualityModelMES::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return 6;
        }

        int TableQualityModelMES::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant TableQualityModelMES::data(const QModelIndex &index, int role) const {
            switch (role) {
            case PartId: return items[index.row()]->m_partid;
            case PartName: return items[index.row()]->m_partname;
            case InvBefore: return items[index.row()]->m_critbefore[1];
            case MeanrationBefore: return items[index.row()]->m_critbefore[0];
            case InvAfter: return items[index.row()]->m_critafter[1];
            case Meanrationafter: return items[index.row()]->m_critafter[0];
            }
        }

        QHash<int, QByteArray> TableQualityModelMES::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[PartId] = "Part Id";
            roles[PartName] = "Part Name";
            roles[InvBefore] = "Nb Elements Inverted before Optimization";
            roles[MeanrationBefore] = "MeanRatio before Optimization";
            roles[InvAfter] = "Nb Elements Inverted after Optimization";
            roles[Meanrationafter] = "MeanRatio after Optimization";

            return roles;
        }

        bool TableQualityModelMES::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case PartId: items[index.row()]->m_partid = value.toInt(); break;
            case PartName: items[index.row()]->m_partname = value.toString(); break;
            case InvBefore: items[index.row()]->m_critbefore[1] = value.toInt(); break;
            case MeanrationBefore: items[index.row()]->m_critbefore[0] = value.toDouble(); break;
            case InvAfter: items[index.row()]->m_critafter[1] = value.toInt(); break;
            case Meanrationafter: items[index.row()]->m_critafter[0] = value.toDouble(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        void TableQualityModelMES::construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum) {
            clear();
            for (size_t n = 0; n < vid.size(); n++) {
                items.append(new TableQualityItemMES(vid[n], vidpart[n], QString::fromStdString(vname[n]), vnum[n]));
            }
        }

        Qt::ItemFlags TableQualityModelMES::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void TableQualityModelMES::clear() {
                qDeleteAll(items);
                items.clear();
        }

        void TableQualityModelMES::setThreshold(QString& metric, const QVariant &value) {
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("meanratio")){
                m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = value.toDouble();
            }
        }

        double TableQualityModelMES::getThreshold(QString& metric) const {
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("meanratio")){
                return m_threshold.at(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
            }
        }

        void TableQualityModelMES::resetThreshold() {
            m_threshold.clear();
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_Inverted] = 1;
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = defautMeanRatio;
        }
        
        
        MeshOptimizing::MeshOptimizing() : m_tablemodel(new TableQualityModelVTK()), m_metric(METRIC_TYPE::VTK),
            m_busy(false), ElementInverted(false), ElementMeaRation(false)
        {
            m_option["mes_inverted"] = true;
            m_option["mes_mean_ration"] = true;

            connect(&Context::instance(), &Context::modelChanged, this, &MeshOptimizing::reset);
            //connect(this, &MeshOptimizing::isBusyChanged, &Context::instance(), &Context::isBusy);
            //connect(&Context::instance(), &Context::isBusyChanged, this, &MeshOptimizing::isBusyChanged);

            //connect(&m_optimWatcher, SIGNAL(started()),
            //    SLOT(onOptimStarted()));
            //connect(&m_optimWatcher, SIGNAL(finished()),
            //    SLOT(onOptimFinished()));
            Context::log() << START << "Initialize Mesh Optimizer module (" << lendl;
            m_tablemanager.set(m_metric, m_tablemodel);
            Context::log() << DONE << lendl;
            //setOptimizer();
            //doComputeQuality(&Context::instance().model());
        }

        MeshOptimizing::~MeshOptimizing() { }

        void MeshOptimizing::setMetric(QString metric){
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            METRIC_TYPE newmetric;
            if (!metriclower.compare("vtk")){
                newmetric = METRIC_TYPE::VTK;
            }
            else if (!metriclower.compare("mesquite")){
                newmetric = METRIC_TYPE::MESQUITE;
            }
            if (m_metric != newmetric) {
                m_metric = newmetric;
            }
            setOptimizer();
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

        void MeshOptimizing::onOptimStarted() {
            setBusy(true);
        }

        void MeshOptimizing::onOptimFinished() {
            setBusy(false);
            Context::log() << DONE << lendl;
            m_tablemodel->layoutAboutToBeChanged();
            emit modelChanged();
            emit optimMessageChanged();
        }

        void MeshOptimizing::setOptimizer() {
            myoptimizer.reset();
            myoptimizer.setMetric(m_metric);
            m_tablemodel = m_tablemanager.getTableQuality(m_metric);
            connect(this, &MeshOptimizing::modelChanged, m_tablemodel, &TableQualityModel::update);
        }



        TableQualityModel* MeshOptimizing::getModel()  {
            return m_tablemodel;
        }

        
        void MeshOptimizing::optimMesh(){
            Context::log() << START << QStringLiteral("Apply mesh optimization...") << lendl;
            doOptimMesh(&Context::instance().model());
            //m_optimWatcher.setFuture(QtConcurrent::run(this, &MeshOptimizing::doMeshOptim, &Context::instance().model()));

        }

        void MeshOptimizing::doOptimMesh(hbm::HumanBodyModel* hbm){
            //hbm::Id curid;
            //std::string curname;
            //std::string curkeyword;
            if (!myoptimizer.isOptimized()) {
                VId vid;
                for (QList<TableQualityItem*>::iterator it = m_tablemodel->items.begin(); it != m_tablemodel->items.end(); ++it) {
                    vid.push_back((*it)->m_id);
                    //hbm->fem().getInfoId<hbm::GroupElements3D>((*it)->m_id, curkeyword, curid, curname);
                    //std::cout << " Apply mesh optimization to " << hbm->fem().get<hbm::GroupElements3D>((*it)->m_id)->getName() <<
                    //    " -" << (*it)->m_id << std::endl;
                    // check option
                    bool spy;
                    if ((ElementInverted) && ((*it)->m_critbefore[1] > 0))
                        spy = true;
                    if ((ElementMeaRation) && ((*it)->m_critbefore[0] > 0))
                        spy = true;
                    if (spy) {
                        myoptimizer.optimizeMeshQuality((*it)->m_id);

                        //hbm::FEModel femoptim;
                        //hbm::SId cur = hbm->fem().get<hbm::GroupElements3D>((*it)->m_id)->get();
                        //hbm::VId nid;
                        //for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                        //    hbm::ElemDef& elem = hbm->fem().get<hbm::Element3D>(*ite)->get();
                        //    nid.insert(nid.end(), elem.begin(), elem.end());
                        //    femoptim.set<hbm::Element3D>(hbm->fem().get<hbm::Element3D>(*ite));
                        //}
                        //std::sort(nid.begin(), nid.end());
                        //hbm::VId::iterator it;
                        //it = std::unique(nid.begin(), nid.end());
                        //nid.resize(std::distance(nid.begin(), it));
                        //for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                        //    femoptim.set<hbm::Node>(hbm->fem().get<hbm::Node>(*itn));
                        //}
                        //femoptim.setMeshDef_INDEX();
                        //std::vector<ElemDef> elemedef;
                        //hbm::Elements3D const& elem3d = femoptim.getElements3D();
                        //for (hbm::Elements3D::const_iterator ite = elem3d.begin(); ite != elem3d.end(); ++ite)
                        //    elemedef.push_back(elem3d.curDef(ite)->get());
                        //meshOptimizerInterface myoptimizerGroup;
                        //myoptimizerGroup.setMetric(myoptimizer.getMetric());
                        //myoptimizer.optimizeMeshQuality(elemedef, femoptim.getNodes());
                        ////femoptim.setMeshDef_NID();
                    }
                }
                hbm::VId vidafter;
                std::vector<std::vector<int>> vnumafter;
                myoptimizer.computeMeshQuality();
                myoptimizer.identifyLowQualityGroup(m_tablemodel->getThreshold(), vidafter, vnumafter);

                hbm::VId::const_iterator itv;
                for (QList<TableQualityItem*>::iterator it = m_tablemodel->items.begin(); it != m_tablemodel->items.end(); ++it) {
                    itv = std::find(vidafter.begin(), vidafter.end(), (*it)->m_id);
                    if (itv != vidafter.end()) {
                        size_t nn = itv - vidafter.begin();
                        (*it)->setAfter(vnumafter[nn]);
                    }
                    else {
                        std::vector<int> tmpafter(2, 0);
                        (*it)->setAfter(tmpafter);
                    }
                }
                emit modelChanged();
            }
        }

        bool MeshOptimizing::computeQuality() {
            // clear the table and update view
            m_tablemodel->clear();
            modelChanged();
            //
            // clear internal variable to generate data model

            Context::log() << START << "Compute quality..." << lendl;
            setBusy(true);
            bool ret=doComputeQuality(&Context::instance().model());
            setBusy(false);
            Context::log() << DONE << lendl;
            m_tablemodel->layoutAboutToBeChanged();
            emit modelChanged();
            return ret;
            //m_optimWatcher.setFuture(QtConcurrent::run(this, &MeshOptimizing::doComputeQuality, &Context::instance().model()));
        }

        bool MeshOptimizing::doComputeQuality(hbm::HumanBodyModel* hbm) {
            if (hbm->fem().getNbElement3D()>0) {
                if (!myoptimizer.isQualityComputed()) {
                    myoptimizer.initialize(hbm->fem());
                    myoptimizer.computeMeshQuality();
                }
                std::vector<std::vector<int>> vnum;
                hbm::VId vid;
                myoptimizer.identifyLowQualityGroup(m_tablemodel->getThreshold(), vid, vnum);
                
                hbm::FEModel const& fem = hbm->fem();
                hbm::Id curid;
                std::string curname;
                std::string curkeyword;
                hbm::VId vpartid;
                std::vector<std::string> vpartname;
                std::vector<std::string> vpartkeywords;
                if (vid.size() > 0) {
                    Context::log() << INFO << "Identify parts according to threshold value..." << lendl;
                    for (hbm::VId::const_iterator it = vid.begin(); it != vid.end(); ++it) {
                        fem.getInfoId<hbm::GroupElements3D>(*it, curkeyword, curid, curname);
                        vpartid.push_back(curid);
                        vpartname.push_back(fem.get<hbm::GroupElements3D>(*it)->getName());
                        vpartkeywords.push_back(curkeyword);
                    }
                }
                m_tablemodel->construct(vid, vpartid, vpartname, vnum);
                m_tablemodel->setIsComputed(true);
                return true;
            }
            return false;
        }

        bool MeshOptimizing::isQualityComputed() const {
            return m_tablemodel->isComputed();
        }

        void MeshOptimizing::reset() {
            m_tablemanager.reset();
            setOptimizer();
            modelChanged();
        }

        double MeshOptimizing::getMaxMetricValue(QString const& metric) const{
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("scaledjacobian"))
                return myoptimizer.getMaxValueMetric3D(meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN);
            else if (!metriclower.compare("meanratio"))
                return myoptimizer.getMaxValueMetric3D(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
            else return -1;
        }

        double MeshOptimizing::getMinMetricValue(QString const& metric) const{
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("scaledjacobian"))
                return myoptimizer.getMinValueMetric3D(meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN);
            else if (!metriclower.compare("meanratio"))
                return myoptimizer.getMinValueMetric3D(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
            else return -1;
        }

        double MeshOptimizing::getThreshold(QString metric) const {
            return m_tablemodel->getThreshold(metric);
        }

        void MeshOptimizing::setThreshold(QString metric, const QVariant &value) {
            m_tablemodel->setThreshold(metric, value);
        }

        void MeshOptimizing::setoptionInverted(const QVariant &value) {
            ElementInverted = value.toBool();
        }

        void MeshOptimizing::setoptionMeanRatio(const QVariant &value) {
            ElementMeaRation = value.toBool();
        }


        tableQualityManager::tableQualityManager() : m_mes(nullptr), m_vtk(nullptr) {};

        tableQualityManager::~tableQualityManager() {
            if (m_mes != nullptr)
                delete m_mes;
            if (m_vtk != nullptr)
                delete m_vtk;
        }

        TableQualityModel* tableQualityManager::getTableQuality(METRIC_TYPE metric) {
            if (metric == METRIC_TYPE::VTK) {
                if (m_vtk == nullptr) 
                    m_vtk = new TableQualityModelVTK();
                return m_vtk;
            }
            else if (metric == METRIC_TYPE::MESQUITE) {
                if (m_mes == nullptr)
                    m_mes = new TableQualityModelMES();
                return m_mes;
            }
            else return nullptr;
        }

        void tableQualityManager::set(meshoptimizer::METRIC_TYPE metric, TableQualityModel* table) {
            if (metric == METRIC_TYPE::VTK) {
                m_vtk = table;
            }
            else if (metric == METRIC_TYPE::MESQUITE) {
                m_mes = table;
            }
        }

        void tableQualityManager::reset() {
            if (m_mes != nullptr) {
                m_mes->clear();
                m_mes->resetThreshold();
            }
            if (m_vtk != nullptr) {
                m_vtk->clear();
                m_vtk->resetThreshold();
            }
        }

    }
}

