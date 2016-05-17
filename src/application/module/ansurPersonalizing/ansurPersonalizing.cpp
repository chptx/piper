#include "ansurPersonalizing.h"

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

using namespace hbm;


namespace piper {
    using namespace hbm;

    namespace AnsurPersonalizing {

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




		AnsurDisplay::AnsurDisplay(std::string displayNameInQML)
			: VtkDisplay(displayNameInQML)
			, sectionframe(nullptr)
		{}

		AnsurDisplay::~AnsurDisplay() {}


		void AnsurDisplay::loadContextData() {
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

		void AnsurDisplay::addActorToScene(vtkAxesActor *actor, std::string name) {
            if (actors[name]) {
                rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
            }
            rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
            rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
		}

		void AnsurDisplay::deleteActor(std::string name) {
			if (actors[name]) {
				rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
				actors.erase(name);
                actorModes.erase(name);
				rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
			}
		}

		ModelTable::ModelTable(std::vector<std::string const>& listnames, QObject *parent) : QAbstractListModel(parent) {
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

		void ModelTable::construct(const std::vector<std::string const>& listnames) {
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

 
        ModelcomboItem::ModelcomboItem(QString name, ANSUR_Dimension_Type type)
            : m_name(name)
            , m_type(QString::fromStdString(DimensionType_str[(unsigned int)type]))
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

        void ModelTableCombo::construct(const std::vector<std::pair<std::string, ANSUR_Dimension_Type>>& listnames) {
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
				std::cout << "value : " << value.toStdString() << " - " << m_data.indexOf(value) << std::endl;
				return m_data.indexOf(value);
			}
			else return 0;
		}

		ModelPersoSourceTargetItem::ModelPersoSourceTargetItem(std::string const& dimName, ANSUR_Dimension_Type const& dimType, std::string const& sectionName, double value)
			: m_nameDimension(QString::fromStdString(dimName))
			, m_typeDimension(QString::fromStdString(DimensionType_str[(unsigned int)dimType]))
			, m_nameSection(QString::fromStdString(sectionName))
			, m_valueSource(value)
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
			case ValueRole: return items[index.row()]->m_valueSource;
			}
		}

