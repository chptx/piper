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


		AnsurPersonalizing::AnsurPersonalizing()
			: display("ansurDisplay")
			, myANSURpersonalizer(Context::instance().project().model())
			, m_listmodel(new ListBodySection())
        {
			connect(&Context::instance(), &Context::modelChanged, this, &AnsurPersonalizing::init);
            connect(this, &AnsurPersonalizing::modelChanged, &Context::instance(), &Context::modelChanged);
			connect(this, &AnsurPersonalizing::optionCenterChanged, this, &AnsurPersonalizing::updateBodySectioncontrolPoints);
			connect(this, &AnsurPersonalizing::controlPointsChanged, this, &AnsurPersonalizing::updateDisplayCurrent);
		}

        AnsurPersonalizing::~AnsurPersonalizing() {
			m_listmodel->clear();
			delete m_listmodel;
        }



        void AnsurPersonalizing::init() {
			m_listmodel->clear();
			myANSURpersonalizer.clear();
			myANSURpersonalizer.setModel(Context::instance().project().model());
			myANSURpersonalizer.setModel(Context::instance().project().model());
			// get bodysection description in context TODO EJ
			myANSURpersonalizer.check();
			update();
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
			display.addActorToScene(display.sectionframe, "bodysectionframe");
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
				std::vector<vtkSmartPointer<vtkCutter>> cutters = myANSURpersonalizer.getBodySection(cur).getBodySectionCutters();
				for (auto const& cutter : cutters)
					display.AddVtkPointSet(cutter->GetOutput(), cur);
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

		void AnsurPersonalizing::setCurrent(QString sectionname) {
			std::cout << "current changed " << m_current << " to " << sectionname.toStdString() << std::endl;
			display.SetObjectColor(m_current, 1, 1, 1);
			m_current = sectionname.toStdString();
			display.SetObjectColor(m_current, 1, 0, 0);
			emit optionCenterChanged();
			updateDisplayCurrent();
		}

		void AnsurPersonalizing::setOperationSignals(bool model, bool bodysection) {
			if (model)
				connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &AnsurPersonalizing::modelChanged);
			if (bodysection)
				connect(&Context::instance().operationWatcher(), &QFutureWatcher<void>::finished, this, &AnsurPersonalizing::BodySectionChanged);

		}

		bool AnsurPersonalizing::optionCenter() const  {
			if (m_current.size() > 0)
				return myANSURpersonalizer.getBodySection(m_current).hasControlPointatCenter();
			else return false;
		}

		void AnsurPersonalizing::setOptionCenter(const QVariant &value) {
			std::cout << "new option center : " << value.toBool() << std::endl;
			myANSURpersonalizer.getBodySection(m_current).setControlPointatCenter(value.toBool());
			emit optionCenterChanged();
		}

		void AnsurPersonalizing::updateBodySectioncontrolPoints() {
			std::cout << "updating control points : "  << std::endl;
			if (m_current.size() > 0)
				myANSURpersonalizer.computeControlPoints(m_current);
			emit controlPointsChanged();
		}

		void AnsurPersonalizing::updateDisplayCurrent() {
			std::cout << "updating display : " << std::endl;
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
				std::cout << "nb control points : " << points.size() << std::endl;
				for (auto const& cur : points)
					Draw_point(display.getRender(), cur[0], cur[1], cur[2], 5);
			}
		}


    }

}
