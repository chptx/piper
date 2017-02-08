#include "Kriging.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QFile>
#include <QProcess>
#include <QCoreApplication>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <utility>
#include <functional>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"
#include "common/KrigingTargetGenerator.h"
//#include "common/ChildScaling.h"

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Metadata.h"
#include "hbm/Landmark.h"
#include "hbm/Helper.h"

#include "vtkGeodesicDistanceByHeat.h"
#include <vtkColorTransferFunction.h>

#include <vtkProperty.h>
#include <vtkPolyData.h>
#include <vtkGlyph3DMapper.h>
#include <vtkPolyDataMapper.h>
#include <vtkIntArray.h>
#include <vtkPointData.h>
#include <vtkAppendFilter.h>


#include "anatomyDB/query.h"

#include "common/OctaveProcess.h"
#include "common/helper.h"


namespace piper {
    namespace kriging {
        using namespace hbm;


        ModelTableSimple::ModelTableSimple(std::map<std::string, int> const& listnames, QObject *parent) : QAbstractListModel(parent) {
            construct(listnames);
        }

        int ModelTableSimple::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return 2;
        }

        int ModelTableSimple::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant ModelTableSimple::data(const QModelIndex &index, int role) const {
            switch (role) {
            case NameRole:
                return items[index.row()]->m_name;
            default:
                return items[index.row()]->m_name;
            case NbRole:
                return items[index.row()]->m_nb;
            }
        }

