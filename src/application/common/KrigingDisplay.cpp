#include "KrigingDisplay.h"

#include "hbm/types.h"

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"

#include <vtkSmartPointer.h>
#include <vtkPointData.h>

namespace piper {
    namespace kriging {

        KrigingDisplay::KrigingDisplay()
            :m_kriging(nullptr)
            , m_display(nullptr)
        {}


        void KrigingDisplay::init(KrigingPiperInterface* kriging, piper::VtkDisplay* display)
        {
            m_kriging = kriging;
            m_display = display;
        }

        KrigingDisplay::~KrigingDisplay() {
            deleteModuleActors();
        }

        void KrigingDisplay::reset()
        {
            deleteModuleActors();
            m_previewValid = false;
        }
        
        void KrigingDisplay::deleteModuleActors() {
            for (auto const& cur : drawnControlPointsSource) {
                m_display->RemoveActor(cur);
            }
            drawnControlPointsSource.clear();
            for (auto const& cur : drawnControlPointsTarget) {
                m_display->RemoveActor(cur);
            }
            drawnControlPointsTarget.clear();
            m_display->RemoveActor(previewMeshName);
            m_previewValid = false;
        }

        void KrigingDisplay::displayControlPointsSource(std::string const& setname, bool const& visible, bool refreshDisplay) {
            if (!m_display->HasActor("cpsource_" + setname)){
                piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                piper::hbm::Metadata const& metadata = Context::instance().project().model().metadata();
                //
                if (metadata.hasInteractionControlPoint(setname)) {
                    std::vector<Coord> curvcoord;
                    metadata.interactionControlPoint(setname).getCoordControlPoint(fem, curvcoord);
                    // create a vtk polydata for cotrol points
                    vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
                    vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
                    controlPointPoints->Allocate(curvcoord.size());
                    controlPointMesh->SetPoints(controlPointPoints);
                    for (auto const& cur : curvcoord)
                        controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
                    std::string name = "cpsource_" + setname;
                    drawnControlPointsSource.push_back(name);

                    m_display->AddGroupOfPoints(controlPointMesh, name, false, m_display->POINTHIGHLIGHT_RADIUS, "",
                        DISPLAY_MODE::ENTITIES | DISPLAY_MODE::FULL_MESH | DISPLAY_MODE::POINTS, false, false);
                    Context::instance().display().SetObjectColor(name, 224.0 / 255.0, 138.0 / 255.0, 44.0 / 255.0);
                    m_display->SetActorVisible(name, true);
                }
            }
            m_display->SetActorVisible("cpsource_" + setname, visible);
            if (refreshDisplay)
                m_display->Refresh();
        }

        void KrigingDisplay::displayControlPointsTarget(std::string const& setname, bool const& visible, bool refreshDisplay) {
            m_display->RemoveActor("cptarget_" + setname);

            piper::hbm::TargetList const& target = Context::instance().project().target();

            for (auto const& cur : target.controlPoint) {
                if (cur.name() == setname) {
                    VCoord const& curvcoord = cur.value();
                    // create a vtk polydata for cotrol points
                    vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
                    vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
                    controlPointPoints->Allocate(curvcoord.size());
                    controlPointMesh->SetPoints(controlPointPoints);
                    for (auto const& cur : curvcoord)
                        controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
                    std::string name = "cptarget_" + setname;
                    drawnControlPointsSource.push_back(name);

                    m_display->AddGroupOfPoints(controlPointMesh, name, false, m_display->POINTHIGHLIGHT_RADIUS, "",
                        DISPLAY_MODE::ENTITIES | DISPLAY_MODE::FULL_MESH | DISPLAY_MODE::POINTS, false, false);
                    Context::instance().display().SetObjectColor(name, 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                    m_display->SetActorVisible(name, true);
                    break;
                }
            }
            m_display->SetActorVisible("cptarget_" + setname, visible);
            if (refreshDisplay)
                m_display->Refresh();
        }

        void KrigingDisplay::initPreview() {
            //look for entity skin(s)
            vtkSmartPointer<vtkPolyData> skin = Context::instance().project().model().fem().getFEModelVTK()->getSkin(false,
                Context::instance().project().model().metadata().entities(), Context::instance().project().model().fem());
            if (skin->GetNumberOfPoints() == 0) {
                pCritical() << "No skins entities are defined in the current model: it is not possible to generate the preview of the deformation.";
                return;
            }
            // get copy of nodes that define entities skin(s)
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skin->GetPointData()->GetArray("nid"));
            bool isMeshDefIndex = Context::instance().project().model().fem().setMeshDef_NID();
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++) // for each node in the vtk representation
            {
                NodePtr n = std::make_shared<Node>();
                n->setId(i);
                Coord c = Context::instance().project().model().fem().get<hbm::Node>(nid->GetValue(i))->get();
                n->setCoord(c[0], c[1], c[2]);
                preview_source.setEntity(n);
            }
            if (isMeshDefIndex)
                Context::instance().project().model().fem().setMeshDef_INDEX();
            // add preview models as non persistent actors
            m_display->AddVtkPointSet(skin, previewMeshName, false, DISPLAY_MODE::ALL, false, true);
            m_display->SetActorVisible(previewMeshName, false);
            // change color and opacity
            m_display->SetObjectColor(previewMeshName, 1, 0, 0, 0.5);
            m_previewValid = true;
            m_display->Refresh();
        }

        void KrigingDisplay::setPreviewValid(bool valid)
        {
            m_previewValid = valid;
        }

        void KrigingDisplay::updatePreview() {
            if (!m_previewValid)
            {
                if (Context::instance().hasModel() && m_kriging != nullptr) 
                {
                    if (!m_display->HasActor(previewMeshName))
                        initPreview();

                    m_kriging->applyDeformation(preview_source, &preview_target);
                    vtkSmartPointer<vtkPolyData> skin = Context::instance().project().model().fem().getFEModelVTK()->getSkin(false,
                        Context::instance().project().model().metadata().entities(), Context::instance().project().model().fem());
                    vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skin->GetPointData()->GetArray("nid"));

                    for (vtkIdType i = 0; i < skin->GetNumberOfPoints(); i++) // for each node in the vtk representation of skin
                    {
                        NodePtr node = preview_target.getEntity(i);
                        if (node != nullptr) {
                            skin->GetPoints()->SetPoint(i, node->getCoordX(), node->getCoordY(), node->getCoordZ());
                        }
                    }
                    skin->Modified();
                    m_display->SetActorVisible(previewMeshName, true);
                    m_previewValid = true;
                    m_display->Render();
                }
            }
        }

        void KrigingDisplay::visiblePreview(bool const& visible, bool refreshDisplay) {
            if (visible && !m_previewValid)
                updatePreview();
            else
            {
                m_display->SetActorVisible(previewMeshName, visible);
            }
            if (refreshDisplay)
                m_display->Refresh();
        }
    }
}
