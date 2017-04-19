#include "KrigingModule.h"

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


        ModelTableSimple::ModelTableSimple(std::map<std::string, size_t> const& listnames, QObject *parent) : QAbstractListModel(parent) {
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

        void ModelTableSimple::construct(std::map<std::string, size_t> const& listnames) {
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

        ModelTableTarget::ModelTableTarget(std::map<std::string, size_t> const& listnames,
            std::map<std::string, std::string> const& list_assoc, QObject *parent) : QAbstractListModel(parent) {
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

        void ModelTableTarget::construct(std::map<std::string, size_t> const& listnames, std::map<std::string, std::string> const& list_assoc) {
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


        KrigingModule::KrigingModule()
            : model_controlPointsSource(new ModelTableSimple())
            , m_currentControlPointSource("")
            , model_targetPoints(new ModelTableTarget())
            , m_currentTargetPoints("")
        {
            connect(&Context::instance(), &Context::modelChanged, this, &KrigingModule::reset);
            connect(&Context::instance(), &Context::modelUpdated, this, &KrigingModule::updateDisplay);
            connect(&Context::instance(), &Context::targetChanged, this, &KrigingModule::updateTargets);

            connect(this, &KrigingModule::controlPointsSourceChanged, this, &KrigingModule::availableControlPointsChanged);
            connect(this, &KrigingModule::controlPointsSourceChanged, this, &KrigingModule::currentListSourcePointsChanged);

            connect(this, &KrigingModule::targetPointsChanged, this, &KrigingModule::availableTargetPointsChanged);

            m_kriging.getKrigingInterface()->setRefHBM(&Context::instance().project().model());

            connect(&m_kriging, &Kriging::willPerformKriging, this, &KrigingModule::setUpKrigingSystem,
                Qt::ConnectionType::DirectConnection);
        }

        KrigingModule::~KrigingModule() {
            if (model_controlPointsSource != nullptr) {
                model_controlPointsSource->clear();
                delete model_controlPointsSource;
            }
            if (model_targetPoints != nullptr) {
                model_targetPoints->clear();
                delete model_targetPoints;
            }
        }

        Kriging *KrigingModule::kriging()
        {
            return &m_kriging;
        }

        void KrigingModule::computeAllGeodesicShowSelected()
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
                        geoH->SetMode(DistanceComputeSubset::AllToAll);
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
                    vtkSmartPointer<vtkDoubleArray> heatMap = vtkSmartPointer<vtkDoubleArray>::New();
                    heatMap->SetNumberOfComponents(1);
                    heatMap->SetNumberOfValues(entity->GetNumberOfPoints());
                    heatMap->SetName("heatMap");
                    double maxVal = std::numeric_limits<double>::min();
                    double minVal = std::numeric_limits<double>::max();
                    for (vtkIdType i = 0; i < entity->GetNumberOfPoints(); i++)
                    {
                        double val = ((*mat)(selectedNode, i));
                        if (maxVal < val)
                            maxVal = val;
                        if (minVal > val)
                            minVal = val;
                        heatMap->SetValue(i, val);
                    }
                    entity->GetPointData()->AddArray(heatMap);
                    vtkSmartPointer<vtkColorTransferFunction> ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
                    ctf->AddRGBPoint(minVal, 1, 0.3, 0.3);
                    ctf->AddRGBPoint(maxVal, 0.3, 0.3, 1);

                    Context::instance().display().HighlightElementsByScalars("heatMap", true, name, ctf);
                }
            }
            Context::instance().display().Refresh();
        }

        void KrigingModule::computeGeodesicSelectedPoint()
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
                    geoH->SetMode(DistanceComputeSubset::SourceToAll);
                    geoH->SetSourcePoints(source);
                    geoH->SetComputeDistance(SurfaceDistance::Biharmonic);
                    geoH->Update();
                    geoH->PrintSelf(std::cout, *vtkIndent::New());
                    vtkSmartPointer<vtkPolyData> output = geoH->GetOutput();
                    vtkSmartPointer<vtkDoubleArray> heatMap = vtkDoubleArray::SafeDownCast(
                        output->GetPointData()->GetArray(vtkSurfaceDistance::surfaceDistanceMapName.c_str()));
                    double maxVal = std::numeric_limits<double>::min();
                    double minVal = std::numeric_limits<double>::max();
                    for (vtkIdType i = 0; i < output->GetNumberOfPoints(); i++)
                    {
                        double val = heatMap->GetValue(i);
                        if (maxVal < val)
                            maxVal = val;
                        if (minVal > val)
                            minVal = val;
                    }
                    vtkSmartPointer<vtkColorTransferFunction> ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
                    ctf->AddRGBPoint(minVal, 1, 0.3, 0.3);
                    ctf->AddRGBPoint(maxVal, 0.3, 0.3, 1);

                    Context::instance().display().AddVtkPointSet(output, name + "_heat", false, DISPLAY_MODE::ENTITIES, true, false);
                    Context::instance().display().HighlightElementsByScalars(vtkSurfaceDistance::surfaceDistanceMapName.c_str(), true, name + "_heat", ctf);
                    Context::instance().display().SetActorVisible(name, false);
                }
            }
            Context::instance().display().Refresh();
        }

        void KrigingModule::reset()
        {
            m_currentControlPointSource = "";
            m_currentTargetPoints = "";
            m_kriging.getKrigingInterface()->setRefHBM(&Context::instance().project().model());

            updateDisplay();
        }

        void KrigingModule::InitModuleData(QString const& initdata) {
            setOperationSignals(true);
            void(*initModuleDataWrapper)(piper::kriging::KrigingModule*, void (KrigingModule::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < KrigingModule, void (KrigingModule::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(initModuleDataWrapper,
                this, &piper::kriging::KrigingModule::doInitModuleData, initdata.toStdString()),
                false, false, false, false, false);
        }

        void KrigingModule::doInitModuleData(std::string const& initdata) {
            pInfo() << START << "Module Kriging initialization ";
            //m_controlPointsSource.clear();
            //m_targetPoints.clear();
            //m_assoSourceTargetPoints.clear();
            //
            m_currentControlPointSource = "";
            m_currentTargetPoints = "";
            checkControlsourcePoints();
            checkTargetPoints();
            if (initdata != "none") {
                QString s = QString::fromStdString(initdata);
                addControlPointsSource(s);
                addTargetPoints(s);
                setAssoSourceTarget(s, s);
            }
            updateDisplay();
            pInfo() << DONE;
        }

        void KrigingModule::updateTargets() {
            checkTargetPoints();
            emit this->targetPointsChanged();
        }

        void KrigingModule::checkControlsourcePoints() {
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

        void KrigingModule::checkTargetPoints() {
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

        void KrigingModule::doLoadCtrlPtSrc(std::string const& filename, std::string const& name) {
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
            InteractionControlPoint ctrlPt;
            ctrlPt.setName(name);
            ctrlPt.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE);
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
                    ctrlPt.getControlPt3dCont().push_back(tempCoord);
                }

                if (i >= 2)
                    i = 0;
                else
                    ++i;
                ++it;
            }
            if (hbmref.metadata().addInteractionControlPoint(ctrlPt)) {
                addControlPointsSource(QString::fromStdString(name));
                pInfo() << DONE << " loaded source control points: " << name << " with " << 
                    Context::instance().project().model().metadata().interactionControlPoint(name)->getNbControlPt() << " control points.";
            }
            else {
                pCritical() << "Control points with name " << name << " already exist in metadata.";
            }
        }


        void KrigingModule::loadCtrlPtSrc(QUrl filename, QString const& name){
            if (filename.toLocalFile().toStdString().size() > 0) {
                setOperationSignals(true);
                void(*loadCtrlPtSrcWrapper)(piper::kriging::KrigingModule*, void (piper::kriging::KrigingModule::*)(std::string const&, std::string const&), 
                    std::string const&, std::string const&)
                    = &piper::wrapClassMethodCall < piper::kriging::KrigingModule,
                    void(piper::kriging::KrigingModule::*)(std::string const&, std::string const&), std::string const&, std::string const& >;

                Context::instance().performAsynchronousOperation(std::bind(loadCtrlPtSrcWrapper, this,
                    &piper::kriging::KrigingModule::doLoadCtrlPtSrc, filename.toLocalFile().toStdString(), name.toStdString()),
                    false, false, false, false, false);
            }
        }

        void KrigingModule::doLoadTargetPoint(std::string const& filename, std::string const& name) {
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
            addtarget.setSubsetName(name);
            addtarget.setValue(vcoord);
            addtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
            Context::instance().project().target().add(addtarget);


            addTargetPoints(QString::fromStdString(name));

            pInfo() << SUCCESS << "loaded target points: " << name << " with " << vcoord.size() << " points.";

        }

        void  KrigingModule::loadTargetPoint(QUrl filename, QString const& name){
            if (filename.toLocalFile().toStdString().size() > 0) {
                setOperationSignals(true);
                void(*loadTargetPointWrapper)(piper::kriging::KrigingModule*, void (piper::kriging::KrigingModule::*)(std::string const&, std::string const&), 
                    std::string const&, std::string const&)
                    = &piper::wrapClassMethodCall < piper::kriging::KrigingModule, 
                    void(piper::kriging::KrigingModule::*)(std::string const&, std::string const&), std::string const&, std::string const& >;

                Context::instance().performAsynchronousOperation(std::bind(loadTargetPointWrapper,
                    this, &piper::kriging::KrigingModule::doLoadTargetPoint, filename.toLocalFile().toStdString(), name.toStdString()),
                    false, false, false, false, false);
            }
        }

        void  KrigingModule::loadCtrlPtNugget(QUrl filename){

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
            else if (itSecondCtrlPt != ctrlPtCont.end())
            { //second control point defined 
                if (itSecondCtrlPt->second.getWeight().size() > 0){ // reset its weight if defined
                    ctrlPtWeight = &itSecondCtrlPt->second.getWeight();
                }
                else{ //otherwise reset first control points weight
                    ctrlPtWeight = &itFirstCtrlPt->second.getWeight();
                }
            }
            else{ //only one first control point defined
                ctrlPtWeight = &itFirstCtrlPt->second.getWeight();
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

        QString KrigingModule::getValidControlPointSetName() const {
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

        QString KrigingModule::getValidTargetPointName() const {
            piper::hbm::TargetList const& target = Context::instance().project().target();
            std::string trame("TargetPoints");
            std::vector<std::string> vnames;
            for (auto const& cur : target.controlPoint)
                vnames.push_back(cur.name());
            getValidName(trame, vnames);
            return QString::fromStdString(trame);
        }

        QString KrigingModule::currentControlPoints() const {
            return QString::fromStdString(m_currentControlPointSource);
        }

        QString KrigingModule::currentTargetPoints() const {
            return QString::fromStdString(m_currentTargetPoints);
        }

        QStringList KrigingModule::availableControlPoints() const {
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

        QStringList KrigingModule::currentListSourcePoints() const {
            QStringList list;
            list.append("Select");
            for (auto const& cur : m_controlPointsSource)
                list.append(QString::fromStdString(cur.first));
            return list;
        }

        QStringList KrigingModule::availableTargetPoints() const {
            QStringList list;
            list.append("Select");
            for (auto const& cur : Context::instance().project().target().controlPoint) {
                if (m_targetPoints.find(cur.name()) == m_targetPoints.end() 
                    && !list.contains(QString::fromStdString(cur.name()))) // to account for multiple subsets
                    list.append(QString::fromStdString(cur.name()));
            }
            return list;
        }

        ModelTableSimple* KrigingModule::controlPointsSource() const {
            model_controlPointsSource->clear();
            if (m_controlPointsSource.size() > 0)
                model_controlPointsSource->construct(m_controlPointsSource);
            return model_controlPointsSource;
        }

        ModelTableTarget* KrigingModule::targetPoints() const {
            model_targetPoints->clear();
            if (m_targetPoints.size() > 0)
                model_targetPoints->construct(m_targetPoints, m_assoSourceTargetPoints);
            return model_targetPoints;
        }

        void KrigingModule::addControlPointsSource(QString const& name) {
            InteractionControlPoint *set = Context::instance().project().model().metadata().interactionControlPoint(name.toStdString());
            if (set)
            {
                m_controlPointsSource[name.toStdString()] = set->getNbControlPt();
                setCurrentControlPointSource(name);
                emit this->controlPointsSourceChanged();
            }
        }

        void KrigingModule::addTargetPoints(QString const& name) {
            size_t n = 0;
            for (auto const& cur : Context::instance().project().target().controlPoint) {
                if (name.toStdString() == cur.name()) {
                    n = cur.value().size();
                    break;
                }
            }
            m_targetPoints[name.toStdString()] = n;
            setCurrentTargetPoints(name);
            emit this->targetPointsChanged();
        }

        void KrigingModule::removeControlPointsSource(QString const& name) {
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

        void KrigingModule::removeTargetPoints(QString const& name) {
            m_targetPoints.erase(name.toStdString());
            if (m_assoSourceTargetPoints.find(name.toStdString()) != m_assoSourceTargetPoints.end())
                m_assoSourceTargetPoints.erase(name.toStdString());
            setCurrentTargetPoints("");
            emit this->targetPointsChanged();
        }


        void KrigingModule::updateDisplay() {
            m_kriging.getDisplay()->reset();
            // source
            for (auto const& curset : m_controlPointsSource)  {
                m_kriging.getDisplay()->displayControlPointsSource(curset.first, true, false);
            }
            if (m_currentControlPointSource.size() > 0)
                m_kriging.getDisplay()->HighlightControlPointsSource(m_currentControlPointSource, false);
            // target
            piper::hbm::TargetList const& target = Context::instance().project().target();
            std::map<std::string, bool> displayed; // to avoid displayControlPointTarget being called multiple times for the same name for each subset
            for (auto const& curset : target.controlPoint) 
            {
                if (m_targetPoints.find(curset.name()) != m_targetPoints.end() && displayed.find(curset.name()) == displayed.end()) {
                    m_kriging.getDisplay()->displayControlPointsTarget(curset.name(), true, false);
                    displayed[curset.name()] = true;
                }
            }
            if (m_currentTargetPoints.size() > 0) {
                if (m_assoSourceTargetPoints.find(m_currentTargetPoints) == m_assoSourceTargetPoints.end())
                    m_kriging.getDisplay()->HighlightControlPointsTarget(m_currentTargetPoints, false);
                else
                    m_kriging.getDisplay()->HighlightControlPointsTarget(m_currentTargetPoints, false, m_assoSourceTargetPoints[m_currentTargetPoints]);
            }
            //
            //updateDisplayControlPointsSource();
            //updateDisplayTargetPoints();
            //updateDisplayCurrentControlPointsSource();
            //updateDisplayCurrentTargetPoints();
            Context::instance().display().Refresh();
        }

        void KrigingModule::setCurrentControlPointSource(QString const& name) {
            if (m_currentControlPointSource != name.toStdString()) {
                m_currentControlPointSource = name.toStdString();
                m_currentTargetPoints = "";
                updateDisplay();
                emit this->currentControlPointsSourceChanged();
                emit this->currentTargetPointsChanged();
            }
        }

        void KrigingModule::setCurrentTargetPoints(QString const& name) {
            if (m_currentTargetPoints != name.toStdString()) {
                m_currentTargetPoints = name.toStdString();
                m_currentControlPointSource = "";
                updateDisplay();
                emit this->currentTargetPointsChanged();
                emit this->currentControlPointsSourceChanged();
            }
        }

        void KrigingModule::setAssoSourceTarget(QString const& target, QString const& source){
            m_assoSourceTargetPoints[target.toStdString()] = source.toStdString();
            setUpKrigingSystem();
            updateDisplay();
            emit this->targetPointsChanged();
        }

        void KrigingModule::removeAssoSourceTarget(QString const& target) {
            if (m_assoSourceTargetPoints.find(target.toStdString()) != m_assoSourceTargetPoints.end()) {
                m_assoSourceTargetPoints.erase(target.toStdString());
                setUpKrigingSystem();
                updateDisplay();
            }
            emit this->targetPointsChanged();
        }

        void KrigingModule::setUpKrigingSystem() {
            InteractionControlPoint sources, targets;
            collectControlPoints(sources, targets);

            m_kriging.getKrigingInterface()->setControlPoints(sources, targets, 0.5, 0.5);
        }

        void KrigingModule::collectControlPoints(InteractionControlPoint& source, InteractionControlPoint& target) const {
            piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
            piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
            piper::hbm::TargetList const& targetlist = Context::instance().project().target();


            std::vector<double> &as_bones = source.getAssociationBones(); 
            std::vector<double> &as_skin = source.getAssociationSkin();
            std::vector<double> &nuggets = source.getWeight();
            VCoord &pointsS = source.getControlPt3dCont();
            VCoord &pointsT = target.getControlPt3dCont();

            std::vector<std::string> targets;
            for (auto const& cur : m_assoSourceTargetPoints) // concatenate all matched pairs of control points into one set of control points
            {
                InteractionControlPoint const* set = metadata.interactionControlPoint(cur.second);
                if (set)
                {
                    for (auto const& curset : targetlist.controlPoint)
                    {
                        if (curset.name() == cur.first) // find the matched target
                        {
                            if (curset.value().size() != set->getNbControlPt())
                                pWarning() << "The number of target points, " << curset.value().size() << ", for target " << cur.first
                                << " does not match the number of source points (" << set->getNbControlPt() << "). Target ignored.";
                            else
                            {
                                // concat coordinates
                                VCoord s;
                                set->getCoordControlPoint(fem, s);
                                pointsS.insert(pointsS.end(), s.begin(), s.end());
                                pointsT.insert(pointsT.end(), curset.value().begin(), curset.value().end());

                                // concat associations - only for source, in the end copy to target
                                std::vector<double> asBones = set->getAssociationBones();
                                if (asBones.size() != s.size())
                                    asBones.insert(asBones.begin(), s.size(), 1); // if it is not set, consider it a bone
                                as_bones.insert(as_bones.end(), asBones.begin(), asBones.end());

                                std::vector<double> asSkin = set->getAssociationSkin();
                                if (asSkin.size() != s.size())
                                    asSkin.insert(asSkin.begin(), s.size(), 0);
                                as_skin.insert(as_skin.end(), asSkin.begin(), asSkin.end());

                                // concat nuggets
                                std::vector<double> const& n = set->getWeight();
                                if (n.size() == s.size())
                                    nuggets.insert(nuggets.end(), n.begin(), n.end());
                                else if (isnan(set->getGlobalWeight()))
                                    nuggets.insert(nuggets.end(), s.size(), 
                                        Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_NUGGET_DEFAULT));
                                else
                                    nuggets.insert(nuggets.end(), s.size(), set->getGlobalWeight());
                            }
                            break;
                        }
                    }
                }
            }

            target.setAssociation(as_bones, as_skin);
            target.setWeights(nuggets);
        }
        
        void KrigingModule::setOperationSignals(bool initModuleGUI)
        {
            disconnect(&Context::instance(), &Context::operationFinished, 0, 0);
            if (initModuleGUI)
                connect(&Context::instance(), &Context::operationFinished, this, &KrigingModule::initModuleGUI);
        }

        void KrigingModule::initModuleGUI() {
            emit this->currentControlPointsSourceChanged();
            emit this->currentTargetPointsChanged();
            emit this->controlPointsSourceChanged();
            emit this->targetPointsChanged();
        }

        void KrigingModule::generateTargetPoints(QUrl  scriptpath) {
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

        void KrigingModule::doGenerateTargetPoints(std::string const& scriptpath) {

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

        void KrigingModule::exportControlPointsSource(std::string const& controlPointSource, QString const& filepath) {
            if (m_currentControlPointSource == "") {
                pCritical() << "No control points are selected: script is not applied!";
                return;
            }

            piper::hbm::HumanBodyModel& hbm = Context::instance().project().model();
            InteractionControlPoint *set = hbm.metadata().interactionControlPoint(m_currentControlPointSource);
            if (set)
            {
                QFileInfo infofile(filepath);
                QUrl urlfile = QUrl::fromLocalFile(filepath);
                QFile file(urlfile.path());
                if (infofile.exists())
                    file.remove();
                //Stream declaration to write in a csv file
                ofstream myfile;
                //create the csv input file in the piper temp folder
                myfile.open(filepath.toStdString());

                VId vid = set->getGroupNodeId();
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
                    VCoord const& vcoord = set->getControlPt3dCont();
                    int count = 1;
                    for (auto const& coord : vcoord) {
                        myfile << count << " " << coord[0] << " " << coord[1] << " " << coord[2] << std::endl;
                        count++;
                    }
                }
                myfile.close();
            }
            else
            {
                pCritical() << "Control point set \"" << m_currentControlPointSource << "\" not found.";
                m_currentControlPointSource = "";
            }
        }
    }
}
