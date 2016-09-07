#include "Kriging.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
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

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Metadata.h"
#include "hbm/Landmark.h"
#include "hbm/Helper.h"

#include <vtkProperty.h>
#include <vtkPolyData.h>
#include <vtkGlyph3DMapper.h>
#include <vtkPolyDataMapper.h>
#include <vtkIntArray.h>
#include <vtkPointData.h>


#include "anatomyDB/query.h"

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
            , visualizationOn(true)
        {
            connect(&Context::instance(), &Context::targetChanged, this, &Kriging::checkTargetPoints);
            connect(this, &Kriging::modelChanged, &Context::instance(), &Context::modelChanged);

            connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::availableControlPointsChanged);
            connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::updateDisplayControlPointsSource);
            connect(this, &Kriging::controlPointsSourceChanged, this, &Kriging::currentListSourcePointsChanged);
            connect(this, &Kriging::currentControlPointsSourceChanged, this, &Kriging::updateDisplayCurrentControlPointsSource);

            connect(this, &Kriging::targetPointsChanged, this, &Kriging::availableTargetPointsChanged);
            connect(this, &Kriging::targetPointsChanged, this, &Kriging::updateDisplayTargetPoints);
            connect(this, &Kriging::currentTargetPointsChanged, this, &Kriging::updateDisplayCurrentTargetPoints);
            
            Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES);
            //doInit();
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
        }

        //void Kriging::clear() {
        //    m_nodes.clear();
        //    if (model_controlPointsSource != nullptr) {
        //        model_controlPointsSource->clear();
        //    }
        //    if (model_targetPoints != nullptr) {
        //        model_targetPoints->clear();
        //    }
        //}

        void Kriging::InitModule() {
            InitModuleData();
            InitModuleDisplay();
            //Context::instance().setOperationSignals(false, false, false);
            //setOperationSignals(false);
            //void(*initWrapper)(piper::kriging::Kriging*, void (Kriging::*)())
            //    = &Context::wrapClassMethodCall<Kriging, void (Kriging::*)()>;
            //Context::instance().operationWatcher().setFuture(QtConcurrent::run(initWrapper, this, &Kriging::doInit));
        }


        void Kriging::InitModuleDisplay() {
            if (Context::instance().hasModel() && visualizationOn) {
                updateDisplayControlPointsSource();
                updateDisplayTargetPoints();
                updateDisplayCurrentControlPointsSource();
                updateDisplayCurrentTargetPoints();
            }
                Context::instance().display().Refresh();
        }

        void Kriging::InitModuleDisplayWithEmptyModel() {
            if (!Context::instance().hasModel() && visualizationOn) {
                Context::instance().display().Refresh();
                resetActorsControlPointsSource();
                resetActorsTargetPoints();
            }
        }

        void Kriging::InitModuleData() {
            m_previewmodels.clear();
            checkControlsourcePoints(); 
            checkTargetPoints();
            emit this->controlPointsSourceChanged();
            emit this->targetPointsChanged();

            m_currentControlPointSource = "";
            emit this->currentControlPointsSourceChanged();
            m_currentTargetPoints = "";
            emit this->currentTargetPointsChanged();
            //
            //
            //
        }

        void Kriging::checkControlsourcePoints() {
            if (!Context::instance().hasModel()) {
                m_controlPointsSource.clear();
                emit this->controlPointsSourceChanged();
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
                        pWarning() << "Control point: " << cur << " has been removed from current control points selection as it is not extist in the model!";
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
                emit this->controlPointsSourceChanged();
            }
        }

        void Kriging::checkTargetPoints() {
            if (!Context::instance().hasModel()) {
                m_targetPoints.clear();
                emit this->targetPointsChanged();
                return;
            }
            if (m_targetPoints.size() > 0) {
                std::set<std::string> keep;
                for (auto const& cur : Context::instance().project().target().controlPoint) {
                    if (m_targetPoints.find(cur.name()) != m_targetPoints.end())
                        keep.insert(cur.name());
                    else {
                        pWarning() << "Target Control point: " << cur.name() << " has been removed from current target control points selection as it is not extist in the model!";
                        if (cur.name() == m_currentTargetPoints)
                            setCurrentTargetPoints("");
                    }
                }
                for (auto const& cur : m_targetPoints) {
                    if (keep.find(cur.first) == keep.end()) {
                        m_targetPoints.erase(cur.first);
                        if (m_assoSourceTargetPoints.find(cur.first) != m_assoSourceTargetPoints.end())
                            m_assoSourceTargetPoints.erase(cur.first);
                    }
                }
                emit this->targetPointsChanged();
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
            InteractionControlPoint ctrlPt(name);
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

            //ctrlPt.move3DPointsToFEModel(hbmref.fem());
            hbmref.metadata().addInteractionControlPoint(ctrlPt);
            //hbmref.fem().updateVTKRepresentation();
            //emit Context::instance().modelChanged();

            addControlPointsSource(QString::fromStdString(name));

            size_t nb = Context::instance().project().model().metadata().interactionControlPoint(name).getNbControlPt();
            pInfo() << SUCCESS << "loaded source control points: " << name << " with " << nb << " control points.";
        }


        void Kriging::loadCtrlPtSrc(QUrl filename, QString const& name){
            if (filename.toLocalFile().toStdString().size() > 0) {
                Context::instance().setOperationSignals(false, false, false);
                setOperationSignals(false);
                void(*loadCtrlPtSrcWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const&)
                    = &Context::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const& >;

                Context::instance().operationWatcher().setFuture(QtConcurrent::run(loadCtrlPtSrcWrapper, this, &piper::kriging::Kriging::doLoadCtrlPtSrc, filename.toLocalFile().toStdString(), name.toStdString()));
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
            addtarget.setUnit(Context::instance().project().model().metadata().lengthUnit().getUnit());
            Context::instance().project().target().add(addtarget);


            addTargetPoints(QString::fromStdString(name));

            pInfo() << SUCCESS << "loaded target points: " << name << " with " << vcoord.size() << " points.";

        }

        void  Kriging::loadTargetPoint(QUrl filename, QString const& name){
            if (filename.toLocalFile().toStdString().size() > 0) {
                Context::instance().setOperationSignals(false, false, false);
                setOperationSignals(false);
                void(*loadTargetPointWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const&)
                    = &Context::wrapClassMethodCall < piper::kriging::Kriging, void(piper::kriging::Kriging::*)(std::string const&, std::string const&), std::string const&, std::string const& >;

                Context::instance().operationWatcher().setFuture(QtConcurrent::run(loadTargetPointWrapper, this, &piper::kriging::Kriging::doLoadTargetPoint, filename.toLocalFile().toStdString(), name.toStdString()));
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
                if ((*itSecondCtrlPt).second.getWeight().size() > 0){ // reset its weight if defined
                    ctrlPtWeight = &(*itSecondCtrlPt).second.getWeight();
                }
                else{ //otherwise reset first control points weight
                    ctrlPtWeight = &(*itFirstCtrlPt).second.getWeight();
                }
            }
            else{ //only one first control point defined
                ctrlPtWeight = &(*itFirstCtrlPt).second.getWeight();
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

        void Kriging::setResultinHistory(QString const& historyName) {
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            // to date, kriging breaks history as it add odes as metadata inside kriging module instead inside the upcoming metadata module
            Context::instance().addNewHistory(historyName);
            // copy new nodes coordinates in the current model in history
            if (m_nodes.size() > 0) {
                for (auto it = m_nodes.begin(); it != m_nodes.end(); ++it)
                    femodel.getNode((*it)->getId()).set((*it)->get());
            }
            std::string curmodel = Context::instance().project().model().fem().getcurrentModelId();
            pInfo() << DONE << "Model after Kriging deformation is saved in histoy as " << curmodel;
            emit modelChanged();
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
            m_controlPointsSource[name.toStdString()] = Context::instance().project().model().metadata().interactionControlPoint(name.toStdString()).getNbControlPt();
            emit this->controlPointsSourceChanged();
            setCurrentControlPointSource(name);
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
            emit this->targetPointsChanged();
            setCurrentTargetPoints(name);
        }

        void Kriging::removeControlPointsSource(QString const& name) {
            m_controlPointsSource.erase(name.toStdString());
            for (auto & cur : m_assoSourceTargetPoints) {
                if (cur.second == name.toStdString())
                    m_assoSourceTargetPoints.erase(cur.first);
                    //removeAssoSourceTarget(QString::fromStdString(cur.first));
            }
            m_currentControlPointSource = "";
            emit this->controlPointsSourceChanged();
            emit this->targetPointsChanged();
        }

        void Kriging::removeTargetPoints(QString const& name) {
            m_targetPoints.erase(name.toStdString());
            if (m_assoSourceTargetPoints.find(name.toStdString()) == m_assoSourceTargetPoints.end())
                m_assoSourceTargetPoints.erase(name.toStdString());
            //std::list<hbm::ControlPoint>& listtarget = Context::instance().project().target().controlPoint;
            //std::list<hbm::ControlPoint>::iterator iter;
            //for (iter = listtarget.begin(); iter != listtarget.end(); ++iter) {
            //    if (iter->name() == name.toStdString()) {
            //        listtarget.erase(iter);
            //        break;
            //    }
            //}
            m_currentTargetPoints = "";
            emit this->targetPointsChanged();
        }

        void Kriging::updateDisplayControlPointsSource() {
            if (visualizationOn) {
                resetActorsControlPointsSource();
                if (m_controlPointsSource.size() > 0) {
                    piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                    piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
                    //
                    for (auto const& curset : m_controlPointsSource)  {
                        std::vector<Coord> curvcoord;
                        metadata.interactionControlPoint(curset.first).getCoordControlPoint(fem, curvcoord);
                        //
                        if (curvcoord.size() > 0) {
                            int n = 0;
                            for (auto const& curcoord : curvcoord) {
                                vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curcoord[0], curcoord[1], curcoord[2], SPHERE_SIZE);
                                pointActor->SetName(curset.first + std::to_string(n));
                                drawnControlPointsSource[curset.first].push_back(pointActor);
                                Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                                Context::instance().display().SetObjectColor(pointActor->GetName(), 224.0 / 255.0, 138.0 / 255.0, 44.0 / 255.0);
                                n++;
                            }
                        }
                    }
                }
                //Context::instance().display().Refresh();
                updateDisplayCurrentControlPointsSource();
            }
        }

        void Kriging::updateDisplayCurrentControlPointsSource() {
            // reset color
            if (visualizationOn && m_controlPointsSource.size() > 0) {
                piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                for (auto const& curset : m_controlPointsSource)  {
                    for (size_t n = 0; n < drawnControlPointsSource[curset.first].size(); n++)
                        Context::instance().display().SetObjectColor(drawnControlPointsSource[curset.first].at(n)->GetName(), 224.0 / 255.0, 138.0 / 255.0, 44.0 / 255.0);
                }
                //Context::instance().display().DeselectAllActors();
                //set curretn in red
                if (m_currentControlPointSource.size() > 0) {
                    for (size_t n = 0; n < drawnControlPointsSource[m_currentControlPointSource].size(); n++) {
                        //Context::instance().display().HighlightPoints(drawnControlPointsSource[m_currentControlPointSource].at(n)->GetName(), false, false,"",10);
                        //Context::instance().display().SelectActor(drawnControlPointsSource[m_currentControlPointSource].at(n), PICK_APPENDING_STYLE::APPEND_ALL, true);
                        //Context::instance().display().SetActorPointHighlightsColor(drawnControlPointsSource[m_currentControlPointSource].at(n)->GetName(), 221.0 / 255.0, 44.0 / 255.0, 44.0 / 255.0);
                        Context::instance().display().SetObjectColor(drawnControlPointsSource[m_currentControlPointSource].at(n)->GetName(), 1, 0, 0);
                    }
                }
                //Context::instance().display().Render();
            }
            Context::instance().display().Refresh();
        }

        void Kriging::updateDisplayTargetPoints() {
            if (visualizationOn) {
                resetActorsTargetPoints();
                piper::hbm::TargetList const& target = Context::instance().project().target();
                //
                if (target.controlPoint.size() > 0) {
                    for (auto const& curset : target.controlPoint)  {
                        if (m_targetPoints.find(curset.name()) != m_targetPoints.end()) {
                            std::vector<Coord> const& curvcoord = curset.value();
                            //
                            if (curvcoord.size() > 0) {
                                int n = 0;
                                for (auto const& curcoord : curvcoord) {
                                    vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curcoord[0], curcoord[1], curcoord[2], SPHERE_SIZE);
                                    pointActor->SetName(curset.name() + std::to_string(n));
                                    drawnTargetPoints[curset.name()].push_back(pointActor);
                                    Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                                    Context::instance().display().SetObjectColor(pointActor->GetName(), 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                                    n++;
                                }
                            }

                        }
                    }
                }
                //Context::instance().display().Refresh();
            }
            updateDisplayCurrentTargetPoints();
        }

        void Kriging::updateDisplayCurrentTargetPoints() {
            // reset color
            if (visualizationOn && m_targetPoints.size() > 0) {
                resetActorsAssoSourceTarget();
                for (auto const& curset : m_targetPoints)  {
                    for (size_t n = 0; n < drawnTargetPoints[curset.first].size(); n++)
                        Context::instance().display().SetObjectColor(drawnTargetPoints[curset.first].at(n)->GetName(), 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                }
                //Context::instance().display().DeselectAllActors();
                //set curretn in red
                if (m_currentTargetPoints.size() > 0) {
                    for (size_t n = 0; n < drawnTargetPoints[m_currentTargetPoints].size(); n++) {
                        //Context::instance().display().HighlightPoints(drawnControlPointsSource[m_currentTargetPoints].at(n)->GetName(), false, false);
                        //Context::instance().display().SetActorPointHighlightsColor(drawnTargetPoints[m_currentTargetPoints].at(n)->GetName(), 28.0 / 255.0, 114.0 / 255.0, 238.0 / 255.0);
                        //Context::instance().display().SelectActor(drawnTargetPoints[m_currentTargetPoints].at(n), PICK_APPENDING_STYLE::APPEND_ALL, true);
                        Context::instance().display().SetObjectColor(drawnTargetPoints[m_currentTargetPoints].at(n)->GetName(), 1, 0, 0);
                    }
                    //Context::instance().display().SetObjectColor(drawnTargetPoints[m_currentTargetPoints].at(n)->GetName(), 1, 0, 0);

                    //Context::instance().display().Render();
                    if (m_assoSourceTargetPoints.find(m_currentTargetPoints) != m_assoSourceTargetPoints.end()) {
                        std::string assosource = m_assoSourceTargetPoints[m_currentTargetPoints];
                        for (size_t n = 0; n < drawnTargetPoints[m_currentTargetPoints].size(); n++) {
                            double* centertarget = drawnTargetPoints[m_currentTargetPoints].at(n)->GetMapper()->GetInput()->GetCenter();
                            double* centersource = drawnControlPointsSource[assosource].at(n)->GetMapper()->GetInput()->GetCenter();
                            vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                            points->InsertNextPoint(centertarget);
                            points->InsertNextPoint(centersource);
                            auto actor = drawer.polyLine(points);
                            actor->SetName("Asso_" + m_currentTargetPoints + std::to_string(n));
                            drawnAssoSourceTarget["Asso_" + m_currentTargetPoints].push_back(actor);
                            Context::instance().display().AddActor(actor, actor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                            Context::instance().display().SetObjectColor(actor->GetName(), 255.0 / 255.0, 255.0 / 255.0, 0.0 / 255.0);
                        }
                    }
                }
            }
            Context::instance().display().Refresh();
        }

        void Kriging::setCurrentControlPointSource(QString const& name) {
            m_currentControlPointSource = name.toStdString();
            emit this->currentControlPointsSourceChanged();
        }

        void Kriging::setCurrentTargetPoints(QString const& name) {
            m_currentTargetPoints = name.toStdString();
            emit this->currentTargetPointsChanged();
        }

        void Kriging::resetActorsControlPointsSource() {
            if (drawnControlPointsSource.size() > 0) {
                for (auto const& cur : drawnControlPointsSource) {
                    int n = 0;
                    for (auto const& curcur : cur.second) {
                        Context::instance().display().RemoveActor(cur.first + std::to_string(n));
                        n++;
                    }
                }
                drawnControlPointsSource.clear();
            }
        }

        void Kriging::resetActorsTargetPoints() {
            if (drawnTargetPoints.size() > 0) {
                for (auto const& cur : drawnTargetPoints) {
                    int n = 0;
                    for (auto const& curcur : cur.second) {
                        Context::instance().display().RemoveActor(cur.first + std::to_string(n));
                        n++;
                    }
                }
                drawnTargetPoints.clear();
            }
        }

        void Kriging::resetActorsAssoSourceTarget() {
            if (drawnAssoSourceTarget.size() > 0) {
                for (auto const& cur : drawnAssoSourceTarget) {
                    int n = 0;
                    for (auto const& curcur : cur.second) {
                        Context::instance().display().RemoveActor(cur.first + std::to_string(n));
                        n++;
                    }
                }
                drawnAssoSourceTarget.clear();
            }
        }

        void Kriging::setOperationSignals(bool model) {
            disconnect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &Kriging::modelChanged);
            if (model)
                // need to emit modelChanged
                connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &Kriging::modelChanged);
        }

        bool Kriging::optionVisualizationOn() const {
            return visualizationOn;
        }

        void Kriging::setOptionVisualizationOn(const QVariant &value) {
            visualizationOn = value.toBool();
            // changing to the visualization panel causes a new framebuffer to be created -> new camera -> need to reset
            // would be nice if we instead kept the same framebuffer and just toggled it visible / invisible instead
            InitModuleDisplay();
            emit optionVisualizationOnChanged();
        }

        void Kriging::setAssoSourceTarget(QString const& target, QString const& source){
            m_assoSourceTargetPoints[target.toStdString()] = source.toStdString();
            emit this->targetPointsChanged();
        }

        void Kriging::removeAssoSourceTarget(QString const& target) {
            if (m_assoSourceTargetPoints.find(target.toStdString()) != m_assoSourceTargetPoints.end())
                m_assoSourceTargetPoints.erase(target.toStdString());
            emit this->targetPointsChanged();
        }

        void Kriging::generatePreview() {
            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(false);
            void(*generatePreviewWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)())
                = &Context::wrapClassMethodCall <piper::kriging::Kriging, void (piper::kriging::Kriging::*)()>;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(generatePreviewWrapper, this, &piper::kriging::Kriging::doGeneratePreview));
        }

        void Kriging::doGeneratePreview() {
            pInfo() << START << "generation of the preview.";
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
                VId curskinnodeids;
                Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem(), curskinnodeids);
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
            m_kriging.setControlPoints(coord_source, coord_target);
            m_kriging.compute();
            nodes_after = nodes_before;
            m_kriging.applyDeformation(nodes_before, &nodes_after);
            // update m_previewmodels
            for (auto & cur : m_previewmodels) {
                vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(cur.second->GetPointData()->GetArray("nid"));
                bool isMeshDefIndex = femodel.getMeshDefType() == MeshDefType::INDEX;
                double coord[3];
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
                std::string cursource = cur.second;
                targets.push_back(cur.first);
                // get source coord
                std::vector<Coord> curvcoord;
                metadata.interactionControlPoint(cursource).getCoordControlPoint(fem, curvcoord);
                sourcecoord.insert(sourcecoord.end(), curvcoord.begin(), curvcoord.end());
            }
            if (target.controlPoint.size() > 0) {
                for (auto const& curset : target.controlPoint)  {
                    if (std::find(targets.begin(), targets.end(), curset.name()) != targets.end()) {
                        std::vector<Coord> const& curvcoord = curset.value();
                        targetcoord.insert(targetcoord.end(), curvcoord.begin(), curvcoord.end());
                    }
                }
            }
        }


        void Kriging::krige() {
            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(false);
            void(*krigeWrapper)(piper::kriging::Kriging*, void (piper::kriging::Kriging::*)())
                = &Context::wrapClassMethodCall < piper::kriging::Kriging, void (piper::kriging::Kriging::*)() > ;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(krigeWrapper, this, &piper::kriging::Kriging::doKrige));
        }


        void Kriging::doKrige() {
            pInfo() << START << "Applying kriging to the model.";

            if (Context::instance().project().model().empty()){
                pInfo() << ERRORMSG << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
                pCritical() << QStringLiteral("while trying to apply kriging deformation : no model.");
            }
            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont  & ctrlPtCont = hbmref.metadata().interactionControlPoints();

            InteractionControlPoint  * ctrlPtSrc;
            InteractionControlPoint  * ctrlPtTarget;
            std::vector<double> * ctrlPtWeight = nullptr;
            auto itFirstCtrlPt = ctrlPtCont.begin();
            auto itSecondCtrlPt = ctrlPtCont.begin();
            if (ctrlPtCont.size() > 1)
                ++itSecondCtrlPt;
            else
                itSecondCtrlPt = ctrlPtCont.end();

            if (hbmref.fem().getNbNode() == 0 || itFirstCtrlPt == ctrlPtCont.end() || itSecondCtrlPt == ctrlPtCont.end()
                || (*itFirstCtrlPt).second.getNbControlPt() == 0 || (*itFirstCtrlPt).second.getNbControlPt() != (*itSecondCtrlPt).second.getNbControlPt()){
                pInfo() << FAILEDMSG << "The model provided does not contain either nodes or ControlPoints, or the number of source and target controlpoints do not match.";
                pCritical() << QStringLiteral("while trying to apply kriging deformation : no control points.");
            }

            if ((*itFirstCtrlPt).second.getControlPointRole() == InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE && (*itSecondCtrlPt).second.getControlPointRole() == InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET){
                ctrlPtSrc = &(*itFirstCtrlPt).second;
                ctrlPtTarget = &(*itSecondCtrlPt).second;
            }
            else if ((*itFirstCtrlPt).second.getControlPointRole() == InteractionControlPoint::ControlPointRole::CONTROLPOINT_TARGET && (*itSecondCtrlPt).second.getControlPointRole() == InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE){
                ctrlPtSrc = &(*itSecondCtrlPt).second;
                ctrlPtTarget = &(*itFirstCtrlPt).second;
            }
            else{
                pInfo() << FAILEDMSG << "The model provided does not properly specify source and target controlpoints sets.";
                pCritical() << QStringLiteral("while trying to apply kriging deformation : no control points.");
            }

            pInfo() << SUCCESS << "Loaded model and control points.";

            if (ctrlPtSrc->getWeight().size() > 0 || ctrlPtTarget->getWeight().size() > 0){
                if (ctrlPtTarget->getWeight().size() == 0)
                    ctrlPtWeight = &ctrlPtSrc->getWeight();
                else if (ctrlPtSrc->getWeight().size() == 0)
                    ctrlPtWeight = &ctrlPtTarget->getWeight();
                else {
                    ctrlPtWeight = nullptr;
                    pInfo() << FAILEDMSG << "Ignoring weights because both source and target control points are defining weights. Please define only one set of weights.";
                }
            }

            if (ctrlPtWeight != nullptr)
                if (ctrlPtWeight->size() != ctrlPtSrc->getNbControlPt() && ctrlPtWeight->size() != ctrlPtSrc->getGroupNodeId().size())
                {
                    ctrlPtWeight = nullptr;
                    pInfo() << FAILEDMSG << "Ignoring weights because size mismatch with control points.";
                }

            try{
                KrigingPiperInterface kriging;
                pInfo() << INFO << "Preparing system matrices for " << ctrlPtSrc->getNbControlPt() << " controlpoints";
                if (ctrlPtWeight != nullptr){
                    pInfo() << " and " << ctrlPtWeight->size() << " weights.";
                    if (ctrlPtSrc->getControlPt3dCont().size() > 0 && ctrlPtTarget->getControlPt3dCont().size() > 0)
                        kriging.setControlPoints(ctrlPtSrc->getControlPt3dCont(), ctrlPtTarget->getControlPt3dCont(), *ctrlPtWeight);
                    else if (ctrlPtSrc->getGroupNodeId().size() > 0 && ctrlPtTarget->getGroupNodeId().size() > 0)
                        kriging.setControlPoints(piper::Context::instance().project().model().fem(), ctrlPtSrc->getGroupNodeId(), ctrlPtTarget->getGroupNodeId(), *ctrlPtWeight);
                }
                else{
                    pInfo() << ".";
                    if (ctrlPtSrc->getControlPt3dCont().size() > 0 && ctrlPtTarget->getControlPt3dCont().size() > 0)
                        kriging.setControlPoints(ctrlPtSrc->getControlPt3dCont(), ctrlPtTarget->getControlPt3dCont());
                    else if (ctrlPtSrc->getGroupNodeId().size() > 0 && ctrlPtTarget->getGroupNodeId().size() > 0)
                        kriging.setControlPoints(piper::Context::instance().project().model().fem(), ctrlPtSrc->getGroupNodeId(), ctrlPtTarget->getGroupNodeId());

                }
                pInfo() << SUCCESS << "Prepared system matrices.";
                kriging.compute();
                pInfo() << SUCCESS << "Computed Kriging sytem.";
                pInfo() << INFO << "Applying deformation to " << hbmref.fem().getNodes().size() << " nodes.";
                kriging.clearSystemMatrix();
                // copy fem nodes
                m_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
                kriging.applyDeformation(hbmref.fem().getNodes(), &m_nodes);
                pInfo() << SUCCESS << "Applied deformation to " << hbmref.fem().getNodes().size() << " nodes.";
                pInfo() << DONE << QStringLiteral("Applied Kriging deformation to the model.");
            }
            catch (std::exception e){
                pInfo() << FAILEDMSG << e.what();
                pCritical() << QStringLiteral("Error while applying kriging deformation to the model.");
            }




            
            pInfo() << DONE;
        }


    }
}
