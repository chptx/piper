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
using namespace hbm;

namespace piper {
    using namespace hbm;

    namespace AnsurPersonalizing {

		void AnsurDisplay::loadContextData() {
			this->createActorsEnvEntitybasedContextHBM();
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
			for (auto it = map->begin(); it != map->end(); it++)
			{
				AddVtkPointSet(it->second, it->first, DISPLAY_MODE::ENTITIES);
				if (anatomydb::getReferenceName(it->first) == "Skin")
					SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.2);
				else
					SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);

			}
			pInfo() << DONE;
		}

		AnsurPersonalizing::AnsurPersonalizing() : display("ansurDisplay")
        {
            connect(&Context::instance(), &Context::modelChanged, this, &AnsurPersonalizing::computeSections);
            connect(this, &AnsurPersonalizing::modelChanged, &Context::instance(), &Context::modelChanged);
        }

        AnsurPersonalizing::~AnsurPersonalizing() {
        }



        void AnsurPersonalizing::computeSections()
        {
        }



        void AnsurPersonalizing::importAnsurSection(QUrl filename){
            //shortcut
            HumanBodyModel& hbmref = Context::instance().project().model();
			Context::instance().setOperationSignals(false, false, false);
			Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &AnsurPersonalizing::importAnsurSectionfile, filename.toLocalFile().toStdString()));

        }

		void AnsurPersonalizing::importAnsurSectionfile(std::string const& filename) {
			//shortcut
			HumanBodyModel& hbmref = Context::instance().project().model();
			pInfo() << START << "Read ANSUR section file";
			try {
				//myANSURpersonalizer.readANSUR_section(filename.toLocalFile().toStdString());
				myANSURpersonalizer.readANSUR_section(filename);
				std::vector<std::string> listing = myANSURpersonalizer.getListANSURSection();
				std::string msg;
				msg = listing[0];
				for (size_t n = 1; n < listing.size(); ++n)
				    msg = msg + " - " + listing[n];
				pInfo() << INFO << "Determine ANSUR section : " << msg;
				myANSURpersonalizer.defineSections(hbmref);
				displayDimensions();
				display.Refresh();

				//determine value of ANSUR dim
				std::vector<std::string> listingdim = myANSURpersonalizer.getListANSURdimension();
				std::string msgdim;
				msgdim = listingdim[0];
				for (size_t n = 1; n < listingdim.size(); ++n)
					msgdim = msgdim + " - " + listingdim[n];
				pInfo() << INFO << "Determine ANSUR dimensions : " << msgdim;
				myANSURpersonalizer.computeDimensions();

				pInfo() << DONE;

			}
			catch (std::exception const& e) {
				pCritical() << e.what();
			}
		}

		void AnsurPersonalizing::displayDimensions() {
			std::vector<std::string> listdim = myANSURpersonalizer.getListANSURSection();
			for (auto const& cur : listdim) {
				std::vector<hbm::Coord> const& controlpoints = myANSURpersonalizer.getANSURcontrolpoints(cur);
				vtkSmartPointer<vtkUnstructuredGrid> controlpointsVTK = vtkSmartPointer<vtkUnstructuredGrid>::New();
				controlpointsVTK->Allocate();
				vtkIdType list[100];
				for (auto n = 1; n < controlpoints.size(); ++n) {
					list[0] = 0;
					list[1] = n;
					controlpointsVTK->InsertNextCell(VTK_LINE, 2, list);
				}
				vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
				points->SetNumberOfPoints(controlpoints.size());
				for (auto n = 0; n < controlpoints.size(); ++n)
					points->SetPoint(n, controlpoints[n][0], controlpoints[n][1], controlpoints[n][2]);
				controlpointsVTK->SetPoints(points);
				//
				display.AddVtkPointSet(controlpointsVTK, cur);
			}	
		}



    }

}
