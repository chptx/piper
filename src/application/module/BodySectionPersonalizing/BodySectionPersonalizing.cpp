#include "BodySectionPersonalizing.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <vtkMath.h>

#include <utility>
#include <functional>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"


#include "hbm/Metadata.h"
#include "hbm/Landmark.h"
#include "hbm/Helper.h"

#include "anatomyDB/query.h"

#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkTransform.h>
#include <vtkRenderer.h>
#include <vtkRendererCollection.h>
#include <vtkProperty.h>
#include <vtkSphereSource.h>
#include <vtkPointData.h>



namespace piper {
    using namespace hbm;

    namespace BodySectionPersonalizing {

        vtkSmartPointer<vtkActor> Draw_point(vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw, double x, double y, double z, double radius, float r, float g, float b) {
			// Create a sphere
			vtkSmartPointer<vtkSphereSource> sphereSource = vtkSmartPointer<vtkSphereSource>::New();
			sphereSource->SetCenter(x, y, z);
			sphereSource->SetRadius(radius);

			vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
			mapper->SetInputConnection(sphereSource->GetOutputPort());

			vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
			actor->SetMapper(mapper);

            actor->GetProperty()->SetDiffuseColor(r, g, b);

			// Setup render window, renderer, and interactor
			rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);

			rw->Render();

			return actor;
		}




		moduleDisplay::moduleDisplay(std::string displayNameInQML)
			: VtkDisplay(displayNameInQML)
			, sectionframe(nullptr)
		{}

		moduleDisplay::~moduleDisplay() {}


		void moduleDisplay::loadContextData() {
            VtkDisplay::loadContextData();

			//this->createActorsEnvEntitybasedContextHBM();
			//
			sectionframe = vtkSmartPointer<vtkAxesActor>::New();
			vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
			transform->Translate(1.0, 0.0, 0.0);
			sectionframe->SetUserTransform(transform);
			// axis label		
			sectionframe->SetXAxisLabelText("");
			sectionframe->SetYAxisLabelText("");
			sectionframe->SetZAxisLabelText("");

			sectionframe->GetXAxisTipProperty()->SetOpacity(1);
			sectionframe->GetYAxisTipProperty()->SetOpacity(1);
			sectionframe->GetZAxisTipProperty()->SetOpacity(1);

			double v[3] = { 50, 50, 50 };
			sectionframe->SetTotalLength(v);
		}

		void moduleDisplay::addActorToScene(vtkAxesActor *actor, std::string name) {
            if (actors[name]) {
                rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
            }
            rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
            rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
		}

		void moduleDisplay::deleteActor(std::string name) {
			if (actors[name]) {
				rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
				actors.erase(name);
                actorModes.erase(name);
				rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
			}
		}

		ModelTable::ModelTable(std::vector<std::string>& listnames, QObject *parent) : QAbstractListModel(parent) {
			construct(listnames);
		}