        QHash<int, QByteArray> ModelTableSimple::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[NameRole] = "NameRole";
            roles[NbRole] = "NbRole";
            return roles;
        }

        bool ModelTableSimple::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case NameRole: items[index.row()]->m_name = value.toString(); break;
            case NbRole: items[index.row()]->m_nb = value.toInt(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        void ModelTableSimple::construct(std::map<std::string, int> const& listnames) {
            items.clear();
            this->beginResetModel();
            if (listnames.size() > 0) {
                for (auto const& cur : listnames)
                    items.append(new ModeItem(QString::fromStdString(cur.first), cur.second));
            }
            this->endResetModel();
        }


        Qt::ItemFlags ModelTableSimple::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void ModelTableSimple::clear() {
            items.clear();
            this->beginResetModel();
            this->endResetModel();
        }

        QVariant const ModelTableSimple::get(QString const& value) const {
            int count = 0;
            for (auto const& cur : items) {
                if (cur->m_name == value)
                    return count;
                else count++;
            }
            return -1;
        }

        ModelTableTarget::ModelTableTarget(std::map<std::string, int> const& listnames, std::map<std::string, std::string> const& list_assoc, QObject *parent) : QAbstractListModel(parent) {
            construct(listnames, list_assoc);
        }

        int ModelTableTarget::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return 3;
        }

        int ModelTableTarget::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant ModelTableTarget::data(const QModelIndex &index, int role) const {
            switch (role) {
            case NameRole:
                return items[index.row()]->m_name;
            default:
                return items[index.row()]->m_name;
            case NbRole:
                return items[index.row()]->m_nb;
            case AssocRole:
                return items[index.row()]->m_assoc;
            }
        }

        QHash<int, QByteArray> ModelTableTarget::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[NameRole] = "NameRole";
            roles[NbRole] = "NbRole";
            roles[AssocRole] = "AssocRole";
            return roles;
        }

        bool ModelTableTarget::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case NameRole: items[index.row()]->m_name = value.toString(); break;
            case NbRole: items[index.row()]->m_nb = value.toInt(); break;
            case AssocRole: items[index.row()]->m_assoc = value.toString(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        void ModelTableTarget::construct(std::map<std::string, int> const& listnames, std::map<std::string, std::string> const& list_assoc) {
            items.clear();
            this->beginResetModel();
            if (listnames.size() > 0) {
                for (auto const& cur : listnames) {
                    if (list_assoc.find(cur.first) == list_assoc.end())
                        items.append(new ModeItemTarget(QString::fromStdString(cur.first), cur.second));
                    else
                        items.append(new ModeItemTarget(QString::fromStdString(cur.first), cur.second, QString::fromStdString(list_assoc.at(cur.first))));
                }
            }
            this->endResetModel();
        }


        Qt::ItemFlags ModelTableTarget::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void ModelTableTarget::clear() {
            items.clear();
            this->beginResetModel();
            this->endResetModel();
        }

        QVariant const ModelTableTarget::get(QString const& value) const {
            int count = 0;
            for (auto const& cur : items) {
                if (cur->m_name == value)
                    return count;
                else count++;
            }
            return -1;
        }

        QString const ModelTableTarget::getSource(int index) const {
            if (items.at(index)->m_assoc.isEmpty())
                return QString("Select");
            else
                return items.at(index)->m_assoc;
        }


        Kriging::Kriging()
            : model_controlPointsSource(new ModelTableSimple())
            , m_currentControlPointSource("")
            , model_targetPoints(new ModelTableTarget())
            , m_currentTargetPoints("")
        {
            
            connect(&Context::instance(), &Context::modelUpdated, this, &Kriging::updateDisplay);
            connect(&Context::instance(), &Context::targetChanged, this, &Kriging::updateTargets);

            connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::availableControlPointsChanged);
            connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::currentListSourcePointsChanged);

            connect(this, &Kriging::targetPointsChanged, this, &Kriging::availableTargetPointsChanged);

            Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES);

            //InitModuleData();
        }

        Kriging::~Kriging() {
            m_nodes.clear();
            if (model_controlPointsSource != nullptr) {
                model_controlPointsSource->clear();
                delete model_controlPointsSource;
            }
            if (model_targetPoints != nullptr) {
                model_targetPoints->clear();
                delete model_targetPoints;
            }

            Context::instance().display().RemoveNonpersistentActors();
        }

        void Kriging::computeAllGeodesicShowSelected()
        {
            std::vector<std::string> names = Context::instance().display().GetActorsWithSelectedNodes();
            FEModelVTK* femVTK = Context::instance().project().model().fem().getFEModelVTK();
            for (std::string name : names)
            {
                vtkSmartPointer<vtkPolyData> entity = vtkPolyData::SafeDownCast(Context::instance().display().GetDisplayActors()->at(name)->GetMapper()->GetInput());
                if (entity != NULL)
                {
                    vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(entity, false);
                    vtkIdType selectedNode = 0;
                    for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                    {
                        if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                        {
                            selectedNode = i;
                            break;
                        }
                    }
                    if (computedGeodesics.find(name) == computedGeodesics.end()) // if it was not computed yet, compute it
                    {
                        vtkSmartPointer<vtkGeodesicDistanceByHeat> geoH = vtkSmartPointer<vtkGeodesicDistanceByHeat>::New();
                        geoH->SetInputData(entity);
                        geoH->SetComputeForSource(false);
                        time_t start = clock();
                        geoH->Update();
                        time_t end = clock();
                        std::cout << "All distances computed in: " << (((double)end - start) / CLOCKS_PER_SEC) << std::endl;
                        entity = geoH->GetOutput();
                        computedGeodesics[name] = geoH->GetDistanceMatrix();
                        Context::instance().display().AddVtkPointSet(entity, name, false, DISPLAY_MODE::ENTITIES, true, false);
                    }
                    std::shared_ptr<Eigen::MatrixXd> mat = computedGeodesics[name];
                    vtkSmartPointer<vtkDoubleArray> interpolatedMap = vtkSmartPointer<vtkDoubleArray>::New();
                    interpolatedMap->SetNumberOfComponents(1);
                    interpolatedMap->SetNumberOfValues(entity->GetNumberOfCells());
                    interpolatedMap->SetName("interpolatedHeatMap");
                    double maxVal = std::numeric_limits<double>::min();
                    double minVal = std::numeric_limits<double>::max();
                    for (vtkIdType i = 0; i < entity->GetNumberOfCells(); i++)
                    {
                        vtkIdList *points = entity->GetCell(i)->GetPointIds();
                        double val = ((*mat)(selectedNode, points->GetId(0))
                            + (*mat)(selectedNode, points->GetId(1)) + (*mat)(selectedNode, points->GetId(2))) / 3;
                        if (maxVal < val)
                            maxVal = val;
                        if (minVal > val)
                            minVal = val;
                        interpolatedMap->SetValue(i, val);
                    }
                    entity->GetCellData()->AddArray(interpolatedMap);
                    vtkSmartPointer<vtkColorTransferFunction> ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
                    ctf->AddRGBPoint(minVal, 1, 0.3, 0.3);
                    ctf->AddRGBPoint(maxVal, 0.3, 0.3, 1);

                    Context::instance().display().HighlightElementsByScalars(name, "interpolatedHeatMap", ctf);
                }
            }
            Context::instance().display().Refresh();
        }

        void Kriging::computeGeodesicSelectedPoint()
        {
            std::vector<std::string> names = Context::instance().display().GetActorsWithSelectedNodes();
            FEModelVTK* femVTK = Context::instance().project().model().fem().getFEModelVTK();
            for (std::string name : names)
            {
                vtkSmartPointer<vtkPolyData> entity = vtkPolyData::SafeDownCast(Context::instance().display().GetDisplayActors()->at(name)->GetMapper()->GetInput());
                if (entity != NULL)
                {
                    vtkSmartPointer<vtkIdList> source = vtkSmartPointer<vtkIdList>::New();
                    vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(entity, false);
                    for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                    {
                        if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                            source->InsertNextId(i);
                    }
                    vtkSmartPointer<vtkGeodesicDistanceByHeat> geoH = vtkSmartPointer<vtkGeodesicDistanceByHeat>::New();
                    geoH->SetInputData(entity);
                    geoH->SetComputeForSource(true);
                    geoH->SetSourcePoints(source);
                    geoH->Update();
                    vtkSmartPointer<vtkPolyData> output = geoH->GetOutput();
                    vtkSmartPointer<vtkDoubleArray> heatMap = vtkDoubleArray::SafeDownCast(
                        output->GetPointData()->GetArray(vtkGeodesicDistanceByHeat::heatDistanceMapName.c_str()));
                    vtkSmartPointer<vtkDoubleArray> interpolatedMap = vtkSmartPointer<vtkDoubleArray>::New();
                    interpolatedMap->SetNumberOfComponents(1);
                    interpolatedMap->SetNumberOfValues(output->GetNumberOfCells());
                    interpolatedMap->SetName("interpolatedHeatMap");
                    double maxVal = std::numeric_limits<double>::min();
                    double minVal = std::numeric_limits<double>::max();
                    for (vtkIdType i = 0; i < output->GetNumberOfCells(); i++)
                    {
                        vtkIdList *points = output->GetCell(i)->GetPointIds();
                        double val = (heatMap->GetValue(points->GetId(0))
                            + heatMap->GetValue(points->GetId(1)) + heatMap->GetValue(points->GetId(2))) / 3;
                        if (maxVal < val)
                            maxVal = val;
                        if (minVal > val)
                            minVal = val;
                        interpolatedMap->SetValue(i, val);
                    }
                    output->GetCellData()->AddArray(interpolatedMap);
                    vtkSmartPointer<vtkColorTransferFunction> ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
                    ctf->AddRGBPoint(minVal, 1, 0.3, 0.3);
                    ctf->AddRGBPoint(maxVal, 0.3, 0.3, 1);

                    Context::instance().display().AddVtkPointSet(output, name + "_heat", false, DISPLAY_MODE::ENTITIES, true, false);
                    Context::instance().display().HighlightElementsByScalars(name + "_heat", "interpolatedHeatMap", ctf);
                    Context::instance().display().SetActorVisible(name, false);
                }
            }
            Context::instance().display().Refresh();
        }



        void Kriging::InitModuleData(QString const& initdata) {
            setOperationSignals(true);
            void(*initModuleDataWrapper)(piper::kriging::Kriging*, void (Kriging::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < Kriging, void (Kriging::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(initModuleDataWrapper,
                this, &piper::kriging::Kriging::doInitModuleData, initdata.toStdString()),
                false, false, false, false, false);
        }

        void Kriging::doInitModuleData(std::string const& initdata) {
            pInfo() << START << "Module Kirging initialization ";
            Context::instance().display().RemoveNonpersistentActors();
            m_previewmodels.clear();
            m_currentControlPointSource = "";
            m_currentTargetPoints = "";
            m_ControlPointsMesh.clear();
            m_TargetPointsMesh.clear();
            m_TargetAssoMesh.clear();
            checkControlsourcePoints();
            checkTargetPoints();
            if (initdata != "none") {
                addControlPointsSource(QString::fromStdString(initdata));
                addTargetPoints(QString::fromStdString(initdata));
            }
            updateDisplay();
            pInfo() << DONE;
        }

        void Kriging::updateTargets() {
            checkTargetPoints();
            emit this->targetPointsChanged();
        }

        void Kriging::checkControlsourcePoints() {
            if (!Context::instance().hasModel()) {
                m_controlPointsSource.clear();
                m_ControlPointsMesh.clear();
                return;
            }
            if (m_controlPointsSource.size() > 0) {
                // chekck it exists in metadata
                std::vector<std::string> removed, removed_asso;
                for (auto const& cur : m_controlPointsSource) {
                    if (!Context::instance().project().model().metadata().hasInteractionControlPoint(cur.first))
                        removed.push_back(cur.first);
                }
                if (removed.size() > 0) {
                    for (auto const& cur : removed) {
                        m_controlPointsSource.erase(cur);
                        pWarning() << "Control point: " << cur << " has been removed from current control points selection as it is not existing in the model!";
                        if (cur == m_currentControlPointSource)
                            setCurrentControlPointSource("");
                    }
                    for (auto const& cur : removed) {
                        for (auto const& curasso : m_assoSourceTargetPoints) {
                            if (curasso.second == cur)
                                removed_asso.push_back(curasso.first);
                        }
                    }
                    if (removed_asso.size() > 0) {
                        for (auto const& cur : removed_asso) {
                            m_assoSourceTargetPoints.erase(cur);
                        }
                    }
                }
            }
        }

        void Kriging::checkTargetPoints() {
            if (!Context::instance().hasModel()) {
                m_targetPoints.clear();
                m_TargetPointsMesh.clear();
                m_TargetAssoMesh.clear();
                m_assoSourceTargetPoints.clear();
                return;
            }
            if (m_targetPoints.size() > 0) {
                std::set<std::string> targetname;
                std::vector<std::string> removed;
                for (auto const& cur : Context::instance().project().target().controlPoint)
                    targetname.insert(cur.name());
                for (auto const& cur : m_targetPoints) {
                    if (targetname.find(cur.first) == targetname.end()) {
                        removed.push_back(cur.first);
                        pWarning() << "Target Control point: " << cur.first << " has been removed from current target control points selection as it is not extist in the model!";
                        setCurrentTargetPoints("");
                    }
                }
                if (removed.size() > 0) {
                    for (auto const& cur : removed) {
                        m_targetPoints.erase(cur);
                        if (m_assoSourceTargetPoints.find(cur) != m_assoSourceTargetPoints.end())
                            m_assoSourceTargetPoints.erase(cur);
                    }
                }
            }
        }

        void Kriging::doLoadCtrlPtSrc(std::string const& filename, std::string const& name) {
            if (Context::instance().project().model().empty()){
                pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
                pCritical() << QStringLiteral("while loading control points : no  model.");
                return;
            }

            pInfo() << START << "Load control points (" << name << "): " << filename;

            CtrlPtLoader myLoader(filename);
            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();

            //store data in a ctrlptset
            InteractionControlPointSet ctrlPt;
            ctrlPt.setName(name);
            ctrlPt.setControlPointRole(InteractionControlPointSet::ControlPointRole::CONTROLPOINT_SOURCE);
            InteractionControlPoint def; // points with no association
            auto it = myLoader.getData().begin();
            int i = 0;
            hbm::Coord tempCoord;
            while (it != myLoader.getData().end()){
                if (i == 0){
                    tempCoord[0] = *it;
                }
                else if (i == 1){
                    tempCoord[1] = *it;
                }
                else if (i >= 2){
                    tempCoord[2] = *it;
                    def.getControlPt3dCont().push_back(tempCoord);
                }

                if (i >= 2)
                    i = 0;
                else
                    ++i;
                ++it;
            }
            ctrlPt.addControlPointSubset(def);
            if (hbmref.metadata().addInteractionControlPoint(ctrlPt)) {
                addControlPointsSource(QString::fromStdString(name));
                size_t nb = Context::instance().project().model().metadata().interactionControlPoint(name).getNbControlPt();
                pInfo() << DONE << " loaded source control points: " << name << " with " << nb << " control points.";
            }
            else {
                pCritical() << "Control points with name " << name << " already exist in metadata.";
            }
        }


        void Kriging::loadCtrlPtSrc(QUrl filename, QString const& name){
            if (filename.toLocalFile().toStdString().size() > 0) {
                setOperationSignals(true);
                void(*loadCtrlPtSrcWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const&)
                    = &piper::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const& > ;

                Context::instance().performAsynchronousOperation(std::bind(loadCtrlPtSrcWrapper, this,
                    &piper::kriging::Kriging::doLoadCtrlPtSrc, filename.toLocalFile().toStdString(), name.toStdString()),
                    false, false, false, false, false);
            }
        }

        void Kriging::doLoadTargetPoint(std::string const& filename, std::string const& name) {
            if (Context::instance().project().model().empty()){
                pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
                pCritical() << QStringLiteral("while loading target points : no  model.");
                return;
            }
            pInfo() << START << "Load target points (" << name << "): " << filename;

            CtrlPtLoader myLoader(filename);
            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();

            //store data in a ctrlptset
            auto it = myLoader.getData().begin();
            int i = 0;
            hbm::Coord tempCoord;
            std::vector<hbm::Coord> vcoord;
            while (it != myLoader.getData().end()){
                if (i == 0){
                    tempCoord[0] = *it;
                }
                else if (i == 1){
                    tempCoord[1] = *it;
                }
                else if (i >= 2){
                    tempCoord[2] = *it;
                    vcoord.push_back(tempCoord);
                }

                if (i >= 2)
                    i = 0;
                else
                    ++i;
                ++it;
            }
            // define target
            ControlPoint addtarget;
            addtarget.setName(name);
            addtarget.setValue(vcoord);
            addtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
            Context::instance().project().target().add(addtarget);


            addTargetPoints(QString::fromStdString(name));

            pInfo() << SUCCESS << "loaded target points: " << name << " with " << vcoord.size() << " points.";

        }

        void  Kriging::loadTargetPoint(QUrl filename, QString const& name){
            if (filename.toLocalFile().toStdString().size() > 0) {
                setOperationSignals(true);
                void(*loadTargetPointWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const&)
                    = &piper::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const& > ;

                Context::instance().performAsynchronousOperation(std::bind(loadTargetPointWrapper,
                    this, &piper::kriging::Kriging::doLoadTargetPoint, filename.toLocalFile().toStdString(), name.toStdString()),
                    false, false, false, false, false);
            }
        }

        void  Kriging::loadCtrlPtNugget(QUrl filename){

            if (Context::instance().project().model().empty()){
                pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
                pCritical() << QStringLiteral("while loading control points : no  model.");
                return;
            }
            CtrlPtLoader myLoader(filename.toLocalFile().toStdString());


            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();

            std::vector<double> * ctrlPtWeight = nullptr;
            auto itFirstCtrlPt = ctrlPtCont.begin();
            auto itSecondCtrlPt = ctrlPtCont.begin();
            if (ctrlPtCont.size() > 1)
                ++itSecondCtrlPt;
            else
                itSecondCtrlPt = ctrlPtCont.end();

            if (itFirstCtrlPt == ctrlPtCont.end() && itSecondCtrlPt == ctrlPtCont.end()){
                pInfo() << FAILEDMSG << "Cannot set weight if no control points defined.";
                return;
            }
            else if (itSecondCtrlPt != ctrlPtCont.end()){ //second control point defined 
                if ((*itSecondCtrlPt).second.getControlPointsSubset("").getWeight().size() > 0){ // reset its weight if defined
                    ctrlPtWeight = &(*itSecondCtrlPt).second.getControlPointsSubset("").getWeight();
                }
                else{ //otherwise reset first control points weight
                    ctrlPtWeight = &(*itFirstCtrlPt).second.getControlPointsSubset("").getWeight();
                }
            }
            else{ //only one first control point defined
                ctrlPtWeight = &(*itFirstCtrlPt).second.getControlPointsSubset("").getWeight();
            }

            //store data in a ctrlptset
            auto it = myLoader.getData().begin();
            ctrlPtWeight->clear();
            while (it != myLoader.getData().end()){
                ctrlPtWeight->push_back(*it);
                ++it;
            }

            pInfo() << SUCCESS << "Loaded model and control points.";
        }

        void Kriging::doSetResultinHistory(std::string const& historyName) {
            pInfo() << START << "Save model in history ";
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            Context::instance().addNewHistory(QString::fromStdString(historyName));
            Context::instance().display().RemoveNonpersistentActors();
            // copy new nodes coordinates in the current model in history
            femodel.getNodes() = m_nodes;
            femodel.updateVTKRepresentation();
            // ugly workaround assuming that kirging is used only in scaling workflow!!!!! done for Beta version
            TargetList const& target = Context::instance().project().target();
            Metadata& metadata = Context::instance().project().model().metadata();
            //look for age target
            if (target.age.size() == 1) {
                if (metadata.anthropometry().age.isDefined())
                    metadata.anthropometry().age.convertToUnit(metadata.ageUnit());
                    metadata.anthropometry().age.setValue(target.age.begin()->value());
            }
            //lokk for height target
            if (target.height.size() == 1) {
                if (metadata.anthropometry().height.isDefined())
                    metadata.anthropometry().height.convertToUnit(metadata.lengthUnit());
                metadata.anthropometry().height.setValue(target.height.begin()->value());
            }
            std::string curmodel = Context::instance().currentModel().toStdString();
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
            //emit Context::instance().modelUpdated();
        }

        void Kriging::setResultinHistory(QString const& historyName) {
            setOperationSignals(true);
            void(*setResultinHistoryWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)(std::string const&), std::string const& > ;

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::kriging::Kriging::doSetResultinHistory, historyName.toStdString()),
                false, true, true, false, false);
        }



        QString Kriging::getValidControlPointSetName() const {
            Metadata::InteractionControlPointCont & ctrlPtCont = Context::instance().project().model().metadata().interactionControlPoints();
            std::string trame("ControlPoints");
            std::string validname(trame);
            std::vector<std::string> vnames;
            if (ctrlPtCont.size() > 0) {
                for (auto const& cur : ctrlPtCont)
                    vnames.push_back(cur.first);
            }
            getValidName(trame, vnames);
            return QString::fromStdString(trame);
        }

        QString Kriging::getValidTargetPointName() const {
            piper::hbm::TargetList const& target = Context::instance().project().target();
            std::string trame("TargetPoints");
            std::vector<std::string> vnames;
            if (target.controlPoint.size() > 0) {
                for (auto const& cur : target.controlPoint)
                    vnames.push_back(cur.name());
            }
            getValidName(trame, vnames);
            return QString::fromStdString(trame);
        }

        QString Kriging::currentControlPoints() const {
            return QString::fromStdString(m_currentControlPointSource);
        }

        QString Kriging::currentTargetPoints() const {
            return QString::fromStdString(m_currentTargetPoints);
        }

        QStringList Kriging::availableControlPoints() const {
            Metadata::InteractionControlPointCont & ctrlPtCont = Context::instance().project().model().metadata().interactionControlPoints();
            QStringList list;
            list.append("Select");
            if (ctrlPtCont.size() > 0) {
                for (auto const& cur : ctrlPtCont) {
                    if (m_controlPointsSource.find(cur.first) == m_controlPointsSource.end())
                        list.append(QString::fromStdString(cur.first));
                }
            }
            return list;
        }

        QStringList Kriging::currentListSourcePoints() const {
            QStringList list;
            list.append("Select");
            for (auto const& cur : m_controlPointsSource)
                list.append(QString::fromStdString(cur.first));
            return list;
        }

        QStringList Kriging::availableTargetPoints() const {
            QStringList list;
            list.append("Select");
            if (Context::instance().project().target().controlPoint.size() > 0) {
                for (auto const& cur : Context::instance().project().target().controlPoint) {
                    if (m_targetPoints.find(cur.name()) == m_targetPoints.end())
                        list.append(QString::fromStdString(cur.name()));
                }
            }
            return list;
        }

        ModelTableSimple* Kriging::controlPointsSource() const {
            model_controlPointsSource->clear();
            if (m_controlPointsSource.size() > 0)
                model_controlPointsSource->construct(m_controlPointsSource);
            return model_controlPointsSource;
        }

        ModelTableTarget* Kriging::targetPoints() const {
            model_targetPoints->clear();
            if (m_targetPoints.size() > 0)
                model_targetPoints->construct(m_targetPoints, m_assoSourceTargetPoints);
            return model_targetPoints;
        }

        void Kriging::addControlPointsSource(QString const& name) {
            m_controlPointsSource[name.toStdString()] = (int)Context::instance().project().model().metadata().interactionControlPoint(name.toStdString()).getNbControlPt();
            setCurrentControlPointSource(name);
            emit this->controlPointsSourceChanged();
        }

        void Kriging::addTargetPoints(QString const& name) {
            size_t n = 0;
            for (auto const& cur : Context::instance().project().target().controlPoint) {
                if (name.toStdString() == cur.name()) {
                    n = cur.value().size();
                    break;
                }
            }
            m_targetPoints[name.toStdString()] = (int)n;
            setCurrentTargetPoints(name);
            emit this->targetPointsChanged();
        }

        void Kriging::removeControlPointsSource(QString const& name) {
            m_controlPointsSource.erase(name.toStdString());
            for (auto & cur : m_assoSourceTargetPoints) {
                if (cur.second == name.toStdString())
                    m_assoSourceTargetPoints.erase(cur.first);
                //removeAssoSourceTarget(QString::fromStdString(cur.first));
            }

            setCurrentControlPointSource("");
            emit this->controlPointsSourceChanged();
            emit this->targetPointsChanged();
        }

        void Kriging::removeTargetPoints(QString const& name) {
            m_targetPoints.erase(name.toStdString());
            if (m_assoSourceTargetPoints.find(name.toStdString()) != m_assoSourceTargetPoints.end())
                m_assoSourceTargetPoints.erase(name.toStdString());
            setCurrentTargetPoints("");
            emit this->targetPointsChanged();
        }


        void Kriging::updateDisplay() {
            Context::instance().display().RemoveNonpersistentActors();
            m_ControlPointsMesh.clear();
            m_TargetPointsMesh.clear();
            m_TargetAssoMesh.clear();
            updateDisplayControlPointsSource();
            updateDisplayTargetPoints();
            updateDisplayCurrentControlPointsSource();
            updateDisplayCurrentTargetPoints();
            Context::instance().display().Refresh();
        }

        void Kriging::updateDisplayControlPointsSource() {
            //resetActorsControlPointsSource();
            if (m_controlPointsSource.size() > 0) {
                piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
                //
                for (auto const& curset : m_controlPointsSource)  {
                    if (m_ControlPointsMesh.find(curset.first) == m_ControlPointsMesh.end()) {
                        std::vector<Coord> curvcoord;
                        metadata.interactionControlPoint(curset.first).getCoordControlPoint(fem, curvcoord);
                        // create a vtk polydata for cotrol points
                        vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
                        vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
                        controlPointPoints->Allocate(curvcoord.size());
                        controlPointMesh->SetPoints(controlPointPoints);
                        for (auto const& cur : curvcoord)
                            controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);

                        m_ControlPointsMesh[curset.first] = controlPointMesh;
                    }
                    Context::instance().display().AddGroupOfPoints(m_ControlPointsMesh[curset.first], "source_" + curset.first,
                        Context::instance().display().POINTHIGHLIGHT_RADIUS, false, "", DISPLAY_MODE::ALL, false, false);
                    Context::instance().display().SetObjectColor("source_" + curset.first, 224.0 / 255.0, 138.0 / 255.0, 44.0 / 255.0);
                }
            }
        }

        void Kriging::updateDisplayCurrentControlPointsSource() {
            // reset color
            if (m_controlPointsSource.size() > 0) {
                piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                for (auto const& curset : m_controlPointsSource)  {
                    Context::instance().display().SetObjectColor("source_" + curset.first, 224.0 / 255.0, 138.0 / 255.0, 44.0 / 255.0);
                }
                //set curretn in red
                if (m_currentControlPointSource.size() > 0) {
                    Context::instance().display().SetObjectColor("source_" + m_currentControlPointSource, 1, 0, 0);
                }
            }
        }

        void Kriging::updateDisplayTargetPoints() {
            //resetActorsTargetPoints();
            piper::hbm::TargetList const& target = Context::instance().project().target();
            //
            if (target.controlPoint.size() > 0) {
                for (auto const& curset : target.controlPoint)  {
                    if (m_targetPoints.find(curset.name()) != m_targetPoints.end()) {
                        if (m_TargetPointsMesh.find(curset.name()) == m_TargetPointsMesh.end()) {

                            std::vector<Coord> const& curvcoord = curset.value();
                            //
                            // create a vtk polydata for cotrol points
                            vtkSmartPointer<vtkPolyData> targetPointMesh = vtkSmartPointer<vtkPolyData>::New();
                            vtkSmartPointer<vtkPoints> targetPointPoints = vtkSmartPointer<vtkPoints>::New();
                            targetPointPoints->Allocate(curvcoord.size());
                            targetPointMesh->SetPoints(targetPointPoints);
                            for (auto const& cur : curvcoord)
                                targetPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);

                            m_TargetPointsMesh[curset.name()] = targetPointMesh;
                        }
                        Context::instance().display().AddGroupOfPoints(m_TargetPointsMesh[curset.name()], "target_" + curset.name(),
                            false, Context::instance().display().POINTHIGHLIGHT_RADIUS, "", DISPLAY_MODE::ALL, false, false);
                        Context::instance().display().SetObjectColor("target_" + curset.name(), 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                    }
                }
            }
        }

        void Kriging::updateDisplayCurrentTargetPoints() {
            // reset color
            if (m_targetPoints.size() > 0) {
                for (auto const& curset : m_targetPoints)  {
                    Context::instance().display().SetObjectColor("target_" + curset.first, 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                }
                //set curretn in red
                if (m_currentTargetPoints.size() > 0) {
                    Context::instance().display().SetObjectColor("target_" + m_currentTargetPoints, 0, 1, 0);
                    if (m_assoSourceTargetPoints.find(m_currentTargetPoints) != m_assoSourceTargetPoints.end()) {
                        if (m_TargetAssoMesh.find(m_currentTargetPoints) == m_TargetAssoMesh.end()) {
                            std::string assosource = m_assoSourceTargetPoints[m_currentTargetPoints];
                            size_t n_target, n_source;
                            n_target = m_targetPoints[m_currentTargetPoints];
                            n_source = m_controlPointsSource[assosource];
                            if (n_target < n_source)
                                pWarning() << "the number of target points is inferior to the number of source points.";
                            else if (n_source > n_target)
                                pWarning() << "the number of source points is inferior to the number of target points.";
                            size_t n_points = std::min(n_target, n_source);

                            vtkSmartPointer<vtkAppendFilter> appendFilter = vtkSmartPointer<vtkAppendFilter>::New();

                            appendFilter->AddInputData(m_ControlPointsMesh[m_assoSourceTargetPoints[m_currentTargetPoints]]);
                            appendFilter->AddInputData(m_TargetPointsMesh[m_currentTargetPoints]);
                            appendFilter->Update();

                            vtkSmartPointer<vtkUnstructuredGrid> assoMesh = appendFilter->GetOutput();
                            vtkIdType list[8];
                            for (size_t n = 0; n < n_points; n++) {
                                list[0] = n;
                                list[1] = n + n_source;
                                assoMesh->InsertNextCell(VTK_LINE, 2, list);
                            }
                            m_TargetAssoMesh[m_currentTargetPoints] = assoMesh;
                        }
                        Context::instance().display().AddVtkPointSet(m_TargetAssoMesh[m_currentTargetPoints], "Asso_" + m_currentTargetPoints,
                            false, DISPLAY_MODE::ALL, false, false);
                        Context::instance().display().SetObjectColor("Asso_" + m_currentTargetPoints, 255.0 / 255.0, 255.0 / 255.0, 0.0 / 255.0);
                    }
                }
            }
        }

        void Kriging::setCurrentControlPointSource(QString const& name) {
            if (m_currentControlPointSource != name.toStdString()) {
                m_currentControlPointSource = name.toStdString();
                m_currentTargetPoints = "";
                updateDisplay();
                emit this->currentControlPointsSourceChanged();
                emit this->currentTargetPointsChanged();
            }
        }

        void Kriging::setCurrentTargetPoints(QString const& name) {
            if (m_currentTargetPoints != name.toStdString()) {
                m_currentTargetPoints = name.toStdString();
                m_currentControlPointSource = "";
                updateDisplay();
                emit this->currentTargetPointsChanged();
                emit this->currentControlPointsSourceChanged();
            }
        }

        void Kriging::setAssoSourceTarget(QString const& target, QString const& source){
            m_assoSourceTargetPoints[target.toStdString()] = source.toStdString();
            updateDisplay();
            emit this->targetPointsChanged();
        }

        void Kriging::removeAssoSourceTarget(QString const& target) {
            if (m_assoSourceTargetPoints.find(target.toStdString()) != m_assoSourceTargetPoints.end()) {
                m_assoSourceTargetPoints.erase(target.toStdString());
                m_TargetAssoMesh.erase(target.toStdString());
                updateDisplay();
            }
            emit this->targetPointsChanged();
        }

        void Kriging::generatePreview() {
            setOperationSignals(false);
            void(*generatePreviewWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)())
                = &piper::wrapClassMethodCall < piper::kriging::Kriging, void (piper::kriging::Kriging::*)() > ;
            Context::instance().performAsynchronousOperation(std::bind(generatePreviewWrapper, this, &piper::kriging::Kriging::doGeneratePreview),
                false, false, false, false, false);
        }

        void Kriging::doGeneratePreview() {
            pInfo() << START << "generation of the preview: only skin entity is deformed.";

            if (m_assoSourceTargetPoints.size() == 0) {
                pCritical() << "Preview can not be generated: No control points source are associated with target points.";
                return;
            }

            FEModel femodel = Context::instance().project().model().fem();

            bool checkIndex = femodel.getMeshDefType() == MeshDefType::INDEX;
            //look for entity skin(s)
            std::vector<std::string> listskins;
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
            if (entities.size() > 0) {
                for (auto const& cur : entities) {
                    if (cur.first.substr(0, 4) == "Skin")
                        listskins.push_back(cur.first);
                }
            }
            if (listskins.size() == 0) {
                pCritical() << "No skins entities are defined in the current model: it is not possible to generate the preview of the deformation.";
                return;
            }

            // get nodes ids
            VId skinnodeids;
            for (auto const& cur : listskins) {
                VId curskinnodeids = Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem());
                skinnodeids.insert(skinnodeids.end(), curskinnodeids.begin(), curskinnodeids.end());
            }
            //get unique node ids
            SId s(skinnodeids.begin(), skinnodeids.end());
            skinnodeids.assign(s.begin(), s.end());
            Nodes nodes_before, nodes_after;
            // get copy of nodes that define entities skin(s)
            for (auto const& cur : skinnodeids) {
                NodePtr nd(new Node(*femodel.get<Node>(cur)));
                nodes_before.setEntity(NodePtr(nd));
            }

            //// check if VTK rep for entitites has been already generated
            //if (!Context::instance().display().HasActor(listskins[0]))
            //    Context::instance().display().s

            // extract VTK mesh entities to display them
            for (auto const& cur : listskins) {
                vtkSmartPointer<vtkPolyData> curentity = vtkSmartPointer<vtkPolyData>::New();
                curentity->DeepCopy(Context::instance().project().model().fem().getFEModelVTK()->getEntity2DElements(cur));
                if (curentity == nullptr)
                    pWarning() << "Missing mesh display for entity: " << cur << ".";
                m_previewmodels[cur] = curentity;
            }

            // Kriging on skins entities for preview
            std::vector<Coord> coord_source, coord_target;
            collectControlPoints(coord_source, coord_target);
            KrigingPiperInterface m_kriging;
            m_kriging.clearSystemMatrix();
            m_kriging.setControlPoints(coord_source, coord_target,
                Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET));
            m_kriging.compute();
            nodes_after = nodes_before;
            m_kriging.applyDeformation(nodes_before, &nodes_after);
            // update m_previewmodels
            for (auto & cur : m_previewmodels) {
                vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(cur.second->GetPointData()->GetArray("nid"));
                bool isMeshDefIndex = femodel.getMeshDefType() == MeshDefType::INDEX;
                for (int i = 0; i < nid->GetNumberOfTuples(); i++) // for each node in the vtk representation
                {
                    int feNodeId = isMeshDefIndex ? i : nid->GetValue(i);
                    if (nodes_after.getEntity(feNodeId) != nullptr) {
                        cur.second->GetPoints()->SetPoint(i, nodes_after.getEntity(feNodeId)->getCoordX(), nodes_after.getEntity(feNodeId)->getCoordY(), nodes_after.getEntity(feNodeId)->getCoordZ());
                    }
                }
                // add preview models as non persistent actors
                std::string name("preview_" + cur.first);
                Context::instance().display().AddVtkPointSet(cur.second, name, false, DISPLAY_MODE::ALL, false, true);
                // change coor and opacity
                Context::instance().display().SetObjectColor(name, 1, 0, 0, 0.5);
            }
            Context::instance().display().Refresh();
            pInfo() << DONE;
        }

        void Kriging::collectControlPoints(piper::hbm::VCoord& sourcecoord, piper::hbm::VCoord& targetcoord) const {
            sourcecoord.clear();
            targetcoord.clear();
            piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
            piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
            piper::hbm::TargetList const& target = Context::instance().project().target();

            std::vector<std::string> targets;
            for (auto const& cur : m_assoSourceTargetPoints) {
                std::vector<Coord> curvcoord_source, curvcoord_target;
                metadata.interactionControlPoint(cur.second).getCoordControlPoint(fem, curvcoord_source);
                for (auto const& curset : target.controlPoint)  {
                    if (curset.name() == cur.first)
                        curvcoord_target = curset.value();
                }
                size_t nb = std::min(curvcoord_target.size(), curvcoord_target.size());
                for (size_t n = 0; n < nb; n++) {
                    sourcecoord.push_back(curvcoord_source[n]);
                    targetcoord.push_back(curvcoord_target[n]);
                }
            }
        }


        void Kriging::krige() {
            setOperationSignals(true);
            void(*krigeWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)())
                = &piper::wrapClassMethodCall < piper::kriging::Kriging, void (piper::kriging::Kriging::*)() > ;
            Context::instance().performAsynchronousOperation(std::bind(krigeWrapper, this, &piper::kriging::Kriging::doKrige),
                false, false, false, false, false);
        }


        void Kriging::doKrige() {
            pInfo() << START << "Applying kriging to the model.";

            if (m_assoSourceTargetPoints.size() == 0) {
                pCritical() << "Kriging deformation is not defined: No control points source are associated with target points.";
                return;
            }

            if (Context::instance().project().model().empty()){
                pCritical() << QStringLiteral("while trying to apply kriging deformation : no model.");
            }
            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont  & ctrlPtCont = hbmref.metadata().interactionControlPoints();


            // collect source & target control points coord and prepare matrix 
            std::vector<Coord> coord_source, coord_target;
            collectControlPoints(coord_source, coord_target);
            KrigingPiperInterface m_kriging;
            m_kriging.clearSystemMatrix();
            m_kriging.setControlPoints(coord_source, coord_target,
                Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET));
            m_kriging.compute();

            // copy fem nodes
            m_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
            m_kriging.applyDeformation(hbmref.fem().getNodes(), &m_nodes);

            pInfo() << DONE;
            emit this->deformed();
        }

        void Kriging::setOperationSignals(bool initModuleGUI)
        {
            disconnect(&Context::instance(), &Context::operationFinished, this, &Kriging::initModuleGUI);
            if (initModuleGUI)
                connect(&Context::instance(), &Context::operationFinished, this, &Kriging::initModuleGUI);
        }

        void Kriging::initModuleGUI() {
            emit this->currentControlPointsSourceChanged();
            emit this->currentTargetPointsChanged();
            emit this->controlPointsSourceChanged();
            emit this->targetPointsChanged();
        }

        void Kriging::generateTargetPoints(QUrl  scriptpath) {
            if (scriptpath.toLocalFile().toStdString().size() > 0) {
                QDir scriptDir(piper::octaveScriptDirectoryPath());
                QString scriptrelativepath = scriptDir.relativeFilePath(scriptpath.adjusted(QUrl::NormalizePathSegments).toLocalFile().replace("file:/", ""));
                //std::cout << piper::octaveScriptDirectoryPath().toStdString() << std::endl;
                //std::cout << scriptpath.adjusted(QUrl::NormalizePathSegments).toLocalFile().replace("file:/", "").toStdString() << std::endl;
                //std::cout << scriptrelativepath.toStdString() << std::endl;

                doGenerateTargetPoints(scriptrelativepath.toStdString());
                //setOperationSignals(true);
                //void(*generateTargetPointsWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)(std::string const&), std::string const&)
                //    = &piper::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)(std::string const&), std::string const& >;

                //Context::instance().performAsynchronousOperation(std::bind(generateTargetPointsWrapper, this,
                //    &piper::kriging::Kriging::doGenerateTargetPoints, scriptrelativepath.toStdString()),
                //    false, false, false, false, false);
            }
        }

        void Kriging::doGenerateTargetPoints(std::string const& scriptpath) {

            //shortcut
            piper::hbm::HumanBodyModel& hbm = Context::instance().project().model();
            piper::hbm::TargetList& targets = Context::instance().project().target();

            std::string ageUnit;

            pInfo() << START << "Apply Octave script to generate target control points from current set of source control points.";

            // export control point in basic csv format

            QString filepath = QString::fromStdString(piper::tempDirectoryPath() + "/controlpointsSource.txt");
            exportControlPointsSource(m_currentControlPointSource, filepath);



            QString outputFilePath = QString::fromStdString(piper::tempDirectoryPath() + "/controlpointsTarget.txt");
            QFileInfo infofiletarget(outputFilePath);
            QUrl urlfiletarget = QUrl::fromLocalFile(filepath);
            QFile filetarget(urlfiletarget.path());
            if (infofiletarget.exists())
                filetarget.remove();

            KrigingTargetGenerator myGenerator;

            myGenerator.compute(QString::fromStdString(scriptpath),
                QString::fromStdString(m_currentControlPointSource),
                filepath, outputFilePath);

            // read target in outputfile and make association
            if (!infofiletarget.exists()) {
                pCritical() << "Target control point file is not created: can not be loaded!";
                return;
            }
            std::string source = m_currentControlPointSource;
            std::string target = m_currentControlPointSource + "_target";
            doLoadTargetPoint(outputFilePath.toStdString(), target);
            setAssoSourceTarget(QString::fromStdString(target), QString::fromStdString(source));

            pInfo() << DONE;
        }

        //void Kriging::generateChidScalingTargetPoints() {
        //    doGenerateChidScalingTargetPoints();
        //    //setOperationSignals(true);
        //    //void(*generateChidScalingTargetPointsWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)())
        //    //    = &piper::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)() >;

        //    //Context::instance().performAsynchronousOperation(std::bind(generateChidScalingTargetPointsWrapper, this,
        //    //    &piper::kriging::Kriging::doGenerateChidScalingTargetPoints),
        //    //    false, false, false, false, false);

        //}

        //void Kriging::doGenerateChidScalingTargetPoints() {
        //    pInfo() << START << "Apply Octave script to generate target control points from current set of source control points to scale the child model.";

        //    piper::hbm::HumanBodyModel& hbm = Context::instance().project().model();

        //    // export target in temp directory
        //    QString targetfilepath = QString::fromStdString(piper::tempDirectoryPath() + "/pipertarget.ptt");
        //    QFileInfo infofile(targetfilepath);
        //    QFile file(targetfilepath);
        //    if (infofile.exists())
        //        file.remove();
        //    Context::instance().project().target().write(targetfilepath.toStdString());

        //    //export current control point source (should be one defined on child for scaling and imported as txt file!!!!)
        //    QString controlpointfilepath = QString::fromStdString(piper::tempDirectoryPath() + "/controlpointsSource.txt");
        //    exportControlPointsSource(m_currentControlPointSource, controlpointfilepath);

        //    //get age target (avoid export pmd file and read it in octave
        //    //check if model hbm is defined
        //    if (!hbm.metadata().anthropometry().age.isDefined()) {
        //        pCritical() << "Age metadata is not defined: script is not applied!";
        //        return;
        //    }
        //    double age = hbm.metadata().anthropometry().age.value();

        //    //path of the output file
        //    QString outputFilePath = QString::fromStdString(piper::tempDirectoryPath() + "/controlpointsTarget.txt");
        //    QFileInfo infofiletarget(outputFilePath);
        //    QFile filetarget(outputFilePath);
        //    if (infofiletarget.exists())
        //        filetarget.remove();


        //    // lanuch octave scripth
        //    ChildScaling myChildScaling;

        //    // load result
        //    myChildScaling.compute(age, targetfilepath, controlpointfilepath, outputFilePath);

        //    // read target in outputfile and make association
        //    if (!infofiletarget.exists()) {
        //        pCritical() << "Target control point file is not created: can not be loaded!";
        //        return;
        //    }
        //    std::string source = m_currentControlPointSource;
        //    std::string target = m_currentControlPointSource + "_target";
        //    doLoadTargetPoint(outputFilePath.toStdString(), target);
        //    setAssoSourceTarget(QString::fromStdString(target), QString::fromStdString(source));

        //    pInfo() << DONE;
        //}


        void Kriging::exportControlPointsSource(std::string const& controlPointSource, QString const& filepath) {
            if (m_currentControlPointSource == "") {
                pCritical() << "No control points are selected: script is not applied!";
                return;
            }
            piper::hbm::HumanBodyModel& hbm = Context::instance().project().model();
            
            QFileInfo infofile(filepath);
            QUrl urlfile = QUrl::fromLocalFile(filepath);
            QFile file(urlfile.path());
            if (infofile.exists())
                file.remove();
            //Stream declaration to write in a csv file
            ofstream myfile;
            //create the csv input file in the piper temp folder
            myfile.open(filepath.toStdString());

            VId vid = hbm.metadata().interactionControlPoint(m_currentControlPointSource).getGroupNodeId();
            if (vid.size() > 0) {
                for (auto const& id : vid) {
                    Coord const& coord = hbm.fem().getNode(id).get();
                    std::string key;
                    IdKey idfe;
                    hbm.fem().getInfoId<Node>(id, key, idfe);
                    myfile << idfe.id << " " << coord[0] << " " << coord[1] << " " << coord[2] << std::endl;
                }
            }
            else { //the set of control points has been imported in kriging module
                VCoord const& vcoord = hbm.metadata().interactionControlPoint(m_currentControlPointSource).getControlPt3dCont();
                int count = 1;
                for (auto const& coord : vcoord) {
                    myfile << count << " " << coord[0] << " " << coord[1] << " " << coord[2] << std::endl;
                    count++;
                }
            }
            myfile.close();
        }

    }
}
