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

#include "anatomyDB/query.h"

#include <fstream>

namespace piper {
    namespace meshoptimizing {
        using namespace hbm;
        using namespace piper::meshoptimizer;

        TableQualityModel::TableQualityModel(QObject *parent): QAbstractListModel(parent) {}

        //void TableQualityModel::setIsComputed(bool truefalse) {
        //    m_iscomputed = truefalse;
        //}

        //bool TableQualityModel::isComputed() const {
        //    return m_iscomputed;
        //}

        void TableQualityModel::clear() {
            qDeleteAll(items);
            items.clear();
            //m_iscomputed = false;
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
        
        
        MeshOptimizing::MeshOptimizing() : m_tablemodel(nullptr), myoptimizer(nullptr), m_metric(METRIC_TYPE::VTK)
        {

            m_option[QUALITY_OPT::ElementInverted] = true;
            m_option[QUALITY_OPT::ElementMeaRation] = true;
            m_option[QUALITY_OPT::evaluatedBone] = true;
            reset();
            //setMetric(METRIC_TYPE::VTK);
            connect(&Context::instance(), &Context::modelChanged, this, &MeshOptimizing::reset);

            Context::log() << INFO << "Mesh Optimizer module initialized" << lendl;
        }

        MeshOptimizing::~MeshOptimizing() { }


        void MeshOptimizing::setMetric(meshoptimizer::METRIC_TYPE metric) {
            m_metric = metric;
            myoptimizer = m_optimizerManager.getOptimizer(m_metric);
            m_tablemodel = m_tablemanager.getTableQuality(m_metric);
            connect(this, &MeshOptimizing::modelChanged, m_tablemodel, &TableQualityModel::update);
            emit metricChanged();
            emit qualityStatusChanged();
            emit modelChanged();
            emit optimStatusChanged();
        }
        
        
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
                setMetric(newmetric);  
            }
        }