		int ModelTable::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return 1;
		}

		int ModelTable::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}

		QVariant ModelTable::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameRole: return items[index.row()]->m_name;
			}
		}

		QHash<int, QByteArray> ModelTable::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameRole] = "NameRole";

			return roles;
		}

		bool ModelTable::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameRole: items[index.row()]->m_name = value.toString(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

		void ModelTable::construct(const std::vector<std::string>& listnames) {
			items.clear();
			this->beginResetModel();
			for (auto it = listnames.begin(); it != listnames.end(); ++it)
				items.append(new ModeItem(QString::fromStdString(*it)));
			this->endResetModel();
		}

		Qt::ItemFlags ModelTable::flags(const QModelIndex &index) const {
			Qt::ItemFlags flags = QAbstractItemModel::flags(index);
			if (index.column() > 0)
				flags |= Qt::ItemIsEditable;
			return flags;
		}

		void ModelTable::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}

 
        ModelcomboItem::ModelcomboItem(QString name, BodyDimensionType type)
            : m_name(name)
            , m_type(QString::fromStdString(BodyDimensionType_str[(unsigned int)type]))
        {}
        
        int ModelTableCombo::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return noOfColumns;
        }

        int ModelTableCombo::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant ModelTableCombo::data(const QModelIndex &index, int role) const {
            switch (role) {
            case NameRole: return items[index.row()]->m_name;
            case TypeRole: return items[index.row()]->m_type;
            }
        }

        QHash<int, QByteArray> ModelTableCombo::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[NameRole] = "NameRole";
            roles[TypeRole] = "TypeRole";
            return roles;
        }

        bool ModelTableCombo::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case NameRole: items[index.row()]->m_name = value.toString(); break;
            case TypeRole: items[index.row()]->m_type = value.toString(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        void ModelTableCombo::construct(const std::vector<std::pair<std::string, BodyDimensionType>>& listnames) {
            items.clear();
            this->beginResetModel();
            for (auto it = listnames.begin(); it != listnames.end(); ++it)
                items.append(new ModelcomboItem(QString::fromStdString(it->first), it->second));
            this->endResetModel();
        }

        Qt::ItemFlags ModelTableCombo::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void ModelTableCombo::clear() {
            items.clear();
            this->beginResetModel();
            this->endResetModel();
        }

		void ListModel::init(const std::vector<std::string>& values) {
			m_data.clear();
			//m_data.append("Add");
			for (auto const& cur : values)
				m_data.append(QString::fromStdString(cur));
			emit dataChanged();
		}

		int ListModel::getindex(QString const& value) {
			if (m_data.contains(value)) {
				return m_data.indexOf(value);
			}
			else return 0;
		}

		ModelPersoSourceTargetItem::ModelPersoSourceTargetItem(std::string const& dimName, BodyDimensionType const& dimType, std::string const& sectionName, double value)
			: m_nameDimension(QString::fromStdString(dimName))
			, m_typeDimension(QString::fromStdString(BodyDimensionType_str[(unsigned int)dimType]))
			, m_nameSection(QString::fromStdString(sectionName))
			, m_valueSource(value)
            , m_valueTarget(value)
		{}

        ModelPersoSourceTargetItem::ModelPersoSourceTargetItem(std::string const& dimName, BodyDimensionType const& dimType, std::string const& sectionName, double value, double valuetarget)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_typeDimension(QString::fromStdString(BodyDimensionType_str[(unsigned int)dimType]))
            , m_nameSection(QString::fromStdString(sectionName))
            , m_valueSource(value)
            , m_valueTarget(valuetarget)
        {}
        
        int PersoSourceTargetTable::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return noOfColumns;
		}

		int PersoSourceTargetTable::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}

		QVariant PersoSourceTargetTable::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameDimRole: return items[index.row()]->m_nameDimension;
			case TypeDimRole: return items[index.row()]->m_typeDimension;
            case NameSectionRole: return items[index.row()]->m_nameSection;
            case ValueSourceRole: return items[index.row()]->m_valueSource;
            case ValueTargetRole: return items[index.row()]->m_valueTarget;
			}
		}

		QHash<int, QByteArray> PersoSourceTargetTable::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameDimRole] = "NameDimRole";
			roles[TypeDimRole] = "TypeDimRole";
			roles[NameSectionRole] = "NameSectionRole";
            roles[ValueSourceRole] = "ValueSourceRole";
            roles[ValueTargetRole] = "ValueTargetRole";
			return roles;
		}

		bool PersoSourceTargetTable::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameDimRole: items[index.row()]->m_nameDimension = value.toString(); break;
			case TypeDimRole: items[index.row()]->m_typeDimension = value.toString(); break;
			case NameSectionRole: items[index.row()]->m_nameSection = value.toString(); break;
            case ValueSourceRole: items[index.row()]->m_valueSource = value.toDouble(); break;
            case ValueTargetRole: items[index.row()]->m_valueTarget = value.toDouble(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

        bool PersoSourceTargetTable::setData(int row, int column, const QVariant value)
        {
            bool spy = false;
            int role = Qt::UserRole + 1 + column;
            if (setData(index(row, 0), value, role)) {
                spy = true;
                QString curDimension = items.at(row)->m_nameDimension;
                for (int n = 0; n < items.size(); n++) {
                    if (items.at(n)->m_nameDimension == curDimension && n != row)
                        spy = setData(index(n, 0), value, role);
                    if (!spy) return spy;
                }
            }
            return spy;
        }


		void PersoSourceTargetTable::construct(BodySectionPersonalizer const& personalizer) {
			items.clear();
			this->beginResetModel();
			std::vector<std::pair<std::string, BodyDimensionType>> vbodydim = personalizer.getListBodySectionDimension();
			for (auto const& dim : vbodydim) {
				std::vector<std::string> const& listbodysection = personalizer.getAssociatedBodySection(dim.first);
				for (auto const& section : listbodysection) {
					double value = personalizer.getBodySectionValue(section, dim.second);
                    value = round(value * 100) / 100;
                    if (personalizer.getBodySectionTarget(section).getValue() != -1) {
                        ModelPersoSourceTargetItem* tmp = new ModelPersoSourceTargetItem(dim.first, dim.second, section, value, personalizer.getBodySectionTarget(section).getValue());
                        items.append(tmp);
                    }
                    else {
                        ModelPersoSourceTargetItem* tmp = new ModelPersoSourceTargetItem(dim.first, dim.second, section, value, value);
                        items.append(tmp);
                    }					
				}
			}
			this->endResetModel();
		}

		Qt::ItemFlags PersoSourceTargetTable::flags(const QModelIndex &index) const {
			Qt::ItemFlags flags = QAbstractItemModel::flags(index);
			if (index.column() > 0)
				flags |= Qt::ItemIsEditable;
			return flags;
		}

		void PersoSourceTargetTable::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}



		BodySectionPersonalizing::BodySectionPersonalizing()
			: display("myDisplayWindow")
            , myBodySectionpersonalizer(Context::instance().project().bodysectionpersonalizer())
			, m_hbmlandmarks(new ListModel())
			, m_hbmskinentities(new ListModel())
			, m_hbmframeentities(new ListModel())
			, m_modelBodysection(new ModelTable())
			, m_listBodysection(new ListModel())
			, m_lislandmarkprox(new ModelTable())
            , m_lislandmarkdist(new ModelTable())
            , m_skinregion(new ModelTable())
			, m_modelBodydim(new ModelTableCombo())
			, m_modelBodysectiondim(new ModelTable())
			, m_sourcetarget(new PersoSourceTargetTable())
            , m_setcurrent(false)
			, m_currentBodysection("")
			, m_currentBodydim("")
            , m_showtarget(false)
            , m_showtargetcontrolpoint(false)
        {

			//signals related to hbm/model status
			connect(&Context::instance(), &Context::modelChanged, this, &BodySectionPersonalizing::doInit);
            connect(this, &BodySectionPersonalizing::modelChanged, &Context::instance(), &Context::modelChanged);
			connect(this->m_hbmlandmarks, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmlandmarksChanged);
			connect(this->m_hbmskinentities, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmskinentitiesChanged);
			connect(this->m_hbmframeentities, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmframeentitiesChanged);
			// connect initialiazers
			//connect(this, &BodySectionPersonalizing::personalizerInitRequired, this, &BodySectionPersonalizing::doInitpersonalizer);
			
			//coonect to display
			connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::updateBodysectionDisplay);
			//connect(this, &BodySectionPersonalizing::bodysectionChanged, this, &BodySectionPersonalizing::modelBodysectionChanged);
			connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::updateListBodysection);
            connect(this, &BodySectionPersonalizing::modelBodydimChanged, this, &BodySectionPersonalizing::updateListBodysection);



            // connection signal to update GUI
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::updateCurrentBodysection);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionMinMaxWidthChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionMinMaxDepthChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionAngularPositionChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::skinRegionChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::refFrameChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::anglerotationaxeChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::angletiltChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::lislandmarkproxChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::lislandmarkdistChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionCenterChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::positionChanged);

			connect(this, &BodySectionPersonalizing::currentBodydimChanged, this, &BodySectionPersonalizing::updateCurrentBodydimDisplay);
			connect(this, &BodySectionPersonalizing::currentBodydimChanged, this, &BodySectionPersonalizing::modelBodysectiondimChanged);
            connect(this, &BodySectionPersonalizing::currentBodydimChanged, this, &BodySectionPersonalizing::listBodysectionChanged);



			// launch init
			//init();
		}

        BodySectionPersonalizing::~BodySectionPersonalizing() {
			if (m_hbmlandmarks != nullptr) {
				m_hbmlandmarks->clear();
				delete m_hbmlandmarks;
            }
			if (m_hbmskinentities != nullptr) {
				m_hbmskinentities->clear();
				delete m_hbmskinentities;
			}
			if (m_hbmframeentities != nullptr) {
				m_hbmframeentities->clear();
				delete m_hbmframeentities;
			}
			if (m_listBodysection != nullptr) {
				m_listBodysection->clear();
				delete m_listBodysection;
			}
			if (m_modelBodysection != nullptr) {
				m_modelBodysection->clear();
				delete m_modelBodysection;
			}
		}



		QStringList BodySectionPersonalizing::hbmlandmarks() const {
			return m_hbmlandmarks->data();
		}

		QStringList BodySectionPersonalizing::hbmskinentities() const {
			return m_hbmskinentities->data();
		}

		QStringList BodySectionPersonalizing::hbmframeentities() const {
			return m_hbmframeentities->data();
		}


        void BodySectionPersonalizing::init() {
            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(false, false);
            void(*initWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)())
                = &Context::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)()>;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(initWrapper, this, &BodySectionPersonalizing::doInit));
        }


        void BodySectionPersonalizing::doInit() {
            pInfo() << INFO <<  "Initialisation of body section module.";
            //myBodySectionpersonalizer.clear();
            //myBodySectionpersonalizer = Context::instance().project().bodysectionpersonalizer();
            // init list hbm landmarks
			hbm::Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
			std::vector<std::string> listlandmarks;
			listlandmarks.push_back("Add");
			if (landmarks.size() > 0) {
				for (auto const& cur : landmarks)
					listlandmarks.push_back(cur.first);
			}
			m_hbmlandmarks->init(listlandmarks);
			// init skin entities from hbm
			std::vector<std::string> listskins;
            listskins.push_back("Add");
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			if (entities.size() > 0) {
				for (auto const& cur : entities) {
					if (cur.first.substr(0, 4) == "Skin")
						listskins.push_back(cur.first);
				}
			}
			m_hbmskinentities->init(listskins);
			// init bone frame entites
			std::vector<std::string> listbones;
			listbones.push_back("global");
			anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
			std::list<std::string> list = ff.registeredFrameList();
			listbones.insert(listbones.end(), list.begin(), list.end());
			m_hbmframeentities->init(listbones);
			//
            initDisplay();
            //
            doInitpersonalizer();
        }

        void BodySectionPersonalizing::initDisplay() {
            display.initialize();
            display.loadContextData();
            display.refresh();
        }
        
        void BodySectionPersonalizing::initpersonalizer() {
            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(false, false);
            void(*initpersonalizerWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)())
                = &Context::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)()>;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(initpersonalizerWrapper, this, &BodySectionPersonalizing::doInitpersonalizer));

        }
        void BodySectionPersonalizing::doInitpersonalizer() {
            pInfo() << INFO << "Initialisation of body section personalizer.";
            myBodySectionpersonalizer.setModel(&Context::instance().project().model());
            myBodySectionpersonalizer.check();
            std::vector<std::string> listing = myBodySectionpersonalizer.getListBodySection();
            m_modelBodysection->construct(listing);
            emit this->modelBodysectionChanged();
            m_modelBodydim->clear();
            m_modelBodydim->construct(myBodySectionpersonalizer.getListBodySectionDimension());
            emit this->modelBodydimChanged();
            if (listing.size() > 0) {
                myBodySectionpersonalizer.initTargets();
            }
            m_currentBodysection = "";
            //emit currentBodysectionChanged();
            m_currentBodysection = "";
            //emit currentBodydimChanged();
            updateBodysectionDisplay();
		}

		void BodySectionPersonalizing::updateModelBodysection() {
			m_modelBodysection->clear();
			m_modelBodysection->construct(myBodySectionpersonalizer.getListBodySection());
			emit this->modelBodysectionChanged();
		}

		void BodySectionPersonalizing::updateModelBodydim() {
			m_modelBodydim->clear();
            m_modelBodydim->construct(myBodySectionpersonalizer.getListBodySectionDimension());
			emit this->modelBodydimChanged();
		}

		void BodySectionPersonalizing::updateListBodysection() {
			m_listBodysection->clear();
			std::vector<std::string> vlist;
			vlist.push_back("Add");
			std::vector<std::string> vbodysection = myBodySectionpersonalizer.getListBodySection();
			vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
			m_listBodysection->init(vlist);
            std::vector<std::pair<std::string, BodyDimensionType>> list = myBodySectionpersonalizer.getListBodySectionDimension();
            if (list.size() > 0) {
                for (auto const& cur : list) {
                    std::vector<std::string> const& listsection = myBodySectionpersonalizer.getBodyDimension(cur.first).getSectionNames();
                    if (listsection.size() > 0) {
                        for (auto const& cursection : listsection) {
                            m_listBodysection->remove(QString::fromStdString(cursection));
                        }
                    }
                }                    
            }
			emit this->listBodysectionChanged();
		}


        void BodySectionPersonalizing::updateBodysectionDisplay() {
            // remove module actor:
            deleteModuleActors();
            display.refresh();
            // display of VTK to generate contour of intersections for source contour
            std::vector<std::string> listBodysections = myBodySectionpersonalizer.getListBodySection();
            if (listBodysections.size() > 0) {
                for (auto const& cur : listBodysections) {
                    vtkSmartPointer<vtkCutter>& cutter = myBodySectionpersonalizer.getBodySection(cur).getBodySectionCutters();
                    if (myBodySectionpersonalizer.getBodySection(cur).getContourCoord().cols() > 0) {
                        display.AddVtkPointSet(cutter->GetOutput(), "cutter_" + cur);
                        moduleActors[cur].push_back("cutter_" + cur);
                    }
                }
            }
            // display of targets
            if (m_showtarget) {
                std::vector<std::string> listtarget = myBodySectionpersonalizer.getListTargets();
                if (listtarget.size() > 0) {
                    for (auto const& cur : listtarget) {
                        if (myBodySectionpersonalizer.getBodySectionTarget(cur).getValue() != -1) {
                            Eigen::Matrix3Xd const& curcontour = myBodySectionpersonalizer.getBodySectionTarget(cur).getContour();
                            if (curcontour.cols() > 0) {
                                vtkSmartPointer<vtkPolyData> vtkcontour = vtkSmartPointer<vtkPolyData>::New();
                                vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                                vtkcontour->Allocate();
                                vtkcontour->SetPoints(points);
                                vtkcontour->GetPoints()->SetNumberOfPoints(curcontour.cols());
                                vtkIdType list[2];
                                for (size_t n = 0; n < curcontour.cols(); ++n) {
                                    vtkcontour->GetPoints()->SetPoint(n, curcontour.col(n)[0], curcontour.col(n)[1], curcontour.col(n)[2]);
                                }
                                // insert elements 1D
                                for (auto n = 0; n < curcontour.cols() - 1; ++n) {
                                    list[0] = n; list[1] = n + 1;
                                    vtkcontour->InsertNextCell(VTK_LINE, 2, list);
                                }
                                list[0] = curcontour.cols() - 1; list[1] = 0;
                                vtkcontour->InsertNextCell(VTK_LINE, 2, list);

                                display.AddVtkPointSet(vtkcontour, "target_" + cur);
                                moduleActors[cur].push_back("target_" + cur);
                                display.SetObjectColor("target_" + cur, 0, 0, 1);
                            }
                        }
                    }
                }
            }
            display.refresh();


            if (m_showtargetcontrolpoint) {
                std::vector<std::string> listtarget = myBodySectionpersonalizer.getListTargets();
                for (auto const& cur : listtarget) {
                    if (myBodySectionpersonalizer.getBodySectionTarget(cur).getValue() != -1) {
                        // display control points
                        std::vector<hbm::Coord> const& points = myBodySectionpersonalizer.getBodySectionTarget(cur).getControlPoints();
                        if (points.size() > 0) {
                            for (auto const& cur : points)
                                Draw_point(display.getRender(), cur[0], cur[1], cur[2], 5);
                        }
                    }
                }
            }

            // update current bodysection display
            updateCurrentBodysectionDisplay();
        }

        void BodySectionPersonalizing::deleteModuleActors() {
            for (auto & cur : moduleActors) {
                for (auto it = cur.second.begin(); it != cur.second.end(); ++it)
					display.deleteActor( *it);
			}	
			moduleActors.clear();
		}

		void BodySectionPersonalizing::updateCurrentBodysectionDisplay() {			
			//display.refresh();
			// display section frame
			if (m_currentBodysection.size() > 0) {
                if (moduleActors.find(m_currentBodysection) != moduleActors.end()) {
                    if (moduleActors[m_currentBodysection].size() > 0) {
                        for (auto const& cur : moduleActors[m_currentBodysection]) {
                            display.SetObjectColor(cur, 1, 0, 0);
                        }
                    }
                }
				// display section frame
				BodySection& current = myBodySectionpersonalizer.getBodySection(m_currentBodysection);
				vtkSmartPointer<vtkTransform> transformSection = vtkSmartPointer<vtkTransform>::New();
				double const* tmp = current.getMatrix();
				double tmp_transpose[16];
				for (int i = 0; i < 4; ++i) {
					for (int j = 0; j < 4; ++j) {
						double value = tmp[i + j * 4];
						tmp_transpose[j + i * 4] = value;
					}
				}
                transformSection->SetMatrix(tmp_transpose);
                display.sectionframe->SetUserTransform(transformSection);
                display.addActorToScene(display.sectionframe, "bodysectionframe");
                // display control points
				std::vector<hbm::Coord> const& points = current.getControlPoints();
                if (points.size() > 0) {
                    for (auto const& cur : points)
                        Draw_point(display.getRender(), cur[0], cur[1], cur[2], 5);
                }
				// display prox/Dist landmarks
                std::vector<std::string> proxL, distL;
				proxL = current.getProxLandmarks();
				distL = current.getDistLandmarks();
				if (proxL.size() > 0) {
					Eigen::Matrix3Xd proxcoord = current.getProxLandmarksCoord();
					for (int n = 0; n < proxcoord.cols(); ++n)
						Draw_point(display.getRender(), proxcoord.col(n)[0], proxcoord.col(n)[1], proxcoord.col(n)[2], 5);
				}
				if (distL.size() > 0) {
					Eigen::Matrix3Xd distcoord = current.getDistLandmarksCoord();
					for (int n = 0; n < distcoord.cols(); ++n)
						Draw_point(display.getRender(), distcoord.col(n)[0], distcoord.col(n)[1], distcoord.col(n)[2], 5);
				}
			}
		}

		void BodySectionPersonalizing::updateCurrentBodydimDisplay() {
			updateBodysectionDisplay();
			// get list of associated bodysections
			if (m_currentBodydim.size()>0) {
				std::vector<std::string> const& listbodysections = myBodySectionpersonalizer.getBodyDimension(m_currentBodydim).getSectionNames();
				for (auto const& cur : listbodysections) {
					for (auto const& cursection : moduleActors[cur])
						display.SetObjectColor(cursection, 1, 0, 0);
				}
			}
		}


		void BodySectionPersonalizing::updateCurrentBodysection() {
			if (!m_setcurrent) {
                // update source contour and target contour if defined
                myBodySectionpersonalizer.computeBodySection(m_currentBodysection);
                // update source control points and target control poinits if defined
                myBodySectionpersonalizer.computeControlPoints(m_currentBodysection);
			}
            updateBodysectionDisplay();
		}

        void BodySectionPersonalizing::updateProxLandmarks(QString const& name) {
            std::vector<std::string> land = myBodySectionpersonalizer.getBodySection(m_currentBodysection).getProxLandmarks();
            std::vector<std::string>::const_iterator it = land.begin();
            it = find(land.begin(), land.end(), name.toStdString());
            if (it != land.end()) {
                hbm::Coord pos = Context::instance().project().model().metadata().landmark(name.toStdString()).position(Context::instance().project().model().fem());
                Draw_point(display.getRender(), pos[0], pos[1], pos[2], 5, 0.0, 1.0, 0.0);
            }
        }

        void BodySectionPersonalizing::updateDistLandmarks(QString const& name) {
            std::vector<std::string> land = myBodySectionpersonalizer.getBodySection(m_currentBodysection).getDistLandmarks();
            std::vector<std::string>::const_iterator it = land.begin();
            it = find(land.begin(), land.end(), name.toStdString());
            if (it != land.end()) {
                hbm::Coord pos = Context::instance().project().model().metadata().landmark(name.toStdString()).position(Context::instance().project().model().fem());
                Draw_point(display.getRender(), pos[0], pos[1], pos[2], 5, 0.0, 1.0, 0.0);
            }
        }

        //void BodySectionPersonalizing::updateSkinregion(QString const& name) {
        //    std::vector<std::string> skins = myBodySectionpersonalizer.getBodySection(m_currentBodysection).getSkinRegion();
        //    std::vector<std::string>::const_iterator it = skins.begin();
        //    it = find(skins.begin(), skins.end(), name.toStdString());
        //    if (it != skins.end()) {
        //        hbm::Coord pos = Context::instance().project().model().metadata().landmark(name.toStdString()).position(Context::instance().project().model().fem());
        //        Draw_point(display.getRender(), pos[0], pos[1], pos[2], 5, 0.0, 1.0, 0.0);
        //    }
        //}

        void BodySectionPersonalizing::importBodySection(QUrl filename){
			//Context::instance().setBusy();
			//importBodySectionfile(filename.toLocalFile().toStdString());
			//Context::instance().setNotBusy();

            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(false, true);
            void(*importBodySectionWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &Context::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const&>;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(importBodySectionWrapper, this, &BodySectionPersonalizing::doImportBodySectionfile, filename.toLocalFile().toStdString()));
        }

        void BodySectionPersonalizing::exportBodySection(QUrl filename) {
            //Context::instance().setBusy();
            //exportBodySection(filename.toLocalFile().toStdString());
            //Context::instance().setNotBusy();

            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(false, false);
            void(*exportBodySectionWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&)const, std::string const&)
                = &Context::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::* )(std::string const&) const, std::string const&>;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(exportBodySectionWrapper, this, &BodySectionPersonalizing::doExportBodySection, filename.toLocalFile().toStdString()));
        }

        void BodySectionPersonalizing::doExportBodySection(std::string const& filename) const {
            pInfo() << START << "export Body Section file";
            myBodySectionpersonalizer.exportBodySection(filename);
            pInfo() << DONE;
        }

        void BodySectionPersonalizing::doImportBodySectionfile(std::string const& filename) {
            //init();
            pInfo() << START << "Read Body Section file";

            validateXml(filename);

            myBodySectionpersonalizer.importBodySection(filename);
            std::vector<std::string> listing = myBodySectionpersonalizer.getListBodySection();

            std::string msg;
            if (listing.size() > 0) {
                msg = listing[0];
                for (size_t n = 1; n < listing.size(); ++n)
                    msg = msg + " - " + listing[n];
            }
            else msg = " No body section defined.";
            pInfo() << INFO << "Body Sections : " << msg;

            //determine value of ANSUR dim
            std::vector<std::pair<std::string, BodyDimensionType>> listingdim = myBodySectionpersonalizer.getListBodySectionDimension();
            std::string msgdim;
            if (listingdim.size() > 0) {
                msgdim = listingdim[0].first;
                for (size_t n = 1; n < listingdim.size(); ++n)
                    msgdim = msgdim + " - " + listingdim[n].first;
            }
            else msgdim = " No body Dimension defined.";
            pInfo() << INFO << "Body Dimensions : " << msgdim;
            pInfo() << DONE;
        }



		ModelTable* BodySectionPersonalizing::modelBodysection() const {
			return m_modelBodysection;
		}

        ModelTable* BodySectionPersonalizing::lislandmarkprox() const {
            m_lislandmarkprox->clear();
			if (m_currentBodysection.size() > 0)
				m_lislandmarkprox->construct(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getProxLandmarks());
            return m_lislandmarkprox;
        }

        ModelTable* BodySectionPersonalizing::lislandmarkdist() const {
            m_lislandmarkdist->clear();
			if (m_currentBodysection.size() > 0)
				m_lislandmarkdist->construct(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getDistLandmarks());
            return m_lislandmarkdist;
        }

        ModelTable* BodySectionPersonalizing::skinRegion() const {
            m_skinregion->clear();
            if (m_currentBodysection.size() > 0)
                m_skinregion->construct(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getSkinRegion());
            return m_skinregion;
        }

		ModelTableCombo* BodySectionPersonalizing::modelBodydim() const {
			return m_modelBodydim;
		}

		ModelTable* BodySectionPersonalizing::modelBodysectiondim() const {
			m_modelBodysectiondim->clear();
			if (m_currentBodydim.size() > 0) {
				m_modelBodysectiondim->construct(myBodySectionpersonalizer.getBodyDimension(m_currentBodydim).getSectionNames());
			}
            return m_modelBodysectiondim;
        }

		QStringList BodySectionPersonalizing::listBodysection() const {
			return m_listBodysection->data();
		}


		void BodySectionPersonalizing::setCurrentBodysection(QString const& sectionname) {
			m_setcurrent = true;
            if (moduleActors[m_currentBodysection].size() > 0) {
                for (auto const& cur : moduleActors[m_currentBodysection])
                    display.SetObjectColor(cur, 1, 1, 1);
            }
			m_currentBodysection = sectionname.toStdString();
            emit currentBodysectionChanged();
            m_setcurrent = false;
		}

		bool BodySectionPersonalizing::renameBodysection(QString const& oldname, QString const& newname) {
			bool spy=false;
			if (oldname != newname)
				spy =  myBodySectionpersonalizer.renameBodysection(oldname.toStdString(), newname.toStdString());
			//if (oldname.toStdString() == m_currentBodysection)
			//	m_currentBodysection = newname.toStdString();
			if (spy) {
				m_currentBodysection = "";
				updateModelBodysection();
				updateModelBodydim();
			}
			return spy;
		}

        bool BodySectionPersonalizing::renameBodydim(QString const& oldname, QString const& newname) {
            bool spy = false;
            if (oldname != newname)
                spy = myBodySectionpersonalizer.renameBodyDimension(oldname.toStdString(), newname.toStdString());
            if (spy) {
                m_currentBodydim = newname.toStdString();
                updateModelBodydim();
            }
            return spy;
        }


		void BodySectionPersonalizing::deleteBodysection(QString const& sectionname) {
			m_currentBodysection = "";
			myBodySectionpersonalizer.deleteBodysection(sectionname.toStdString());
			updateModelBodysection();
			updateModelBodydim();
		}

        void BodySectionPersonalizing::deleteBodydim(QString const& sectionname) {
            m_currentBodydim = "";
            myBodySectionpersonalizer.deleteBodyDimension(sectionname.toStdString());
            updateModelBodydim();
        }

		bool BodySectionPersonalizing::newBodysection(QString const& sectionname) {
			bool spy = false;
            spy = myBodySectionpersonalizer.addNewBodySection(sectionname.toStdString());
            if (spy)
                moduleActors[sectionname.toStdString()].clear();
			updateModelBodysection();
            return spy;
		}

        bool BodySectionPersonalizing::newBodydim(QString const& dimname, QString const& type) {
            bool spy = false;
            spy = myBodySectionpersonalizer.addNewBodyDimension(dimname.toStdString(), type.toStdString());
            updateModelBodydim();
            return spy;
        }

		void BodySectionPersonalizing::setCurrentBodydim(QString const& dimname) {
			m_currentBodydim = dimname.toStdString();
			emit currentBodydimChanged();
        }

        void BodySectionPersonalizing::setBodydimType(QString const& dimname, QString const& dimtype) {
            myBodySectionpersonalizer.getBodyDimension(dimname.toStdString()).setType(dimtype.toStdString().c_str());
            // recompute contour (imapct the target mainly)
            std::vector<std::string> const& listsection = myBodySectionpersonalizer.getBodyDimension(dimname.toStdString()).getSectionNames();
            for (auto const& cur : listsection) {
                // update source contour and target contour if defined
                myBodySectionpersonalizer.computeBodySection(cur);
                // update source control points and target control poinits if defined
                myBodySectionpersonalizer.computeControlPoints(cur);
            }

            // reinit targets
            for (auto const& cur : listsection) {
                myBodySectionpersonalizer.getBodySectionTarget(cur).setTargetValue(
                    myBodySectionpersonalizer.getBodySection(cur).getValue(
                    myBodySectionpersonalizer.getBodyDimension(dimname.toStdString()).getType()
                    )
                    );
                myBodySectionpersonalizer.getBodySectionTarget(cur).updateTargetBodySection(
                    myBodySectionpersonalizer.getBodySection(cur),
                    myBodySectionpersonalizer.getBodyDimension(dimname.toStdString()).getType()
                    );
            }
            updateBodysectionDisplay();
        }


		void BodySectionPersonalizing::setCurrentBodysectiondim(QString const& dimname) {
			updateCurrentBodydimDisplay();
            if (dimname.size() > 0 && moduleActors.at(dimname.toStdString()).size() > 0) {
                for (auto const& cur : moduleActors[dimname.toStdString()])
                    display.SetObjectColor(cur, 0, 1, 0);
            }
		}

		void BodySectionPersonalizing::setOperationSignals(bool model, bool personalizer) {
			if (model)
                // need to emit modelChanged
                connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &BodySectionPersonalizing::modelChanged);
            if (personalizer)
                // need to re init the personalizer
                connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &BodySectionPersonalizing::initpersonalizer);

		}

		bool BodySectionPersonalizing::optionCenter() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).hasControlPointatCenter();
            }
			else return false;
		}

		void BodySectionPersonalizing::setOptionCenter(const QVariant &value) {
			if (value == optionCenter())
				return;
			if (m_currentBodysection.size() > 0) {
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setControlPointatCenter(value.toBool());
                updateBodysectioncontrolPoints();
            }
		}

        bool BodySectionPersonalizing::optionMinMaxWidth() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).hasControlPointatMinMaxWidth();
            }
            else return false;
        }

		void BodySectionPersonalizing::setOptionMinMaxWidth(const QVariant &value) {
			if (value == optionMinMaxWidth())
				return;
			if (m_currentBodysection.size() > 0) {
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setControlPointatMinMaxWidth(value.toBool());
                updateBodysectioncontrolPoints();
            }
        }
        
        bool BodySectionPersonalizing::optionMinMaxDepth() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).hasControlPointatMinMaxDepth();
            }
            else return false;
        }

        void BodySectionPersonalizing::setOptionMinMaxDepth(const QVariant &value) {
			if (value == optionMinMaxDepth())
				return;
			if (m_currentBodysection.size() > 0) {
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setControlPointatMinMaxDepth(value.toBool());
                updateBodysectioncontrolPoints();
            }
        }

        QString BodySectionPersonalizing::optionAngularPosition() const  {
			if (m_currentBodysection.size() > 0) {
				QString strvalues = angularPositiontoQstring(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getcontrolPointsPosition());
                return strvalues;
            }
            else return "";
        }


		
		void BodySectionPersonalizing::setOptionAngularPosition(const QString &value) {
			if (value == optionAngularPosition())
				return;
			if (m_currentBodysection.size() > 0) {
                std::vector<double> newpos = angularPositiontoQstring(value);
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setcontrolPointsPosition(newpos);
                updateBodysectioncontrolPoints();
            }
        }

		double BodySectionPersonalizing::position() const  {
			if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).getPosition();
			}
			else return 0;
		}
		
		void BodySectionPersonalizing::setPosition(const double &value) {
			if (value == position())
				return;
			if (m_currentBodysection.size() > 0) {
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setPosition(value);
				updateCurrentBodysection();
			}

		}

        //QString BodySectionPersonalizing::skinRegion() const  {
        //    if (m_currentBodysection.size() > 0)
        //        return QString::fromStdString(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getSkinRegion());
        //    else return "";
        //}

		//void BodySectionPersonalizing::setSkinRegion(const QString &value) {
  //          if (value == skinRegion())
		//		return;
		//	if (m_currentBodysection.size() > 0) {
		//		myBodySectionpersonalizer.getBodySection(m_currentBodysection).setSkinRegion(value.toStdString());
		//		updateCurrentBodysection();
  //          }
  //      }

		QString BodySectionPersonalizing::refFrame() const  {
			if (m_currentBodysection.size() > 0) {
				return QString::fromStdString(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getRefFrameName());
			}
            else return "";
		}

		void BodySectionPersonalizing::setRefFrame(const QString &value) {
			if (value == refFrame())
				return;
            std::cout << "setRefFrame for : " << m_currentBodysection << std::endl;
            if (m_currentBodysection.size() > 0) {
                std::cout << "setRefFrame" << std::endl;
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setRefFrameName(value.toStdString());
				updateCurrentBodysection();
			}
		}
		
		double BodySectionPersonalizing::anglerotationaxe() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).getRotationAngleAxial();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAnglerotationaxe(const double &value) {
			if (value == anglerotationaxe())
				return;
			if (m_currentBodysection.size() > 0) {
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setRotationAngleAxial(value);
                updateCurrentBodysection();
            }
        }

        double BodySectionPersonalizing::angletilt() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).getTiltangle();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAngletilt(const double &value) {
			if (value == angletilt())
				return;    
			if (m_currentBodysection.size() > 0) {
				myBodySectionpersonalizer.getBodySection(m_currentBodysection).setTiltangle(value);
                updateCurrentBodysection();
            }
        }

        void BodySectionPersonalizing::updateBodysectioncontrolPoints() {
            if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.computeControlPoints(m_currentBodysection);
				updateBodysectionDisplay();
            }
		}

        QString BodySectionPersonalizing::angularPositiontoQstring(std::vector<double> const& values) {
            std::stringstream ss;
            for (auto const& cur : values)
                ss << cur << ";";
            ss << std::endl;
            std::string out = ss.str();
            return QString::fromStdString(out);
        }

        std::vector<double> BodySectionPersonalizing::angularPositiontoQstring(QString const& valuestr) {
            std::vector<double> values;
            std::stringstream ss(valuestr.toStdString());
            double i;
            while (ss >> i) {
                values.push_back(i);
                if (ss.peek() == ';')
                    ss.ignore();
            }
            return values;
        }

        void BodySectionPersonalizing::addBodySectiondim(QString const& nameBodydim, QString const& nameBodysection) {
            myBodySectionpersonalizer.addBodySectiondim(nameBodydim.toStdString(), nameBodysection.toStdString());
            m_listBodysection->remove(nameBodysection);
			emit currentBodydimChanged();
		}

		void BodySectionPersonalizing::removeBodySectiondim(QString const& nameBodydim, QString const& nameBodysection) {
            myBodySectionpersonalizer.removeBodySectiondim(nameBodydim.toStdString(), nameBodysection.toStdString());
            m_listBodysection->append(nameBodysection);
			emit currentBodydimChanged();
		}

		void BodySectionPersonalizing::addProxLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myBodySectionpersonalizer.getBodySection(nameBodysection.toStdString()).addProxLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkproxChanged();
		}

		void BodySectionPersonalizing::removeProxLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myBodySectionpersonalizer.getBodySection(nameBodysection.toStdString()).removeProxLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkproxChanged();
		}

		void BodySectionPersonalizing::addDistLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myBodySectionpersonalizer.getBodySection(nameBodysection.toStdString()).addDistLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkdistChanged();
		}

		void BodySectionPersonalizing::removeDistLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myBodySectionpersonalizer.getBodySection(nameBodysection.toStdString()).removeDistLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkdistChanged();
		}


        void BodySectionPersonalizing::addSkinregion(QString const& nameBodysection, QString const& nameskinregion) {
            myBodySectionpersonalizer.getBodySection(nameBodysection.toStdString()).addSkinRegion(nameskinregion.toStdString());
            updateCurrentBodysection();
            emit skinRegionChanged();
        }

        void BodySectionPersonalizing::removeskinregion(QString const& nameBodysection, QString const& nameskinregion) {
            myBodySectionpersonalizer.getBodySection(nameBodysection.toStdString()).removeSkinRegion(nameskinregion.toStdString());
            updateCurrentBodysection();
            emit skinRegionChanged();
        }

		PersoSourceTargetTable* BodySectionPersonalizing::persoSourceTarget() {
			return m_sourcetarget;
		}

		void BodySectionPersonalizing::initPersoSourceTarget() {
            m_sourcetarget->clear();
			m_sourcetarget->construct(myBodySectionpersonalizer);
			emit this->persoSourceTargetChanged();
		}

		
        void BodySectionPersonalizing::loadTargets() {
            pInfo() << START << "Load anthropometricBodySection targets";
			std::vector<std::pair<std::string, BodyDimensionType>> const listdim = myBodySectionpersonalizer.getListBodySectionDimension();
			std::set<std::string> listbodydim, listtarget;
			for (auto const& cur : listdim)
				listbodydim.insert(cur.first);
			for (hbm::AnthropometricBodySectiontarget const& bodysectiondimtarget : Context::instance().project().target().anthropometricBodySection) {
				if (listbodydim.find(bodysectiondimtarget.name()) == listbodydim.end())
					pInfo() << WARNING << "No body section dimension defined on HBM for the target " << bodysectiondimtarget.name();
				else {
					std::vector<std::string> const& listsection = myBodySectionpersonalizer.getAssociatedBodySection(bodysectiondimtarget.name());
					for (auto const& cur : listsection) {
						if (listtarget.find(cur) != listtarget.end())
                            pInfo() << WARNING << "Body section  " << cur << " : overlaod already defined target (" << bodysectiondimtarget.name() << ") for body section " << cur << ".";
                        myBodySectionpersonalizer.addTarget(cur,bodysectiondimtarget);
                        listtarget.insert(cur);
					}
				}
			}
            myBodySectionpersonalizer.updateTargets();
            pInfo() << DONE;
            updateBodysectionDisplay();
		}

        void BodySectionPersonalizing::setOptionShowTarget(const QVariant &value) {
            if (m_showtarget == value.toBool())
                return;
            m_showtarget = value.toBool();
            updateBodysectionDisplay();
        }

        void BodySectionPersonalizing::setOptionShowTargetControlPoint(const QVariant &value) {
            if (m_showtargetcontrolpoint == value.toBool())
                return;
            m_showtargetcontrolpoint = value.toBool();
            updateBodysectionDisplay();
        }


        void BodySectionPersonalizing::validateXml(std::string const& file) {
            static XMLValidationProcess xmllint;
            xmllint.setInput(QString::fromStdString(file), QString::fromStdString("bodysection.dtd"));
            if (!xmllint.canBeStarted())
                throw std::runtime_error("File validity check cannot be started");
            else if (!xmllint.isValid())
                throw std::runtime_error(file + " is not valid\n"
                + xmllint.readAllStandardOutput().constData());
        }

        void BodySectionPersonalizing::setNewTargetValue(QString const& nameBodydim, const QVariant &value) {
            myBodySectionpersonalizer.setBodyDimensionTargetValue(nameBodydim.toStdString(), value.toDouble());
            myBodySectionpersonalizer.updateTargets();
            updateBodysectionDisplay();
            emit this->persoSourceTargetChanged();
        }

        void BodySectionPersonalizing::kriging() {
            Context::instance().setOperationSignals(false, false, false);
            setOperationSignals(true, false);
            void(*krigingWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)())
                = &Context::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)()>;
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(krigingWrapper, this, &BodySectionPersonalizing::doKriging));

        }

        void BodySectionPersonalizing::doKriging() {
            pInfo() << START << "applying kriging deformation";
            // copy fem nodes
            hbm_nodes = piper::hbm::Nodes(Context::instance().project().model().fem().getNodes());
            // apply kriging
            myBodySectionpersonalizer.applyKriging( hbm_nodes);
            pInfo() << DONE;


        }

        void BodySectionPersonalizing::setResultinHistory(QString const& historyName) {
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            // to date, kriging breaks history as it add odes as metadata inside kriging module instead inside the upcoming metadata module
            Context::instance().addNewHistory(historyName);
            std::cout << "add in history : " << historyName.toStdString() << std::endl;
            // copy new nodes coordinates in the current model in history
            for (auto it = hbm_nodes.begin(); it != hbm_nodes.end(); ++it) {
                femodel.getNode((*it)->getId()).set((*it)->get());
            }
            std::string curmodel = Context::instance().project().model().fem().getcurrentModelId();
            pInfo() << DONE << "Model after Kriging deformation is saved in histoy as " << curmodel;
            emit Context::instance().modelChanged();
        }


    }

}
