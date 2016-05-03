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

		vtkSmartPointer<vtkActor> Draw_point(vtkSmartPointer<vtkRenderWindow> rw, double x, double y, double z, double radius) {
			// Create a sphere
			vtkSmartPointer<vtkSphereSource> sphereSource = vtkSmartPointer<vtkSphereSource>::New();
			sphereSource->SetCenter(x, y, z);
			sphereSource->SetRadius(radius);

			vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
			mapper->SetInputConnection(sphereSource->GetOutputPort());

			vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
			actor->SetMapper(mapper);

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
			this->createActorsEnvEntitybasedContextHBM();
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

		void AnsurDisplay::createActorsEnvEntitybasedContextHBM() {
			pInfo() << START << QStringLiteral("VTK Entity based HBM display...");

#if renderByQt
#else
			// Initialize rendering
			initializeNoQT();
#endif

			// Get the fem model and intilize the VTK Unstructured grid
			HumanBodyModel* m_hbm = &Context::instance().project().model();

			FEModel& fem = m_hbm->fem();
			fem.updateVTKRepresentation();
			FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
			vtkUnstructuredEntityMesh->setMeshAsEnvEntities(m_hbm->metadata().entities(), fem, true);
			auto map = vtkUnstructuredEntityMesh->getVTKEnvEntityMesh();
			// for each entity, create its actor
			for (auto it = map->begin(); it != map->end(); it++) {
				AddVtkPointSet(it->second, it->first, DISPLAY_MODE::ENTITIES);
				//if (anatomydb::getReferenceName(it->first) == "Skin")
				if (it->first.substr(0,4) == "Skin")
					SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.2);
				else
					SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);

			}
			pInfo() << DONE;
		}


		void AnsurDisplay::addActorToScene(vtkAxesActor *actor, std::string name) {
			if (actors[name])
				rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
			rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
			rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
		}

		ListBodySection::ListBodySection(std::vector<std::string>& listnames, QObject *parent) : QAbstractListModel(parent) {
			construct(listnames);
		}

		int ListBodySection::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return 1;
		}

		int ListBodySection::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}

		QVariant ListBodySection::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameRole: return items[index.row()]->m_name;
			}
		}

		QHash<int, QByteArray> ListBodySection::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameRole] = "NameRole";

			return roles;
		}

		bool ListBodySection::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameRole: items[index.row()]->m_name = value.toString(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

		void ListBodySection::construct(const std::vector<std::string>& listnames) {
			items.clear();
			this->beginResetModel();
			for (auto it = listnames.begin(); it != listnames.end(); ++it)
				items.append(new BodySectionItem(QString::fromStdString(*it)));
			this->endResetModel();
		}

		Qt::ItemFlags ListBodySection::flags(const QModelIndex &index) const {
			Qt::ItemFlags flags = QAbstractItemModel::flags(index);
			if (index.column() > 0)
				flags |= Qt::ItemIsEditable;
			return flags;
		}

		void ListBodySection::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}

		ListSkinRegion::ListSkinRegion() {
			connect(&Context::instance(), &Context::modelChanged, this, &ListSkinRegion::init);
			//init();
		}

		void ListSkinRegion::init() {
			m_data.clear();
			hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (auto const& cur : entities) {
				if (cur.first.substr(0, 4) == "Skin")
					m_data.append(QString::fromStdString(cur.first));
			}
			emit dataChanged();
		}

		int ListSkinRegion::getindex(QString const& value) {
			if (m_data.contains( value))
				return m_data.indexOf(value);
			else return 0;
		}

		AnsurPersonalizing::AnsurPersonalizing()
			: display("ansurDisplay")
			, myANSURpersonalizer(Context::instance().project().model())
			, m_listmodel(new ListBodySection())
			, m_setcurrent(false)
        {
            //signals related to hbm status
			connect(&Context::instance(), &Context::modelChanged, this, &AnsurPersonalizing::init);
            connect(this, &AnsurPersonalizing::modelChanged, &Context::instance(), &Context::modelChanged);
            // connection signal to update GUI
            connect(this, &AnsurPersonalizing::currentSectionChanged, this, &AnsurPersonalizing::optionCenterChanged);
            connect(this, &AnsurPersonalizing::currentSectionChanged, this, &AnsurPersonalizing::optionMinMaxWidthChanged);
            connect(this, &AnsurPersonalizing::currentSectionChanged, this, &AnsurPersonalizing::optionMinMaxDepthChanged);
			connect(this, &AnsurPersonalizing::currentSectionChanged, this, &AnsurPersonalizing::optionPositionChanged);
			connect(this, &AnsurPersonalizing::currentSectionChanged, this, &AnsurPersonalizing::skinRegionChanged);
            // signal to update control points
            //connect(this, &AnsurPersonalizing::optionCenterChanged, this, &AnsurPersonalizing::updateBodySectioncontrolPoints);

            //signal to update the VTK display
            //connect(this, &AnsurPersonalizing::currentSectionChanged, this, &AnsurPersonalizing::updateDisplayCurrent);
            //connect(this, &AnsurPersonalizing::controlPointsChanged, this, &AnsurPersonalizing::updateDisplayCurrent);
		}

        AnsurPersonalizing::~AnsurPersonalizing() {
            if (m_listmodel != nullptr) {
                m_listmodel->clear();
                delete m_listmodel;
            }
        }



        void AnsurPersonalizing::init() {
   //         //init m_listSkinRegion
   //         m_listSkinRegion.clear();
   //         hbm::HumanBodyModel hbm = Context::instance().project().model();
   //         hbm::Metadata::EntityCont const& entities = hbm.metadata().entities();
   //         for (auto const& cur : entities) {
   //             if (cur.first.substr(0, 4) == "Skin")
   //                 m_listSkinRegion.append(QString::fromStdString(cur.first));
   //         }
			//std::cout << "m_listSkinRegion : " << m_listSkinRegion.size() << std::endl;
			//emit listSkinRegionChanged();



			//m_listmodel->clear();
			//myANSURpersonalizer.clear();
			//myANSURpersonalizer.setModel(Context::instance().project().model());
			//myANSURpersonalizer.setModel(Context::instance().project().model());
			// get bodysection description in context TODO EJ
			//myANSURpersonalizer.check();
			//update();
        }


		void AnsurPersonalizing::update() {
			m_listmodel->clear();
			std::vector<std::string> listing = myANSURpersonalizer.getListANSURSection();
			m_listmodel->construct(listing);
			//std::cout << " send emit" << std::endl;
			//emit this->BodySectionChanged();
			myANSURpersonalizer.computeBodySection();
			myANSURpersonalizer.computeControlPoints();
			displayBodySections();
			//displayBodySectionsControlPoints();
			display.Refresh();
			//display.addActorToScene(display.sectionframe, "bodysectionframe");
		}

		void AnsurPersonalizing::update(std::string const& sectionname) {
			if (!m_setcurrent) {
				myANSURpersonalizer.computeBodySection(m_current);
				myANSURpersonalizer.computeControlPoints(m_current);
				displayBodySections();
				setCurrent(QString::fromStdString(sectionname));
			}
		}

        void AnsurPersonalizing::importAnsurSection(QUrl filename){
			Context::instance().setBusy();
			importAnsurSectionfile(filename.toLocalFile().toStdString());
			this->BodySectionChanged();
			Context::instance().setNotBusy();

            //shortcut
			//Context::instance().setOperationSignals(false, false, false);
			//setOperationSignals(false, true);
			//Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &AnsurPersonalizing::importAnsurSectionfile, filename.toLocalFile().toStdString()));
        }

		void AnsurPersonalizing::importAnsurSectionfile(std::string const& filename) {
            pInfo() << START << "Read ANSUR section file";
			try {
				myANSURpersonalizer.readANSUR_section(filename);

				std::vector<std::string> listing = myANSURpersonalizer.getListANSURSection();
				std::string msg;
				msg = listing[0];
				for (size_t n = 1; n < listing.size(); ++n)
				    msg = msg + " - " + listing[n];
				pInfo() << INFO << "Determine ANSUR section : " << msg;
				update();

				////determine value of ANSUR dim
				//std::vector<std::string> listingdim = myANSURpersonalizer.getListANSURdimension();
				//std::string msgdim;
				//msgdim = listingdim[0];
				//for (size_t n = 1; n < listingdim.size(); ++n)
				//	msgdim = msgdim + " - " + listingdim[n];
				//pInfo() << INFO << "Determine ANSUR dimensions : " << msgdim;
				//myANSURpersonalizer.computeDimensions();

				pInfo() << DONE;
			}
			catch (std::exception const& e) {
				pCritical() << e.what();
			}
		}

		void AnsurPersonalizing::displayBodySections() {
			// display of VTK to generate contour of intersections
			std::vector<std::string> listBodySections = myANSURpersonalizer.getListANSURSection();
			for (auto const& cur : listBodySections) {
				std::map<std::string, vtkSmartPointer<vtkCutter>>& cutters = myANSURpersonalizer.getBodySection(cur).getBodySectionCutters();
				for (auto const& cutter : cutters)
					display.AddVtkPointSet(cutter.second->GetOutput(), cur);
			}
		}

		//void AnsurPersonalizing::displayBodySectionsControlPoints() {
		//	//std::vector<std::string> listdim = myANSURpersonalizer.getListANSURSection();
		//	//for (auto const& cur : listdim) {
		//	//	std::vector<hbm::Coord> const& controlpoints = myANSURpersonalizer.getANSURcontrolpoints(cur);
		//	//	vtkSmartPointer<vtkUnstructuredGrid> controlpointsVTK = vtkSmartPointer<vtkUnstructuredGrid>::New();
		//	//	controlpointsVTK->Allocate();
		//	//	vtkIdType list[100];
		//	//	for (auto n = 1; n < controlpoints.size(); ++n) {
		//	//		list[0] = 0;
		//	//		list[1] = n;
		//	//		controlpointsVTK->InsertNextCell(VTK_LINE, 2, list);
		//	//	}
		//	//	vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
		//	//	points->SetNumberOfPoints(controlpoints.size());
		//	//	for (auto n = 0; n < controlpoints.size(); ++n)
		//	//		points->SetPoint(n, controlpoints[n][0], controlpoints[n][1], controlpoints[n][2]);
		//	//	controlpointsVTK->SetPoints(points);
		//	//	//
		//	//	display.AddVtkPointSet(controlpointsVTK, cur);
		//	//}
		//}


		ListBodySection* AnsurPersonalizing::getModel()  {
			return m_listmodel;
		}

        //QStringList AnsurPersonalizing::getSkinRegion() {
        //    return m_listSkinRegion;
        //}

		void AnsurPersonalizing::setCurrent(QString sectionname) {
			m_setcurrent = true;
			//std::cout << "current changed " << m_current << " to " << sectionname.toStdString() << std::endl;
			display.SetObjectColor(m_current, 1, 1, 1);
			m_current = sectionname.toStdString();
			display.SetObjectColor(m_current, 1, 0, 0);
            updateDisplayCurrent();
			emit currentSectionChanged();
			m_setcurrent = false;
		}

		void AnsurPersonalizing::setOperationSignals(bool model, bool bodysection) {
			if (model)
				connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &AnsurPersonalizing::modelChanged);
			if (bodysection)
				connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &AnsurPersonalizing::BodySectionChanged);

		}

		bool AnsurPersonalizing::optionCenter() const  {
            if (m_current.size() > 0) {
                //std::cout << "get option center : " << m_current  << " " << myANSURpersonalizer.getBodySection(m_current).hasControlPointatCenter() << std::endl;
                return myANSURpersonalizer.getBodySection(m_current).hasControlPointatCenter();
            }
			else return false;
		}

		void AnsurPersonalizing::setOptionCenter(const QVariant &value) {
            if (m_current.size() > 0) {
                //std::cout << "new option center : " << value.toBool() << std::endl;
                myANSURpersonalizer.getBodySection(m_current).setControlPointatCenter(value.toBool());
                //std::cout << "check option center : " << m_current << " " << myANSURpersonalizer.getBodySection(m_current).hasControlPointatCenter() << std::endl;
                updateBodySectioncontrolPoints();
            }
		}

        bool AnsurPersonalizing::optionMinMaxWidth() const  {
            if (m_current.size() > 0) {
                return myANSURpersonalizer.getBodySection(m_current).hasControlPointatMinMaxWidth();
            }
            else return false;
        }

        void AnsurPersonalizing::setOptionMinMaxWidth(const QVariant &value) {
            if (m_current.size() > 0) {
                myANSURpersonalizer.getBodySection(m_current).setControlPointatMinMaxWidth(value.toBool());
                updateBodySectioncontrolPoints();
            }
        }
        
        bool AnsurPersonalizing::optionMinMaxDepth() const  {
            if (m_current.size() > 0) {
                return myANSURpersonalizer.getBodySection(m_current).hasControlPointatMinMaxDepth();
            }
            else return false;
        }

        void AnsurPersonalizing::setOptionMinMaxDepth(const QVariant &value) {
            if (m_current.size() > 0) {
                myANSURpersonalizer.getBodySection(m_current).setControlPointatMinMaxDepth(value.toBool());
                updateBodySectioncontrolPoints();
            }
        }

        QString AnsurPersonalizing::optionPosition() const  {
            if (m_current.size() > 0) {
                QString strvalues = angularPositiontoQstring(myANSURpersonalizer.getBodySection(m_current).getcontrolPointsPosition());
                return strvalues;
            }
            else return false;
        }

        void AnsurPersonalizing::setOptionPosition(const QString &value) {
            if (m_current.size() > 0) {
                std::vector<double> newpos = angularPositiontoQstring(value);
                myANSURpersonalizer.getBodySection(m_current).setcontrolPointsPosition(newpos);
                updateBodySectioncontrolPoints();
            }
        }

        QString AnsurPersonalizing::skinRegion() const  {
            if (m_current.size() > 0) {
                //return m_listSkinRegion.indexOf(QString::fromStdString(myANSURpersonalizer.getBodySection(m_current).getSkinRegion()));
                return QString::fromStdString(myANSURpersonalizer.getBodySection(m_current).getSkinRegion());
            }
			else return "";
        }

		void AnsurPersonalizing::setSkinRegion(const QString &value) {
            if (m_current.size() > 0) {
				myANSURpersonalizer.getBodySection(m_current).setSkinRegion(value.toStdString());
				update(m_current);
            }
        }


        void AnsurPersonalizing::updateBodySectioncontrolPoints() {
			//std::cout << "updating control points : "  << std::endl;
            if (m_current.size() > 0) {
                myANSURpersonalizer.computeControlPoints(m_current);
                updateDisplayCurrent();
            }
		}

		void AnsurPersonalizing::updateDisplayCurrent() {
			//std::cout << "updating display : " << std::endl;
			//display
			display.Refresh();
			// display section frame
			if (m_current.size() > 0) {
				ANSUR_section& current = myANSURpersonalizer.getBodySection(m_current);
				vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
				double const* tmp = current.getMatrix();
				double tmp_transpose[16];
				for (int i = 0; i < 4; ++i) {
					for (int j = 0; j < 4; ++j) {
						double value = tmp[i + j * 4];
						tmp_transpose[j + i * 4] = value;
					}
				}
				transform->SetMatrix(tmp_transpose);
				display.sectionframe->SetUserTransform(transform);
				display.addActorToScene(display.sectionframe, "bodysectionframe");
				// display control points
				std::vector<hbm::Coord> const& points = current.getControlPoints();
				//std::cout << "nb control points : " << points.size() << std::endl;
				for (auto const& cur : points)
					Draw_point(display.getRender(), cur[0], cur[1], cur[2], 5);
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



    }

}