        void MeshOptimizing::setOperationSignals(bool model, bool qualityStatus, bool optimStatusChanged)
        {
            if (model)
                connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &MeshOptimizing::modelChanged);
            if (qualityStatus)
                connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &MeshOptimizing::qualityStatusChanged);
            if (optimStatusChanged)
                connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &MeshOptimizing::optimStatusChanged);
        }
        
        TableQualityModel* MeshOptimizing::getModel()  {
            return m_tablemodel;
        }

        void MeshOptimizing::optimMesh() {
            Context::log() << START << QStringLiteral("Apply mesh optimization...") << lendl;
            Context::instance().setOperationSignals(true, false, false);
            setOperationSignals(true, true, true); // TODO check signals to emit

            // TODO: check if doOptimMesh can throw an exception, if yes use Context::wrapClassMethodCall
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::doOptimMesh, &Context::instance().project().model()));
       }

        void MeshOptimizing::doOptimMesh(hbm::HumanBodyModel* hbm){
            // determine node id of the skin
            hbm::VId vidSkin = hbm->metadata().entity("Skin").getEntityNodesIds(hbm->fem());

            hbm::Id curid;
            std::string curname;
            std::string curkeyword;
            if (!myoptimizer->isOptimized()) {
                VId vid;
                for (QList<TableQualityItem*>::iterator it = m_tablemodel->items.begin(); it != m_tablemodel->items.end(); ++it) {
                    vid.push_back((*it)->m_id);
                    // check option
                    std::vector<meshoptimizer::QualityMetrics> vmetric;
                    bool spy=false;
                    if ((m_option[QUALITY_OPT::ElementInverted]) && ((*it)->m_critbefore[1] > 0)) {
                        spy = true;
                        vmetric.push_back(meshoptimizer::QualityMetrics::MESQUITE_Inverted);
                    }
                    if ((m_option[QUALITY_OPT::ElementMeaRation]) && ((*it)->m_critbefore[0] > 0)) {
                        spy = true;
                        vmetric.push_back(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
                    }
                    if (spy) {
                        hbm->fem().getInfoId<hbm::GroupElements3D>((*it)->m_id, curkeyword, curid, curname);
                        Context::log() << INFO << " Apply mesh optimization to " << QString::fromStdString(hbm->fem().get<hbm::GroupElements3D>((*it)->m_id)->getName()) << 
                            " - " << curid << lendl;
                        myoptimizer->optimizeMeshQuality((*it)->m_id, vidSkin, vmetric);
                    }
                }
                hbm::VId vidafter;
                std::vector<std::vector<int>> vnumafter;
                hbm::VId vidignore;
                myoptimizer->computeMeshQuality();
                myoptimizer->identifyLowQualityGroup(m_tablemodel->getThreshold(), vidafter, vnumafter, vidignore);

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
            }
        }

        void MeshOptimizing::computeQuality() {
            // clear the table and update view
            m_tablemodel->clear();
            modelChanged(); // TODO not sure about this signal, should it be sent *before* doComputeQuality() ?

            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(true, true, true); // TODO check signals to emit

            // TODO: check if doComputeQuality can throw an exception, if yes use Context::wrapClassMethodCall
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::doComputeQuality, &Context::instance().project().model()));

        }

        void MeshOptimizing::doComputeQuality(hbm::HumanBodyModel* hbm) {
            Context::log() << START << "Compute quality..." << lendl;
            if (hbm->fem().getNbElement3D()>0) {
                if (!myoptimizer->isQualityComputed()) {
                    myoptimizer->initialize(hbm->fem());
                    myoptimizer->computeMeshQuality();
                    //emit qualityStatusChanged();
                }
                if (myoptimizer->isOptimized())
                    myoptimizer->setOtimized(false);
                hbm::FEModel const& fem = hbm->fem();

                hbm::VId vid_ignore;
                if (!m_option[QUALITY_OPT::evaluatedBone]) {
                    // ignore bones entities: define ids of elements of boens entities to be ignored when part with pooor quality are identified
                    hbm::Metadata::EntityCont entities = hbm->metadata().entities();
                    for (auto it = entities.begin(); it != entities.end(); ++it) {
                        //std::cout << it->first << "isBones : " << anatomydb::isBone(it->first)  << std::endl;
                        if (anatomydb::isBone(it->first)) {
                            for (auto itt = it->second.groupElement3D.begin(); itt != it->second.groupElement3D.end(); ++itt) {
                                const hbm::VId& vidcur = fem.get<hbm::GroupElements3D>(*itt)->get();
                                vid_ignore.insert(vid_ignore.end(), vidcur.begin(), vidcur.end());
                            }
                        }
                    }
                }

                std::vector<std::vector<int>> vnum;
                hbm::VId vid;
                myoptimizer->identifyLowQualityGroup(m_tablemodel->getThreshold(), vid, vnum, vid_ignore);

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
            }
        }

        void MeshOptimizing::reset() {
            //setOptionBone(true);
            setOptionElementInv(true);
            setOptionElementMeanRatio(true);
            m_tablemanager.reset();
            m_optimizerManager.reset();
            setMetric(m_metric);
        }

        double MeshOptimizing::getMaxMetricValue(QString const& metric) const{
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("scaledjacobian"))
                return myoptimizer->getMaxValueMetric3D(meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN);
            else if (!metriclower.compare("meanratio"))
                return myoptimizer->getMaxValueMetric3D(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
            else return -1;
        }

        double MeshOptimizing::getMinMetricValue(QString const& metric) const{
            std::string metriclower(metric.toStdString());
            std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
            if (!metriclower.compare("scaledjacobian"))
                return myoptimizer->getMinValueMetric3D(meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN);
            else if (!metriclower.compare("meanratio"))
                return myoptimizer->getMinValueMetric3D(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
            else return -1;
        }

        double MeshOptimizing::getThreshold(QString metric) const {
            return m_tablemodel->getThreshold(metric);
        }

        void MeshOptimizing::setThreshold(QString metric, const QVariant &value) {
            m_tablemodel->setThreshold(metric, value);
        }

        void MeshOptimizing::setOptionBone(const QVariant &value) {
            m_option[QUALITY_OPT::evaluatedBone] = value.toBool();
            reset();
        }

        void MeshOptimizing::setOptionElementInv(const QVariant &value) {
            m_option[QUALITY_OPT::ElementInverted] = value.toBool();
            emit optionElementInv();
        }

        void MeshOptimizing::setOptionElementMeanRatio(const QVariant &value) {
            m_option[QUALITY_OPT::ElementMeaRation] = value.toBool();
            emit optionElementMeanRatioChanged();
        }


        void MeshOptimizing::exportQualityfile(std::string const& file) const {
            myoptimizer->exportQuality(file);
        }


        void MeshOptimizing::exportQuality(const QUrl& file) {
            Context::log() << START << "Save Quality in file: " << file.path() << lendl;
            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(true, true, true); // TODO check signals to emit

            // TODO: check if exportQualityfile can throw an exception, if yes use Context::wrapClassMethodCall
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::exportQualityfile, file.toLocalFile().toStdString()));
        }

        bool MeshOptimizing::optionBone() const {
            return m_option.at(QUALITY_OPT::evaluatedBone);
        }

        bool MeshOptimizing::optionElementInv() const {
            return m_option.at(QUALITY_OPT::ElementInverted);
        }

        bool MeshOptimizing::optionElementMeanRatio() const {
            return m_option.at(QUALITY_OPT::ElementMeaRation);
        }

        QString MeshOptimizing::metric() const {
            return METRIC_TYPEName_str[(unsigned int)m_metric];
        }

        bool MeshOptimizing::qualityStatus() const {
            return myoptimizer->isQualityComputed();
        }
        
        bool MeshOptimizing::optimStatus() const {
            return myoptimizer->isOptimized();
        }

        tableQualityManager::tableQualityManager() : m_mes(new TableQualityModelMES()), m_vtk(new TableQualityModelVTK()) {}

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


        OptimizerManager::OptimizerManager(){
            m_mapoptimizer[METRIC_TYPE::VTK] = new meshoptimizer::meshOptimizerInterface();
            m_mapoptimizer[METRIC_TYPE::VTK]->setMetric(METRIC_TYPE::VTK);
            m_mapoptimizer[METRIC_TYPE::MESQUITE] = new meshoptimizer::meshOptimizerInterface();
            m_mapoptimizer[METRIC_TYPE::MESQUITE]->setMetric(METRIC_TYPE::MESQUITE);
        }

        OptimizerManager::~OptimizerManager() {
            for (auto it = m_mapoptimizer.begin(); it != m_mapoptimizer.end(); ++it)
                delete it->second;
            m_mapoptimizer.clear();
        }

        meshoptimizer::meshOptimizerInterface* OptimizerManager::getOptimizer(METRIC_TYPE metric) {
            return m_mapoptimizer[metric];
        }

        void OptimizerManager::reset() {
            for (auto it = m_mapoptimizer.begin(); it != m_mapoptimizer.end(); ++it)
                it->second->reset();
        }

    }
}

