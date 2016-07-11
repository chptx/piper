
#include <utility>
#include <QStringlist.h>
#include <qprocess.h>
#include <qwidget.h>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"

#include "anatomyDB/query.h"

#include <fstream>

// for visualization
#include "vtkLookupTable.h"
#include "vtkCellData.h"
#include "vtkPointData.h"
#include "vtkPolyData.h"
#include "lib/hbm/VtkSelectionTools.h"
#include "vtkFloatArray.h"
#include "vtkOBBTree.h"
#include "vtkCellArray.h"
//#include <oct.h>
//#include <octave.h>
//#include <parse.h>
//#include <lib/octave-4.0.2/include/octave-4.0.2/octave/oct.h>
#include <iostream>

#include "meshOptimizing.h"

#include <QDebug>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QtQuick>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

using namespace piper::hbm;
using namespace piper::meshoptimizer;
using namespace boost::container;

#define VIS_MESH_NAME "qualityVisMesh" // use the same name for the visualization mesh for each metric so that multiple meshes are not stored in the display if user uses several metrics

namespace piper {
    namespace meshoptimizing {

#pragma region TableQualityModel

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
		
		/// <summary>
		/// Maps a specified metric and its treshold value.
		/// </summary>
		/// <param name="metric">The metric.</param>
		/// <param name="value">The value to be assigned as a treshold for the metric.</param>
		void TableQualityModel::setThreshold(QString& metric, const QVariant &value) {
			std::string metriclower(metric.toStdString());
			std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
			if (!metriclower.compare("meanratio")){
				m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = value.toDouble();
			}
			else if (!metriclower.compare("scaledjacobian")){
				m_threshold[meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN] = value.toDouble();
			}
			else if (!metriclower.compare("clustersizeperc")){
				m_threshold[meshoptimizer::QualityMetrics::MSHDMGDETECTOR_ClusterSizeBoundaryPercentage] = value.toDouble();
			}
			else if (!metriclower.compare("dianglethreshold")){
				m_threshold[meshoptimizer::QualityMetrics::MSHDMGDETECTOR_DihedralAngleThreshold] = qDegreesToRadians(value.toDouble());
			}
		}

		int TableQualityModel::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return noOfColumns;
		}

		int TableQualityModel::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}
		
		/// <summary>
		/// Gets the threshold for a specified metric.
		/// </summary>
		/// <param name="metric">The metric.</param>
		/// <returns>Current treshold value of the metric.</returns>
		double TableQualityModel::getThreshold(QString& metric) const {
			std::string metriclower(metric.toStdString());
			std::transform(metriclower.begin(), metriclower.end(), metriclower.begin(), ::tolower);
			if (!metriclower.compare("scaledjacobian")){
				return m_threshold.at(meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN);
			}
			if (!metriclower.compare("meanratio")){
				return m_threshold.at(meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio);
			}
			if (!metriclower.compare("clustersizeperc")){
				return m_threshold.at(meshoptimizer::QualityMetrics::MSHDMGDETECTOR_ClusterSizeBoundaryPercentage);
			}
			if (!metriclower.compare("dianglethreshold")){
				return qRadiansToDegrees(m_threshold.at(meshoptimizer::QualityMetrics::MSHDMGDETECTOR_DihedralAngleThreshold));
			}
			return 0;
		}


		Qt::ItemFlags TableQualityModel::flags(const QModelIndex &index) const {
			Qt::ItemFlags flags = QAbstractItemModel::flags(index);
			if (index.column() > 0)
				flags |= Qt::ItemIsEditable;
			return flags;
		}

        TableQualityModelVTK::TableQualityModelVTK(QObject *parent) : TableQualityModel(parent) {
            m_threshold[meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN] = defautScaledJacobian;
			noOfColumns = 4; // amount of items in the Roles enum
        }

        QVariant TableQualityModelVTK::data(const QModelIndex &index, int role) const {
            switch (role) {
				case PartId: return items[index.row()]->m_partid;
				case PartName: return items[index.row()]->m_partname;
				case NumBefore: return items[index.row()]->m_critbefore[0];
				case NumAfter: return items[index.row()]->m_critafter[0];
            }
			return QVariant();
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

        void TableQualityModelVTK::construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum) {
            clear();
            for (size_t n = 0; n < vid.size(); n++) {
                items.append(new TableQualityItemVTK(vid[n], vidpart[n], QString::fromStdString(vname[n]), vnum[n]));
            }

        }

        void TableQualityModelVTK::resetThreshold() {
            m_threshold.clear();
            m_threshold[meshoptimizer::QualityMetrics::VTK_SCALED_JACOBIAN] = defautScaledJacobian;
        }

        TableQualityModelMES::TableQualityModelMES(QObject *parent) : TableQualityModel(parent) {
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_Inverted] = 1;
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = defautMeanRatio;
			noOfColumns = 6;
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
			return QVariant();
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

        void TableQualityModelMES::resetThreshold() {
            m_threshold.clear();
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_Inverted] = 1;
            m_threshold[meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio] = defautMeanRatio;
        }

		TableQualityModelSurfSmooth::TableQualityModelSurfSmooth(QObject *parent) : TableQualityModel(parent) {
			noOfColumns = 2;
		}

		QVariant TableQualityModelSurfSmooth::data(const QModelIndex &index, int role) const {
			switch (role) {
				case PartId: return items[index.row()]->m_partid;
				case PartName: return items[index.row()]->m_partname;
			}
			return QVariant();
		}

		QHash<int, QByteArray> TableQualityModelSurfSmooth::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[PartId] = "Part Id";
			roles[PartName] = "Part Name";

			return roles;
		}

		bool TableQualityModelSurfSmooth::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case PartId: items[index.row()]->m_partid = value.toInt(); break;
			case PartName: items[index.row()]->m_partname = value.toString(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

		void TableQualityModelSurfSmooth::construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum) {
			clear();
			for (size_t n = 0; n < vid.size(); n++) {
				items.append(new TableQualityItemSurfSmooth(vid[n], vidpart[n], QString::fromStdString(vname[n]), vnum[n]));
			}
		}

		void TableQualityModelSurfSmooth::resetThreshold() {
			m_threshold.clear();
			m_threshold[meshoptimizer::QualityMetrics::MSHDMGDETECTOR_ClusterSizeBoundaryPercentage] = 0.6;
			m_threshold[meshoptimizer::QualityMetrics::MSHDMGDETECTOR_DihedralAngleThreshold] = 0.09;
		}

