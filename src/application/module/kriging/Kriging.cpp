#include "Kriging.h"

#include <utility>
#include <functional>

#include "common/Context.h"
#include "common/XMLValidationProcess.h"
#include "common/KrigingTargetGenerator.h"

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Helper.h"

#include "vtkSurfaceDistance.h"
#include <vtkColorTransferFunction.h>
#include <vtkPointData.h>
#include <vtkPolyDataMapper.h>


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

            m_krigingdisplay.init(&m_kriging, &Context::instance().display());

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
            FEModelVTK* femVTK = Context::instance().project().model().fem().getFEModelVTK();
            if (!Context::instance().display().HasActor("skinmesh"))
            {
                vtkSmartPointer<vtkPolyData> skin =
                    femVTK->getSkin(false, Context::instance().project().model().metadata().entities(), Context::instance().project().model().fem());
                Context::instance().display().AddVtkPointSet(skin, "skinmesh", false, DISPLAY_MODE::ENTITIES, true, false);
                return;
            }
            std::vector<std::string> names = Context::instance().display().GetActorsWithSelectedNodes();
            for (std::string name : names)
            {
                if (name != "skinmesh") continue;
                vtkSmartPointer<vtkPolyData> entity = vtkPolyData::SafeDownCast(Context::instance().display().GetDisplayActors()->at(name)->GetMapper()->GetInput());
                if (entity != NULL)
                {
                    vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(entity, false);
                    vtkIdType selectedNode = -1;
                    vtkIdType selectedNode2 = -1;
                    for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                    {
                        if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                        {
                            if (selectedNode == -1)
                                selectedNode = i;
                            else
                            {
                                selectedNode2 = i;
                                break;
                            }
                        }
                    }
                    if (computedGeodesics.find(name) == computedGeodesics.end()) // if it was not computed yet, compute it
                    {
                        vtkSmartPointer<vtkSurfaceDistance> geoH = vtkSmartPointer<vtkSurfaceDistance>::New();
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

                    if (selectedNode2 != -1)
                    {
                        double point1[3], point2[3];
                        entity->GetPoint(selectedNode, point1);
                        entity->GetPoint(selectedNode2, point2);
                        double eucDist = sqrt(vtkMath::Distance2BetweenPoints(point1, point2));
                        std::cout << "geodist: " << (*mat)(selectedNode, selectedNode2) << ", eucDist: " << eucDist << std::endl;
                    }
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
                    vtkSmartPointer<vtkSurfaceDistance> geoH = vtkSmartPointer<vtkSurfaceDistance>::New();
                    geoH->SetInputData(entity);
                    geoH->SetComputeForSource(true);
                    geoH->SetSourcePoints(source);
                    geoH->Update();
                    geoH->PrintSelf(std::cout, *vtkIndent::New());
                    vtkSmartPointer<vtkPolyData> output = geoH->GetOutput();
                    vtkSmartPointer<vtkDoubleArray> heatMap = vtkDoubleArray::SafeDownCast(
                        output->GetPointData()->GetArray(vtkSurfaceDistance::surfaceDistanceMapName.c_str()));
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
            pInfo() << START << "Module Kriging initialization ";
            m_currentControlPointSource = "";
            m_currentTargetPoints = "";
            m_kriging.clearSystemMatrix();
            //m_controlPointsSource.clear();
            //m_targetPoints.clear();
            //m_assoSourceTargetPoints.clear();
            //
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
            m_krigingdisplay.reset();
            Context::instance().display().RemoveNonpersistentActors();
            // source
            for (auto const& curset : m_controlPointsSource)  {
                m_krigingdisplay.displayControlPointsSource(curset.first, true, false);
            }
            if (m_currentControlPointSource.size() > 0)
                m_krigingdisplay.HighlightControlPointsSource(m_currentControlPointSource, false);
            // target
            piper::hbm::TargetList const& target = Context::instance().project().target();
            for (auto const& curset : target.controlPoint)  {
                if (m_targetPoints.find(curset.name()) != m_targetPoints.end()) {
                    m_krigingdisplay.displayControlPointsTarget(curset.name(), true, false);
                }
            }
            if (m_currentTargetPoints.size() > 0) {
                if (m_assoSourceTargetPoints.find(m_currentTargetPoints) == m_assoSourceTargetPoints.end())
                    m_krigingdisplay.HighlightControlPointsTarget(m_currentTargetPoints, false);
                else
                    m_krigingdisplay.HighlightControlPointsTarget(m_currentTargetPoints, false, m_assoSourceTargetPoints[m_currentTargetPoints]);
            }
            //
            //updateDisplayControlPointsSource();
            //updateDisplayTargetPoints();
            //updateDisplayCurrentControlPointsSource();
            //updateDisplayCurrentTargetPoints();
            Context::instance().display().Refresh();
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
            setUpKrigingSystem();
            updateDisplay();
            emit this->targetPointsChanged();
        }

        void Kriging::removeAssoSourceTarget(QString const& target) {
            if (m_assoSourceTargetPoints.find(target.toStdString()) != m_assoSourceTargetPoints.end()) {
                m_assoSourceTargetPoints.erase(target.toStdString());
                setUpKrigingSystem();
                updateDisplay();
            }
            emit this->targetPointsChanged();
        }

        void Kriging::setUpKrigingSystem() {
            std::vector<Coord> coord_source, coord_target;
            collectControlPoints(coord_source, coord_target);
            m_kriging.clearSystemMatrix();
            m_kriging.setControlPoints(coord_source, coord_target,
                Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET));
            m_kriging.compute(true);
        }

        void Kriging::generatePreview() {
            if (m_assoSourceTargetPoints.size()>0) // at least one asso is required to define kriging system and generate preview
                m_krigingdisplay.updatePreview();
            else
                pCritical() << "Kriging deformation is not defined: No control points source are associated with target points.";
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
                size_t nb = std::min(curvcoord_target.size(), curvcoord_source.size());
                if (curvcoord_target.size() < curvcoord_source.size())
                    pWarning() << "the number of target points is inferior to the number of source points when " << cur.first
                    << " is associated with source control point " << cur.second << ". Only the first " << nb << " points are considered.";
                else if (curvcoord_target.size() > curvcoord_source.size())
                    pWarning() << "the number of source points is inferior to the number of target points when " << cur.first
                    << " is associated with source control point " << cur.second << ". Only the first " << nb << " points are considered.";
                for (size_t n = 0; n < nb; n++) {
                    sourcecoord.push_back(curvcoord_source[n]);
                    targetcoord.push_back(curvcoord_target[n]);
                }
            }
        }


        void Kriging::krige() {
            setOperationSignals(false);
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