		QHash<int, QByteArray> PersoSourceTargetTable::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameDimRole] = "NameDimRole";
			roles[TypeDimRole] = "TypeDimRole";
			roles[NameSectionRole] = "NameSectionRole";
			roles[ValueRole] = "ValueRole";
			return roles;
		}

		bool PersoSourceTargetTable::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameDimRole: items[index.row()]->m_nameDimension = value.toString(); break;
			case TypeDimRole: items[index.row()]->m_typeDimension = value.toString(); break;
			case NameSectionRole: items[index.row()]->m_nameSection = value.toString(); break;
			case ValueRole: items[index.row()]->m_valueSource = value.toDouble(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

		void PersoSourceTargetTable::construct(ANSURpersonalizer const& personalizer) {
			items.clear();
			this->beginResetModel();
			std::vector<std::pair<std::string, ANSUR_Dimension_Type>> vbodydim = personalizer.getListANSURdimension();
			for (auto const& dim : vbodydim) {
				std::vector<std::string const> const& listbodysection = personalizer.getAssociatedBodySection(dim.first);
				for (auto const& section : listbodysection) {
					double value = personalizer.getBodySectionValue(section, dim.second);
					value = round(value * 100) / 100;
					ModelPersoSourceTargetItem* tmp = new ModelPersoSourceTargetItem(dim.first, dim.second, section, value);
					items.append(tmp);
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



		AnsurPersonalizing::AnsurPersonalizing()
			: display("ansurDisplay")
			, myANSURpersonalizer(Context::instance().project().model())
			, m_hbmlandmarks(new ListModel())
			, m_hbmskinentities(new ListModel())
			, m_hbmframeentities(new ListModel())
			, m_modelBodysection(new ModelTable())
			, m_listBodysection(new ListModel())
			, m_lislandmarkprox(new ModelTable())
            , m_lislandmarkdist(new ModelTable())
			, m_modelBodydim(new ModelTableCombo())
			, m_modelBodysectiondim(new ModelTable())
			, m_sourcetarget(new PersoSourceTargetTable())
            , m_setcurrent(false)
			, m_currentBodysection("")
			, m_currentBodydim("")
        {

			//signals related to hbm/model status
			connect(&Context::instance(), &Context::modelChanged, this, &AnsurPersonalizing::init);
            connect(this, &AnsurPersonalizing::modelChanged, &Context::instance(), &Context::modelChanged);
			connect(this->m_hbmlandmarks, &ListModel::dataChanged, this, &AnsurPersonalizing::hbmlandmarksChanged);
			connect(this->m_hbmskinentities, &ListModel::dataChanged, this, &AnsurPersonalizing::hbmskinentitiesChanged);
			connect(this->m_hbmframeentities, &ListModel::dataChanged, this, &AnsurPersonalizing::hbmframeentitiesChanged);
			// connect initialiazers
			connect(this, &AnsurPersonalizing::personalizerChanged, this, &AnsurPersonalizing::initpersonalizer);
			
			//coonect to display
			connect(this, &AnsurPersonalizing::modelBodysectionChanged, this, &AnsurPersonalizing::updateBodysectionDisplay);
			//connect(this, &AnsurPersonalizing::bodysectionChanged, this, &AnsurPersonalizing::modelBodysectionChanged);
			connect(this, &AnsurPersonalizing::modelBodysectionChanged, this, &AnsurPersonalizing::updateListBodysection);



            // connection signal to update GUI
			connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::updateCurrentBodysection);
            connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::optionMinMaxWidthChanged);
            connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::optionMinMaxDepthChanged);
			connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::optionAngularPositionChanged);
			connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::skinRegionChanged);
			connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::refFrameChanged);
            connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::anglerotationaxeChanged);
            connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::angletiltChanged);
            connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::lislandmarkproxChanged);
            connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::lislandmarkdistChanged);
			connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::optionCenterChanged);
			connect(this, &AnsurPersonalizing::currentBodysectionChanged, this, &AnsurPersonalizing::positionChanged);

			connect(this, &AnsurPersonalizing::currentBodydimChanged, this, &AnsurPersonalizing::updateCurrentBodydimDisplay);
			connect(this, &AnsurPersonalizing::currentBodydimChanged, this, &AnsurPersonalizing::modelBodysectiondimChanged);

			// launch init
			//init();
		}

        AnsurPersonalizing::~AnsurPersonalizing() {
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



		QStringList AnsurPersonalizing::hbmlandmarks() const {
			return m_hbmlandmarks->data();
		}

		QStringList AnsurPersonalizing::hbmskinentities() const {
			return m_hbmskinentities->data();
		}

		QStringList AnsurPersonalizing::hbmframeentities() const {
			return m_hbmframeentities->data();
		}




        void AnsurPersonalizing::init() {
			// init list hbm landmarks
			hbm::Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
			std::vector<std::string> listlandmarks;
			listlandmarks.push_back("Add");
			for (auto const& cur : landmarks)
				listlandmarks.push_back(cur.first);
			m_hbmlandmarks->init(listlandmarks);
			// init skin entities from hbm
			std::vector<std::string> listskins;
			hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (auto const& cur : entities) {
				if (cur.first.substr(0, 4) == "Skin")
					listskins.push_back(cur.first);
			}
			m_hbmskinentities->init(listskins);
			// init bone frame entites
			std::vector<std::string> listbones;
			listbones.push_back("global");

			anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
			std::list<std::string> list = ff.registeredFrameList();
			listbones.insert(listbones.end(), list.begin(), list.end());

			//for (auto const& cur : entities) {
			//	//check if it is a bone
			//	if (anatomydb::isBone(anatomydb::getReferenceNameNoThrow(cur.first)))
			//		listbones.push_back(cur.first);
			//}
			m_hbmframeentities->init(listbones);
			//

			// init diplay
			initDisplay();
			//
			initpersonalizer();
        }

		void AnsurPersonalizing::initpersonalizer() {
			m_modelBodysection->clear();
			std::vector<std::string const> listing = myANSURpersonalizer.getListANSURSection();
			m_modelBodysection->construct(listing);
			myANSURpersonalizer.computeBodySection();
			myANSURpersonalizer.computeControlPoints();
			emit this->modelBodysectionChanged();
			m_modelBodydim->clear();
			m_modelBodydim->construct(myANSURpersonalizer.getListANSURdimension());
			emit this->modelBodydimChanged();
		}

		void AnsurPersonalizing::updateModelBodysection() {
			m_modelBodysection->clear();
			m_modelBodysection->construct(myANSURpersonalizer.getListANSURSection());
			emit this->modelBodysectionChanged();
		}

		void AnsurPersonalizing::updateModelBodydim() {
			m_modelBodydim->clear();
			m_modelBodydim->construct(myANSURpersonalizer.getListANSURdimension());
			emit this->modelBodydimChanged();
		}

		void AnsurPersonalizing::initDisplay() {
			display.initialize();
			display.loadContextData();
			//display.display();
			display.refresh();
		}

		void AnsurPersonalizing::updateListBodysection() {
			m_listBodysection->clear();
			std::vector<std::string> vlist;
			vlist.push_back("Add");
			std::vector<std::string const> vbodysection = myANSURpersonalizer.getListANSURSection();
			vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
			m_listBodysection->init(vlist);
			//std::cout << "updating body section list : " << vbodysection.size() << std::endl;
			emit this->listBodysectionChanged();
		}


		void AnsurPersonalizing::updateBodysectionDisplay() {
			// remove module actor:
			deleteModuleActors();
			//display.refresh();
			// display of VTK to generate contour of intersections
			std::vector<std::string const> listBodysections = myANSURpersonalizer.getListANSURSection();
			//std::cout << "i am updating display body section for : " << listBodysections.size() << std::endl;
			if (listBodysections.size() > 0) {
				for (auto const& cur : listBodysections) {
					std::map<std::string, vtkSmartPointer<vtkCutter>>& cutters = myANSURpersonalizer.getBodySection(cur).getBodySectionCutters();
					for (auto const& cutter : cutters) {
						display.AddVtkPointSet(cutter.second->GetOutput(), cur + cutter.first);
						moduleActors[cur].push_back(cutter.first);
					}
				}
			}
			display.refresh();
			// update current bodysection display
			updateCurrentBodysectionDisplay();
		}

		void AnsurPersonalizing::deleteModuleActors() {
			for (auto & cur : moduleActors) {
				for (auto it = cur.second.begin(); it != cur.second.end(); ++it)
					display.deleteActor(cur.first + *it);
			}	
			moduleActors.clear();
		}

		void AnsurPersonalizing::updateCurrentBodysectionDisplay() {			
			//display.refresh();
			// display section frame
			if (m_currentBodysection.size() > 0) {
				for (auto const& cur : moduleActors[m_currentBodysection])
					display.SetObjectColor(m_currentBodysection + cur, 1, 0, 0);
				// display section frame
				ANSUR_section& current = myANSURpersonalizer.getBodySection(m_currentBodysection);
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
				for (auto const& cur : points)
					Draw_point(display.getRender(), cur[0], cur[1], cur[2], 5);
				// display prox/Dist landmarks
                std::vector<std::string const> proxL, distL;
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

		void AnsurPersonalizing::updateCurrentBodydimDisplay() {
			updateBodysectionDisplay();
			// get list of associated bodysections
			if (m_currentBodydim.size()>0) {
				std::vector<std::string const> const& listbodysections = myANSURpersonalizer.getBodyDimension(m_currentBodydim).getSectionNames();
				for (auto const& cur : listbodysections) {
					for (auto const& cursection : moduleActors[cur])
						display.SetObjectColor(cur + cursection, 1, 0, 0);
				}
			}
		}


		void AnsurPersonalizing::updateCurrentBodysection() {
			if (!m_setcurrent) {
				myANSURpersonalizer.computeBodySection(m_currentBodysection);
				myANSURpersonalizer.computeControlPoints(m_currentBodysection);
			}
			updateBodysectionDisplay();
		}

        void AnsurPersonalizing::updateProxLandmarks(QString const& name) {
            std::vector<std::string const> land = myANSURpersonalizer.getBodySection(m_currentBodysection).getProxLandmarks();
            std::vector<std::string>::const_iterator it = land.begin();
            it = find(land.begin(), land.end(), name.toStdString());
            if (it != land.end()) {
                hbm::Coord pos = Context::instance().project().model().metadata().landmark(name.toStdString()).position(Context::instance().project().model().fem());
                Draw_point(display.getRender(), pos[0], pos[1], pos[2], 5, 0.0, 1.0, 0.0);
            }
        }

        void AnsurPersonalizing::updateDistLandmarks(QString const& name) {
            std::vector<std::string const> land = myANSURpersonalizer.getBodySection(m_currentBodysection).getDistLandmarks();
            std::vector<std::string>::const_iterator it = land.begin();
            it = find(land.begin(), land.end(), name.toStdString());
            if (it != land.end()) {
                hbm::Coord pos = Context::instance().project().model().metadata().landmark(name.toStdString()).position(Context::instance().project().model().fem());
                Draw_point(display.getRender(), pos[0], pos[1], pos[2], 5, 0.0, 1.0, 0.0);
            }
        }

        void AnsurPersonalizing::importAnsurSection(QUrl filename){
			Context::instance().setBusy();
			importAnsurSectionfile(filename.toLocalFile().toStdString());
			Context::instance().setNotBusy();

            //shortcut
			//Context::instance().setOperationSignals(false, false, false);
			//setOperationSignals(false, true);
			//Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &AnsurPersonalizing::importAnsurSectionfile, filename.toLocalFile().toStdString()));
        }

		void AnsurPersonalizing::importAnsurSectionfile(std::string const& filename) {
			init();
            pInfo() << START << "Read ANSUR section file";
			try {
				myANSURpersonalizer.readANSUR_section(filename);

				std::vector<std::string const> listing = myANSURpersonalizer.getListANSURSection();

				std::string msg;
				msg = listing[0];
				for (size_t n = 1; n < listing.size(); ++n)
				    msg = msg + " - " + listing[n];
				pInfo() << INFO << "Determine ANSUR section : " << msg;

				//determine value of ANSUR dim
                std::vector<std::pair<std::string, ANSUR_Dimension_Type>> listingdim = myANSURpersonalizer.getListANSURdimension();
				std::string msgdim;
				msgdim = listingdim[0].first;
				for (size_t n = 1; n < listingdim.size(); ++n)
                    msgdim = msgdim + " - " + listingdim[n].first;
				pInfo() << INFO << "Determine ANSUR dimensions : " << msgdim;
				emit this->personalizerChanged();



				pInfo() << DONE;
			}
			catch (std::exception const& e) {
				pCritical() << e.what();
			}
		}


		ModelTable* AnsurPersonalizing::modelBodysection() const {
			return m_modelBodysection;
		}

        ModelTable* AnsurPersonalizing::lislandmarkprox() const {
            m_lislandmarkprox->clear();
			if (m_currentBodysection.size() > 0)
				m_lislandmarkprox->construct(myANSURpersonalizer.getBodySection(m_currentBodysection).getProxLandmarks());
            return m_lislandmarkprox;
        }

        ModelTable* AnsurPersonalizing::lislandmarkdist() const {
            m_lislandmarkdist->clear();
			if (m_currentBodysection.size() > 0)
				m_lislandmarkdist->construct(myANSURpersonalizer.getBodySection(m_currentBodysection).getDistLandmarks());
            return m_lislandmarkdist;
        }

		ModelTableCombo* AnsurPersonalizing::modelBodydim() const {
			return m_modelBodydim;
		}

		ModelTable* AnsurPersonalizing::modelBodysectiondim() const {
			m_modelBodysectiondim->clear();
			if (m_currentBodydim.size() > 0) {
				m_modelBodysectiondim->construct(myANSURpersonalizer.getBodyDimension(m_currentBodydim).getSectionNames());
			}
            return m_modelBodysectiondim;
        }

		QStringList AnsurPersonalizing::listBodysection() const {
			return m_listBodysection->data();
		}


		void AnsurPersonalizing::setCurrentBodysection(QString const& sectionname) {
			m_setcurrent = true;
			for (auto const& cur : moduleActors[m_currentBodysection])
				display.SetObjectColor(m_currentBodysection + cur, 1, 1, 1);
			m_currentBodysection = sectionname.toStdString();
            emit currentBodysectionChanged();
            m_setcurrent = false;
		}

		bool AnsurPersonalizing::renameBodysection(QString const& oldname, QString const& newname) {
			bool spy=false;
			if (oldname != newname)
				spy =  myANSURpersonalizer.renameBodysection(oldname.toStdString(), newname.toStdString());
			//if (oldname.toStdString() == m_currentBodysection)
			//	m_currentBodysection = newname.toStdString();
			if (spy) {
				m_currentBodysection = "";
				//std::cout << "i updating after renaming" << std::endl;
				updateModelBodysection();
				updateModelBodydim();
			}
			return spy;
		}


		void AnsurPersonalizing::deleteBodysection(QString const& sectionname) {
			//std::cout << " i am deleting : " << sectionname.toStdString() << std::endl;
			//std::cout << " before : " << myANSURpersonalizer.getListANSURSection().size() << std::endl;
			m_currentBodysection = "";
			myANSURpersonalizer.deleteBodysection(sectionname.toStdString());
			//std::cout << " after : " << myANSURpersonalizer.getListANSURSection().size() << std::endl;
			updateModelBodysection();
			updateModelBodydim();
		}

		bool AnsurPersonalizing::newBodysection(QString const& sectionname) {
			bool spy = false;
			spy =  myANSURpersonalizer.addNewBodySection(sectionname.toStdString());
			updateModelBodysection();
			return spy;
		}


		void AnsurPersonalizing::setCurrentBodydim(QString const& dimname) {
			m_currentBodydim = dimname.toStdString();
			emit currentBodydimChanged();
        }

        void AnsurPersonalizing::setBodydimType(QString const& dimname, QString const& dimtype) {
            myANSURpersonalizer.getBodyDimension(dimname.toStdString()).setType(dimtype.toStdString().c_str());
        }


		void AnsurPersonalizing::setCurrentBodysectiondim(QString const& dimname) {
			updateCurrentBodydimDisplay();
			for (auto const& cur : moduleActors[dimname.toStdString()])
				display.SetObjectColor(dimname.toStdString() + cur, 0, 1, 0);
		}

		void AnsurPersonalizing::setOperationSignals(bool model, bool bodysection) {
			//if (model)
			//	connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &AnsurPersonalizing::modelChanged);
			//if (bodysection)
			//	connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &AnsurPersonalizing::BodysectionChanged);

		}

		bool AnsurPersonalizing::optionCenter() const  {
            if (m_currentBodysection.size() > 0) {
				return myANSURpersonalizer.getBodySection(m_currentBodysection).hasControlPointatCenter();
            }
			else return false;
		}

		void AnsurPersonalizing::setOptionCenter(const QVariant &value) {
			if (value == optionCenter())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setControlPointatCenter(value.toBool());
                updateBodysectioncontrolPoints();
            }
		}

        bool AnsurPersonalizing::optionMinMaxWidth() const  {
            if (m_currentBodysection.size() > 0) {
				return myANSURpersonalizer.getBodySection(m_currentBodysection).hasControlPointatMinMaxWidth();
            }
            else return false;
        }

		void AnsurPersonalizing::setOptionMinMaxWidth(const QVariant &value) {
			if (value == optionMinMaxWidth())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setControlPointatMinMaxWidth(value.toBool());
                updateBodysectioncontrolPoints();
            }
        }
        
        bool AnsurPersonalizing::optionMinMaxDepth() const  {
            if (m_currentBodysection.size() > 0) {
				return myANSURpersonalizer.getBodySection(m_currentBodysection).hasControlPointatMinMaxDepth();
            }
            else return false;
        }

        void AnsurPersonalizing::setOptionMinMaxDepth(const QVariant &value) {
			if (value == optionMinMaxDepth())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setControlPointatMinMaxDepth(value.toBool());
                updateBodysectioncontrolPoints();
            }
        }

        QString AnsurPersonalizing::optionAngularPosition() const  {
			if (m_currentBodysection.size() > 0) {
				QString strvalues = angularPositiontoQstring(myANSURpersonalizer.getBodySection(m_currentBodysection).getcontrolPointsPosition());
                return strvalues;
            }
            else return false;
        }


		
		void AnsurPersonalizing::setOptionAngularPosition(const QString &value) {
			if (value == optionAngularPosition())
				return;
			if (m_currentBodysection.size() > 0) {
                std::vector<double> newpos = angularPositiontoQstring(value);
				myANSURpersonalizer.getBodySection(m_currentBodysection).setcontrolPointsPosition(newpos);
                updateBodysectioncontrolPoints();
            }
        }

		double AnsurPersonalizing::position() const  {
			if (m_currentBodysection.size() > 0) {
				return myANSURpersonalizer.getBodySection(m_currentBodysection).getPosition();
			}
			else return 0;
		}
		
		void AnsurPersonalizing::setPosition(const double &value) {
			if (value == position())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setPosition(value);
				updateCurrentBodysection();
			}

		}

		QString AnsurPersonalizing::skinRegion() const  {
            if (m_currentBodysection.size() > 0) {
                //return m_listSkinRegion.indexOf(QString::fromStdString(myANSURpersonalizer.getBodysection(m_currentBodysection).getSkinRegion()));
				return QString::fromStdString(myANSURpersonalizer.getBodySection(m_currentBodysection).getSkinRegion());
            }
			else return "";
        }

		void AnsurPersonalizing::setSkinRegion(const QString &value) {
			if (value == skinRegion())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setSkinRegion(value.toStdString());
				updateCurrentBodysection();
            }
        }

		QString AnsurPersonalizing::refFrame() const  {
			if (m_currentBodysection.size() > 0) {
				return QString::fromStdString(myANSURpersonalizer.getBodySection(m_currentBodysection).getRefFrameName());
			}
			else return "";
		}

		void AnsurPersonalizing::setRefFrame(const QString &value) {
			if (value == refFrame())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setRefFrameName(value.toStdString());
				updateCurrentBodysection();
			}
		}
		
		double AnsurPersonalizing::anglerotationaxe() const  {
            if (m_currentBodysection.size() > 0) {
				return myANSURpersonalizer.getBodySection(m_currentBodysection).getRotationAngleAxial();
            }
            else return 0.0;
        }

        void AnsurPersonalizing::setAnglerotationaxe(const double &value) {
			if (value == anglerotationaxe())
				return;
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setRotationAngleAxial(value);
                updateCurrentBodysection();
            }
        }

        double AnsurPersonalizing::angletilt() const  {
            if (m_currentBodysection.size() > 0) {
				return myANSURpersonalizer.getBodySection(m_currentBodysection).getTiltangle();
            }
            else return 0.0;
        }

        void AnsurPersonalizing::setAngletilt(const double &value) {
			if (value == angletilt())
				return;    
			if (m_currentBodysection.size() > 0) {
				myANSURpersonalizer.getBodySection(m_currentBodysection).setTiltangle(value);
                updateCurrentBodysection();
            }
        }

        void AnsurPersonalizing::updateBodysectioncontrolPoints() {
            if (m_currentBodysection.size() > 0) {
                myANSURpersonalizer.computeControlPoints(m_currentBodysection);
				updateCurrentBodysectionDisplay();
            }
		}

        QString AnsurPersonalizing::angularPositiontoQstring(std::vector<double> const& values) {
            std::stringstream ss;
            for (auto const& cur : values)
                ss << cur << ";";
            ss << std::endl;
            std::string out = ss.str();
            return QString::fromStdString(out);
        }

        std::vector<double> AnsurPersonalizing::angularPositiontoQstring(QString const& valuestr) {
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

		void AnsurPersonalizing::addBodySectiondim(QString const& nameBodydim, QString const& nameBodysection) {
			myANSURpersonalizer.getBodyDimension(nameBodydim.toStdString()).setBodysection(nameBodysection.toStdString());	
			emit currentBodydimChanged();
		}

		void AnsurPersonalizing::removeBodySectiondim(QString const& nameBodydim, QString const& nameBodysection) {
			myANSURpersonalizer.getBodyDimension(nameBodydim.toStdString()).removeBodysection(nameBodysection.toStdString());
			emit currentBodydimChanged();
		}

		void AnsurPersonalizing::addProxLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myANSURpersonalizer.getBodySection(nameBodysection.toStdString()).addProxLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkproxChanged();
		}

		void AnsurPersonalizing::removeProxLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myANSURpersonalizer.getBodySection(nameBodysection.toStdString()).removeProxLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkproxChanged();
		}

		void AnsurPersonalizing::addDistLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			myANSURpersonalizer.getBodySection(nameBodysection.toStdString()).addDistLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkdistChanged();
		}

		void AnsurPersonalizing::removeDistLandBodySection(QString const& nameBodysection, QString const& nameLand) {
			std::cout << "remove : " << nameLand.toStdString() << " in " << nameBodysection.toStdString() << " " << m_setcurrent << std::endl;
			myANSURpersonalizer.getBodySection(nameBodysection.toStdString()).removeDistLandmarks(nameLand.toStdString());
			updateCurrentBodysection();
			emit lislandmarkdistChanged();
		}


		PersoSourceTargetTable* AnsurPersonalizing::persoSourceTarget() {
			return m_sourcetarget;
		}

		void AnsurPersonalizing::initPersoSourceTarget() {
			m_sourcetarget->clear();
			m_sourcetarget->construct(myANSURpersonalizer);
			emit this->persoSourceTargetChanged();
		}

    }

}