#pragma endregion
        
		MeshOptimizing::MeshOptimizing() : m_tablemodel(nullptr), myoptimizer(nullptr), m_metric(METRIC_TYPE::MESQUITE), hbm_orig()
        {

            m_option[QUALITY_OPT::ElementInverted] = true;
            m_option[QUALITY_OPT::ElementMeaRation] = true;
            m_option[QUALITY_OPT::evaluatedBone] = true;
            reset();
            //setMetric(METRIC_TYPE::VTK);
            connect(&Context::instance(), &Context::modelChanged, this, &MeshOptimizing::reset);

            isOrigModelLoaded = false;
            pInfo() << INFO << "Mesh Optimizer module initialized" ;
        }

        MeshOptimizing::~MeshOptimizing() 
        {
            //clearCustomActors();

            for (int i = 0; i < curSelectionBoxes.size(); i++)
                delete curSelectionBoxes[i];
        }


        void MeshOptimizing::setMetric(meshoptimizer::METRIC_TYPE metric) {
            m_metric = metric;
            myoptimizer = m_optimizerManager.getOptimizer(m_metric);
            m_tablemodel = m_tablemanager.getTableQuality(m_metric);
            connect(this, &MeshOptimizing::modelChanged, m_tablemodel, &TableQualityModel::update);
            resetCamera = true;
            invalidateVisualization();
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
			else if (!metriclower.compare("surface smoothing")){
				newmetric = METRIC_TYPE::SURFSMOOTH;
			}
            else if (!metriclower.compare("crease detection")){
                newmetric = METRIC_TYPE::CREASEDET;
            }
			else {
				pCritical() << "Unknown optimization type" ;
				return;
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
            Context::instance().setOperationSignals(true, false, false);
            setOperationSignals(true, true, true); // TODO check signals to emit

            // TODO: check if doOptimMesh can throw an exception, if yes use Context::wrapClassMethodCall
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::doOptimMesh, &Context::instance().project().model()));
       }

        void MeshOptimizing::doOptimMesh(hbm::HumanBodyModel* hbm){
            pInfo() << START << QStringLiteral("Apply mesh optimization...");
            // determine node id of the skin
            hbm::VId vidSkin;
            hbm->metadata().entity("Skin").getEntityNodesIds(hbm->fem(), vidSkin);
            hbm::IdKey curid;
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
                        hbm->fem().getInfoId<hbm::GroupElements3D>((*it)->m_id, curkeyword, curid);
                        pInfo() << INFO << " Apply mesh optimization to " << QString::fromStdString(hbm->fem().get<hbm::GroupElements3D>((*it)->m_id)->getName()) << 
                            " - " << curid.id ;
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
                // create a new history node
                std::stringstream historyName;
                historyName << "optimized " << (m_option[QUALITY_OPT::ElementInverted] ? "inv. ele. " : "" )
                    << (m_option[QUALITY_OPT::ElementMeaRation] ? (m_option[QUALITY_OPT::ElementInverted] ? " and mean ratio": "mean ratio") : "");
                hbm->fem().addNewHistory(hbm->fem().getValidHistoryName(historyName.str()));
                pInfo() << INFO << "Optimization done, recomputing quality.";
                Context::instance().modelChanged(); // signal to notify model history to be updated
                computeQuality();
            }
            pInfo() << DONE;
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
            pInfo() << START << "Compute quality..." ;
			// make sure vtk rep is up to date - it would be better if this did not have to be called here, but instead right after whatever deformation modified the nodes
			hbm->fem().updateVTKRepresentation();
            if (hbm->fem().getNbElement3D() > 0) {
                if (!myoptimizer->isQualityComputed()) {
                    myoptimizer->initialize(hbm->fem());
                    myoptimizer->setEntityToProcess(entityToProcessName.toStdString());
                    myoptimizer->setModelBeforeDeformation(hbm_orig.fem());
                    myoptimizer->updateThresholds(m_tablemodel->getThreshold());
                    myoptimizer->computeMeshQuality();
                    if (generateBoxes || visualizeBoxSelection)
                    {
                        for (int i = 0; i < curSelectionBoxes.size(); i++)
                        {
                            if (curSelectionBoxes[i])
                                delete curSelectionBoxes[i];
                        }
                        curSelectionBoxes.clear();
                        curSelectionBoxes = myoptimizer->generateSelectionBoxes();
                    }
                    invalidateVisualization();
                    emit qualityStatusChanged();
                }
                if (myoptimizer->isOptimized())
                    myoptimizer->setOptimized(false);
                hbm::FEModel const& fem = hbm->fem();

                hbm::VId vid_ignore;
                if (!m_option[QUALITY_OPT::evaluatedBone]) {
                    // ignore bones entities: define ids of elements of bone entities to be ignored when part with poor quality are identified
                    vid_ignore = hbm->findBoneElements();
                }

                std::vector<std::vector<int>> vnum;
                hbm::VId vid;
                myoptimizer->identifyLowQualityGroup(m_tablemodel->getThreshold(), vid, vnum, vid_ignore);

                hbm::IdKey curid;
                std::string curkeyword;
                hbm::VId vpartid;
                std::vector<std::string> vpartname;
                std::vector<std::string> vpartkeywords;
                if (vid.size() > 0) {
                    pInfo() << INFO << "Identify parts according to threshold value...";
                    for (hbm::VId::const_iterator it = vid.begin(); it != vid.end(); ++it) {
                        fem.getInfoId<hbm::GroupElements3D>(*it, curkeyword, curid);
                        vpartid.push_back(curid.id);
                        vpartname.push_back(fem.get<hbm::GroupElements3D>(*it)->getName());
                        vpartkeywords.push_back(curkeyword);
                    }
                }
                m_tablemodel->construct(vid, vpartid, vpartname, vnum);
                pInfo() << DONE;
                setupVisualization();
            }
            else
            {
                pInfo() << WARNING << "No 3D elements in mesh, quality not computed.";
                pInfo() << DONE;
            }
        }
		
		/// <summary>
		/// Loads the version of the mesh before deformation. 
		/// It is expected that the loaded mesh has the same nodes and elements as the current one (only different node coordinates), 
		/// otherwise the behaviour is undefined.
		/// </summary>
		/// <param name="modelFile">The path to the model file.</param>
		void MeshOptimizing::loadOriginalMesh(std::string const& modelFile) {
			Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::doLoadOriginalMesh, modelFile));
		}

		void MeshOptimizing::doLoadOriginalMesh(std::string const& modelFile) {
            pInfo() << START << "Loading mesh in the initial position...";
			hbm_orig.read(modelFile);
			isOrigModelLoaded = true;
            invalidateVisualization();
			emit origModelLoadedChanged();
            pInfo() << DONE;
		}

		void MeshOptimizing::smoothSurface(){
			Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::doSmoothSurface, &Context::instance().project().model()));
		}
		
		/// <summary>
		/// Smooth the surface of selected entities of the mesh.
		/// </summary>
		/// <param name="hbm">The hbm mesh.</param>
		void MeshOptimizing::doSmoothSurface(hbm::HumanBodyModel* hbm) {
            pInfo() << START << "Apply mesh surface smoothing...";
            std::stringstream historyName;
            myoptimizer->initialize(hbm->fem());
            myoptimizer->setEntityToProcess(entityToProcessName.toStdString());
			if (optionTaubinFIR()) {
				pInfo() << INFO << "Applying mesh surface smoothing by Taubin FIR filter.";
                historyName << "Skin smooth - Taubin FIR";
				myoptimizer->smoothMeshSurface(SURFSMOOTH_ALG::TAUBIN_FIR, hbm, smoothSelectedOnly, numberOfSmoothIterations, passBandValue, curSelectionBoxes);
			}
			else if (optionKrigBox()) {
                pInfo() << INFO << "Applying mesh surface smoothing by Kriging-in-a-box.";
                historyName << "Smooth by kriging-in-box";
                std::cout << curSelectionBoxes.size() << std::endl;
                myoptimizer->setModelBeforeDeformation(hbm_orig.fem());
                myoptimizer->smoothMeshSurface(SURFSMOOTH_ALG::KRIG_BOX, hbm, smoothSelectedOnly, numberOfSmoothIterations, passBandValue, curSelectionBoxes);
			}
			else if (optionElementInvertedKriging()) {
                pInfo() << INFO << "Removing inverted elements by Kriging-in-a-box.";
                historyName << "Remove inv. ele. by kriging-in-box";
                myoptimizer->smoothMeshSurface(SURFSMOOTH_ALG::ELE_INV_KRIG, hbm, smoothSelectedOnly, numberOfSmoothIterations, passBandValue, curSelectionBoxes);
            }
            // create a new history node
            hbm->fem().addNewHistory(hbm->fem().getValidHistoryName(historyName.str()));
            pInfo() << DONE;
            Context::instance().modelChanged(); // signal to notify model history to be updated
            invalidateVisualization();
            setupVisualization();
		}

        void MeshOptimizing::setupVisualization() {
            // some modes of visualization need special computations -> it can be time consuming -> use operationWatcher
            if (visualizationOn)
                Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::doSetupVisualization, &Context::instance().project().model()));
        }

		void MeshOptimizing::doSetupVisualization(hbm::HumanBodyModel* hbm)
		{
            pInfo() << START << "Setting up visualization";
            // get the context model full mesh name
            std::string fullModelName = Context::instance().objectName().toStdString();
            if (fullModelName == "")
                fullModelName = "full_model";

			switch (myoptimizer->getMetric())
			{
                case METRIC_TYPE::SURFSMOOTH:
                {
                    Context::instance().display().SetDisplayMode(DISPLAY_MODE::FULL_MESH);
                    Context::instance().display().AddVtkPointSet(Context::instance().project().model().fem().getFEModelVTK()->getEntity(entityToProcessName.toStdString()),
                        VIS_MESH_NAME, false, DISPLAY_MODE::FULL_MESH, true, resetCamera);
                    Context::instance().display().HighlightElementsByScalars(VIS_MESH_NAME, SELECTED_PRIMITIVES);
                    Context::instance().display().SetActorVisible(fullModelName, false);
                    Context::instance().display().SetActorVisible(VIS_MESH_NAME, true);
                    break;
                }
				case METRIC_TYPE::CREASEDET:
				{
                    Context::instance().display().SetDisplayMode(DISPLAY_MODE::FULL_MESH);

                    vtkSmartPointer<vtkUnstructuredGrid> contextModel = Context::instance().project().model().fem().getFEModelVTK()->getVTKMesh();
                    meshDamageDetector *mdd = (meshDamageDetector *)myoptimizer->getMeshQualityComputer();
					vtkSmartPointer<vtkPolyData> polyModel = mdd->GetDeformedModelPolys();

					// Create a lookup table to map cell data to colors
					vtkSmartPointer<piper::hbm::vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();                    
					vtkSmartPointer<vtkBitArray> sel_nodes = st->ObtainSelectionArrayPoints(contextModel, true);

					vtkSmartPointer<vtkLookupTable> lut;
                    lut = Context::instance().display().highlights.CreateBinaryColorLUT(0.9, 0.9, 0.9, 0.5, 1, 0, 0, 1, 0, 1); // use red color to color the damaged elements
                    lut->SetAlpha(0.5);

					// debug visualization - visualize each cluster with different color instead of damaged elements
#if 0
                    vector<int> damagedIDs = mdd->GetDamagedClustersIDs();
                    vector<vector<int>> clusters = mdd->GetClusters();
					vtkSmartPointer<vtkIntArray> colors = vtkSmartPointer<vtkIntArray>::New();
					colors->SetName(ELEM_COLOR_INDEX_ARRAY);
					colors->SetNumberOfValues(contextModel->GetNumberOfCells());

					vtkSmartPointer<vtkFloatArray> colorValues = vtkSmartPointer<vtkFloatArray>::New();
					colorValues->SetNumberOfComponents(4);
					colorValues->SetNumberOfTuples(clusters.size());
					// coloring based on cluster ID
					for (int i = 0; i < clusters.size(); i++)
					{
						float colorIntensity = 0.5 + 0.5*((float)i / clusters.size()); // from half-dark to brightest depending on ID
						// switch color channels every 3 IDs to get more contrast
						if (i % 8 == 0)
							colorValues->SetTuple4(i, 0.2, 0.5, 0.8, 1);
						else
							colorValues->SetTuple4(i, (i % 2 == 1)*colorIntensity, // first channel is active for every odd id - the first bit is active
								(((i % 8) & 2) == 2)*colorIntensity, // second channel for 2,3,6,7 - the middle bit is active
								(i % 8 >= 4)*colorIntensity, 1); // third channel for the "second half" - the top bit is active

						vector<int> currCluster = clusters[i];
						for (int j = 0; j < currCluster.size(); j++)
							colors->SetValue(currCluster[j], i); // cluster ID as ID of color
					}
					lut = st->CreateColorLUT(colorValues, colors);
					polyModel->GetCellData()->SetScalars(colors);
#endif

                    // visualize bounding boxes of the damaged clusters
                    int k = 0;
                    std::stringstream name;
                    if (boxesUpToDate)
                    {
                        name << "bounding box" << k++;
                        while (Context::instance().display().HasActor(name.str()))
                        {
                            Context::instance().display().SetActorVisible(name.str(), generateBoxes);
                            name.clear();
                            name.str("");
                            name << "bounding box" << k++;
                        }
                    }
                    bool needNewBoxes = generateBoxes && !boxesUpToDate;
                    bool needNewSelection = visualizeBoxSelection && !boxSelectionUpToDate;
                    if (needNewBoxes || needNewSelection) // if visualization is not up to date and the user wants to see boxes or box selection, compute them
                    {
                        k = 0;
                        name.clear();
                        name.str("");
                        if (needNewBoxes)
                            clearCustomActors();
                        // for each damaged mesh, compute the bounding box and visualize it in the display
                        if (needNewSelection) // setup the selection
                        {
                            st->AddInputData(contextModel); // set the data on which to perform the selection
                            st->SetSelectionTargetType(SELECTION_TARGET::NODES);

                            for (int i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
                                sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
                        }

                        for (auto it = curSelectionBoxes.begin(); it != curSelectionBoxes.end(); it++, k++)
                        {
                            if (needNewSelection)
                            {
                                // select all vertices inside the bounding boxes
                                st->UseSelectByOrientedBox((*it)->Corner, (*it)->Axes); // perform selection by OBB
                                st->Update();
                            }

                            if (needNewBoxes)
                            {
                                vtkSmartPointer<vtkPolyData> OBB = vtkSmartPointer<vtkPolyData>::New();
                                OBB->Allocate();
                                vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();
                                pts->Initialize();
                                OBB->SetPoints(pts);
                                piper::hbm::vtkSelectionTools::GeneratePolygonOBBRepresentation((*it)->Corner, (*it)->Axes, OBB);
                                name << "bounding box" << k;
                                Context::instance().display().AddVtkPointSet(OBB, name.str(), false, DISPLAY_MODE::SELECTION_HIGHLIGHTERS, false, resetCamera);
                                Context::instance().display().SetObjectColor(name.str(), 0.5, 1, 0.5, 0.5); // green, half transparent
                                name.clear();
                                name.str("");
                            }
                        }
                        if (needNewSelection)
                            boxSelectionUpToDate = true;
                        if (needNewBoxes)
                            boxesUpToDate = true;
                    }
                    if (visualizeSkinOnly)
                    {
                        Context::instance().display().AddVtkPointSet(polyModel, lut, VIS_MESH_NAME, false, DISPLAY_MODE::FULL_MESH, true, resetCamera);
                        Context::instance().display().HighlightElementsByScalars(VIS_MESH_NAME, SELECTED_PRIMITIVES, lut);
                        Context::instance().display().SetActorVisible(fullModelName, false);
                        Context::instance().display().SetActorVisible(VIS_MESH_NAME, true);
                    }
                    else
                    {
                        if (!Context::instance().display().HasActor(fullModelName))
                            Context::instance().display().AddVtkPointSet(contextModel, lut, fullModelName, false, DISPLAY_MODE::FULL_MESH, true, resetCamera);
                        Context::instance().display().UpdateActor(fullModelName);
                        Context::instance().display().SetActorVisible(fullModelName, true);
                        Context::instance().display().SetActorVisible(VIS_MESH_NAME, false);
                    }
                    if (visualizeBoxSelection)
                    {
                        // deselect bone nodes
                        hbm::VId vid_ignoreNodes = hbm->findBoneNodes();
                        for (auto it = vid_ignoreNodes.begin(); it != vid_ignoreNodes.end(); it++)
                            sel_nodes->SetValue(*it, IS_NOT_PRIMITIVE_SELECTED); // remove bones from selection
                        Context::instance().display().HighlightSelectedPoints(fullModelName, 0.5);
                    }
                    else
                        Context::instance().display().HighlightSelectedPointsOff(fullModelName);
                    if (generateBoxes || visualizeBoxSelection)
                        Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
				}
                
					break;
				case METRIC_TYPE::MESQUITE:
				case METRIC_TYPE::VTK: // the same visualization can be used for both
				{
                    Context::instance().display().SetDisplayMode(DISPLAY_MODE::FULL_MESH);
                    clearCustomActors();
					// color each element that is below the threshold with one color, rest with other - low quality
					// TODO - non-binary coloring
					vtkUnstructuredGrid *contextModel = hbm->fem().getFEModelVTK()->getVTKMesh();

					// Create a lookup table to map cell data to colors
                    vtkSmartPointer<piper::hbm::vtkSelectionTools> st = vtkSmartPointer<piper::hbm::vtkSelectionTools>::New();
					vtkSmartPointer<vtkLookupTable> lut;
                    lut = Context::instance().display().highlights.CreateBinaryColorLUT(0.8, 0.1, 0.8, 1, 1, 0, 0, 1, 0, 1); // use red color to color low quality elements

                    vtkSmartPointer<vtkBitArray> sel_prim = st->ObtainSelectionArrayCells(contextModel, true);

					vtkSmartPointer<vtkIntArray> eid = vtkIntArray::SafeDownCast(contextModel->GetCellData()->GetArray("eid"));

					auto lowQualityElements = myoptimizer->getLowQualityElements();
					for (auto it = lowQualityElements->begin(); it != lowQualityElements->end(); it++) // for each group of low quality elements
					{
						for (auto iter = it->second.begin(); iter != it->second.end(); iter++) // for each quality metric
						{
							for (auto eleIter = iter->second.begin(); eleIter != iter->second.end(); eleIter++) // mark each element
							{
								if (eid)
									sel_prim->SetValue(eid->GetTuple1(*eleIter), IS_PRIMITIVE_SELECTED);
								else
                                    sel_prim->SetValue(*eleIter, IS_PRIMITIVE_SELECTED);
							}
						}
					}
                    Context::instance().display().AddVtkPointSet(contextModel, lut, fullModelName, false, DISPLAY_MODE::FULL_MESH, true, resetCamera);
                    Context::instance().display().UpdateActor(fullModelName);
                    Context::instance().display().HighlightElementsByScalars(fullModelName, SELECTED_PRIMITIVES, lut);
                    Context::instance().display().SetActorVisible(fullModelName, true);
				}
                break;
			}
			Context::instance().display().Refresh(resetCamera);
            resetCamera = false;
            pInfo() << DONE;
            
		}

        void MeshOptimizing::clearCustomActors()
        {
            int k = 0;
            std::stringstream name;
            name << "bounding box" << k++;
            Context::instance().display().RemoveActor(VIS_MESH_NAME);
            while (Context::instance().display().HasActor(name.str()))
            {
                Context::instance().display().RemoveActor(name.str());
                name.clear();
                name.str("");
                name << "bounding box" << k++;
            }
            invalidateVisualization();
        }

        void MeshOptimizing::invalidateVisualization()
        {
            boxesUpToDate = false;
            boxSelectionUpToDate = false;
        }

        void MeshOptimizing::reset() {
            //setOptionBone(true);
            setOptionElementInv(true);
            setOptionElementMeanRatio(true);
            m_tablemanager.reset();
            m_optimizerManager.reset();
            setMetric(m_metric);
        }

		void MeshOptimizing::resetQualityStatus() {
			myoptimizer->setIsQualityComputed(false);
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
            myoptimizer->setIsQualityComputed(false);
        }

        void MeshOptimizing::setNumberOfSmoothIterations(QString value) {
            try
            {
                numberOfSmoothIterations = std::stoi(value.toStdString());
            }
            catch (std::exception e)
            {
                pInfo() << WARNING << "Number of iterations must be an integer.";
            }
        }

        void MeshOptimizing::setOptionBone(const QVariant &value) {
            m_option[QUALITY_OPT::evaluatedBone] = value.toBool();
            reset();
        }

        void MeshOptimizing::setOptionElementInv(const QVariant &value) {
            m_option[QUALITY_OPT::ElementInverted] = value.toBool();
            emit optionElementInvChanged();
        }

        void MeshOptimizing::setOptionElementMeanRatio(const QVariant &value) {
            m_option[QUALITY_OPT::ElementMeaRation] = value.toBool();
            emit optionElementMeanRatioChanged();
        }

		void MeshOptimizing::setOptionTaubinFIR(const QVariant &value) {
			m_option[QUALITY_OPT::TaubinFIR] = value.toBool();
			emit optionTaubinFIRChanged();
		}

		void MeshOptimizing::setOptionKrigBox(const QVariant &value) {
			m_option[QUALITY_OPT::KrigBox] = value.toBool();
			emit optionKrigBoxChanged();
		}

		void MeshOptimizing::setOptionElementInvertedKriging(const QVariant &value) {
			m_option[QUALITY_OPT::ElementInvertedKriging] = value.toBool();
			emit optionElementInvertedKrigingChanged();
		}

        void MeshOptimizing::setOptionGenerateBoxes(const QVariant &value) {
            generateBoxes = value.toBool();
            emit optionGenerateBoxesChanged();
            // if there is already something to visualize, re-setup it based on the new visualization option
            if (myoptimizer->isQualityComputed())
            {
                if (generateBoxes)
                {
                    for (int i = 0; i < curSelectionBoxes.size(); i++)
                    {
                        if (curSelectionBoxes[i])
                            delete curSelectionBoxes[i];
                    }
                    curSelectionBoxes.clear();
                    curSelectionBoxes = myoptimizer->generateSelectionBoxes();
                }
                setupVisualization(); // assumes the quality is based on the context model - might not be always true in the future?
            }
        }

        void MeshOptimizing::setOptionVisualizeBoxSelection(const QVariant &value) {
            visualizeBoxSelection = value.toBool();
            emit optionVisualizeBoxSelectionChanged();
            if (visualizeBoxSelection) // if it is on, we have to visualize whole model - "skin only visualization" has to be turned off
            {
                visualizeSkinOnly = false;
                emit optionVisualizeSkinOnlyChanged();
            }
            // if there is already something to visualize, re-setup it based on the new visualization option
            if (myoptimizer->isQualityComputed())
            {
                if (visualizeBoxSelection)
                {
                    for (int i = 0; i < curSelectionBoxes.size(); i++)
                    {
                        if (curSelectionBoxes[i])
                            delete curSelectionBoxes[i];
                    }
                    curSelectionBoxes.clear();
                    curSelectionBoxes = myoptimizer->generateSelectionBoxes();
                }
                setupVisualization(); // assumes the quality is based on the context model - might not be always true in the future?
            }
        }

        void MeshOptimizing::setOptionVisualizeSkinOnly(const QVariant &value) {
            visualizeSkinOnly = value.toBool();
            emit optionVisualizeSkinOnlyChanged();
            if (visualizeSkinOnly) // if it is on, we cannot properly visualize selection by boxes - "selection by boxes visualization" has to be turned off
            {
                visualizeBoxSelection = false;
                emit optionVisualizeBoxSelectionChanged();
            }
            // if there is already something to visualize, re-setup it based on the new visualization option
            if (myoptimizer->isQualityComputed())
                setupVisualization(); // assumes the quality is based on the context model - might not be always true in the future?
        }

        void MeshOptimizing::setOptionVisualizationOn(const QVariant &value) {
            visualizationOn = value.toBool();
            // changing to the visualization panel causes a new framebuffer to be created -> new camera -> need to reset
            // would be nice if we instead kept the same framebuffer and just toggled it visible / invisible instead
            resetCamera = true; 
            emit optionVisualizationOnChanged();
            // if there is already something to visualize, re-setup it based on the new visualization option
            if (myoptimizer->isQualityComputed())
                setupVisualization(); // assumes the quality is based on the context model - might not be always true in the future?
        }

        void MeshOptimizing::setEntityToProcess(QString entityName)
        {
            std::cout << "setting " << entityName.toStdString() << std::endl;
            entityToProcessName = entityName;
            myoptimizer->setIsQualityComputed(false);
            emit qualityStatusChanged();
        }

        void MeshOptimizing::setOptionSmoothSelectedOnly(const QVariant &value) {
            smoothSelectedOnly = value.toBool();
        }

        void MeshOptimizing::setOptionPassBandValue(const QVariant &value) {
            passBandValue = value.toDouble();
        }

        void MeshOptimizing::exportQualityfile(std::string const& file) const {
            myoptimizer->exportQuality(file);
        }
        

        void MeshOptimizing::exportQuality(const QUrl& file) {
            pInfo() << START << "Save Quality in file: " << file.path() ;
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

		bool MeshOptimizing::optionTaubinFIR() const {
			return m_option.at(QUALITY_OPT::TaubinFIR);
		}

		bool MeshOptimizing::optionKrigBox() const {
			return m_option.at(QUALITY_OPT::KrigBox);
		}

		bool MeshOptimizing::optionElementInvertedKriging() const {
			return m_option.at(QUALITY_OPT::ElementInvertedKriging);
		}

        bool MeshOptimizing::optionGenerateBoxes() const {
            return generateBoxes;
        }

        bool MeshOptimizing::optionVisualizeBoxSelection() const {
            return visualizeBoxSelection;
        }

        bool MeshOptimizing::optionVisualizeSkinOnly() const {
            return visualizeSkinOnly;
        }

        bool MeshOptimizing::optionVisualizationOn() const {
            return visualizationOn;
        }

        double MeshOptimizing::optionPassBandValue() const {
            return passBandValue;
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

		bool MeshOptimizing::origModelLoaded() const {
			return isOrigModelLoaded;
		}

        QString MeshOptimizing::entityToProcess() const {
            return entityToProcessName;
        }

        bool MeshOptimizing::optionSmoothSelectedOnly() const {
            return smoothSelectedOnly;
        }

        tableQualityManager::tableQualityManager() : 
			m_mes(new TableQualityModelMES()), m_vtk(new TableQualityModelVTK()), m_surfsmooth(new TableQualityModelSurfSmooth()) {};

        tableQualityManager::~tableQualityManager() {
            if (m_mes != nullptr)
                delete m_mes;
            if (m_vtk != nullptr)
				delete m_vtk;
			if (m_surfsmooth != nullptr)
				delete m_surfsmooth;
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
            else if (metric == METRIC_TYPE::SURFSMOOTH || metric == METRIC_TYPE::CREASEDET) {
				if (m_surfsmooth == nullptr)
					m_surfsmooth = new TableQualityModelSurfSmooth();
				return m_surfsmooth;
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
            else if (metric == METRIC_TYPE::SURFSMOOTH || metric == METRIC_TYPE::CREASEDET) {
				m_surfsmooth = table;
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
			if (m_surfsmooth != nullptr) {
				m_surfsmooth->clear();
				m_surfsmooth->resetThreshold();
			}
        }


        OptimizerManager::OptimizerManager(){
            m_mapoptimizer[METRIC_TYPE::VTK] = new meshoptimizer::meshOptimizerInterface();
            m_mapoptimizer[METRIC_TYPE::VTK]->setMetric(METRIC_TYPE::VTK);
            m_mapoptimizer[METRIC_TYPE::MESQUITE] = new meshoptimizer::meshOptimizerInterface();
			m_mapoptimizer[METRIC_TYPE::MESQUITE]->setMetric(METRIC_TYPE::MESQUITE);
            m_mapoptimizer[METRIC_TYPE::CREASEDET] = new meshoptimizer::meshOptimizerInterface();
            m_mapoptimizer[METRIC_TYPE::CREASEDET]->setMetric(METRIC_TYPE::CREASEDET);
			m_mapoptimizer[METRIC_TYPE::SURFSMOOTH] = new meshoptimizer::meshOptimizerInterface();
			m_mapoptimizer[METRIC_TYPE::SURFSMOOTH]->setMetric(METRIC_TYPE::SURFSMOOTH);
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

