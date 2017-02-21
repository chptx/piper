#include "KrigingDisplay.h"

#include "hbm/types.h"

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"

#include <vtkSmartPointer.h>
#include <vtkPointData.h>
#include <vtkAppendFilter.h>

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
        }
        
        void KrigingDisplay::deleteModuleActors() {
            Context::instance().display().RemoveNonpersistentActors();
            drawnControlPointsSource.clear();
            drawnControlPointsTarget.clear();
            m_display->RemoveActor(previewMeshName);
            m_TargetAssoMesh.clear();
            m_previewValid = false;
        }

        void KrigingDisplay::displayControlPointsSource(std::string const& setname, bool const& visible, bool refreshDisplay) {
            if (!m_display->HasActor("cpsource_" + setname)){
                piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                piper::hbm::Metadata metadata = Context::instance().project().model().metadata();
                //
                if (metadata.hasInteractionControlPoint(setname)) 
                {
                    // create a vtk polydata for cotrol points
                    vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
                    vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
                    controlPointMesh->SetPoints(controlPointPoints);
                    // concatenate all subsets of the set
                    InteractionControlPointSet &s = metadata.interactionControlPoints().at(setname);
                    for (auto const& subset : s)
                    {
                        std::vector<Coord> curvcoord;
                        subset.second.getCoordControlPoint(fem, curvcoord);
                        for (auto const& cur : curvcoord)
                            controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
                    }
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

        void KrigingDisplay::HighlightControlPointsSource(std::string const& setname, bool refreshDisplay) {
            // reset color
            if (drawnControlPointsSource.size() > 0) {
                piper::hbm::FEModel const& fem = Context::instance().project().model().fem();
                for (auto const& curset : drawnControlPointsSource)  {
                    Context::instance().display().SetObjectColor(curset, 224.0 / 255.0, 138.0 / 255.0, 44.0 / 255.0);
                }
                //set curretn in red
                Context::instance().display().SetObjectColor("cpsource_" + setname, 1, 0, 0);
            }
            if (refreshDisplay)
                m_display->Refresh();
        }

        void KrigingDisplay::HighlightControlPointsTarget(std::string const& setname, bool refreshDisplay, std::string const& sourceasso) {
            // reset color
            if (drawnControlPointsTarget.size() > 0) {
                for (auto const& curset : drawnControlPointsTarget)  {
                    Context::instance().display().SetObjectColor(curset, 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                }
                //set curretn in red
                Context::instance().display().SetObjectColor("cptarget_" + setname, 0, 1, 0);
                if (sourceasso.size() > 0) {
                    if (m_TargetAssoMesh.find(setname) == m_TargetAssoMesh.end()) {
                        size_t n_target, n_source;
                        n_target = m_TargetPointsMesh["cptarget_" + setname]->GetPoints()->GetNumberOfPoints();
                        n_source = m_ControlPointsMesh["cpsource_" + sourceasso]->GetPoints()->GetNumberOfPoints();
                        size_t n_points = std::min(n_target, n_source);
                        vtkSmartPointer<vtkAppendFilter> appendFilter = vtkSmartPointer<vtkAppendFilter>::New();
                        appendFilter->AddInputData(m_ControlPointsMesh["cpsource_" + sourceasso]);
                        appendFilter->AddInputData(m_TargetPointsMesh["cptarget_" + setname]);
                        appendFilter->Update();
                        vtkSmartPointer<vtkUnstructuredGrid> assoMesh = appendFilter->GetOutput();
                        vtkIdType list[8];
                        for (size_t n = 0; n < n_points; n++) {
                            list[0] = n;
                            list[1] = n + n_source;
                            assoMesh->InsertNextCell(VTK_LINE, 2, list);
                        }
                        m_TargetAssoMesh[setname] = assoMesh;
                        Context::instance().display().AddVtkPointSet(m_TargetAssoMesh[setname], "Asso_" + setname,
                            false, DISPLAY_MODE::ALL, false, false);
                        Context::instance().display().SetObjectColor("Asso_" + setname, 255.0 / 255.0, 255.0 / 255.0, 0.0 / 255.0);
                    }
                }
            }
            m_display->SetActorVisible("Asso_" + setname, true);
            if (refreshDisplay)
                m_display->Refresh();
        }

        void KrigingDisplay::displayControlPointsTarget(std::string const& setname, bool const& visible, bool refreshDisplay) 
        {
            std::string name = "cptarget_" + setname;
            m_display->RemoveActor(name);

            piper::hbm::TargetList const& target = Context::instance().project().target();

            // create a vtk polydata for cotrol points
            vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
            vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
            controlPointMesh->SetPoints(controlPointPoints);

            for (auto const& cur : target.controlPoint) 
            {
                // if the target is made of multiple subsets, the setname will be only a prefix of the target name -> check prefix, if it matches, append it to the mesh
                if (setname.length() <= cur.name().length())
                {
                    auto prefix = std::mismatch(setname.begin(), setname.end(), cur.name().begin());
                    if (prefix.first == setname.end()) {
                        VCoord const& curvcoord = cur.value();
                        for (auto const& cur : curvcoord)
                            controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
                    }
                }
            }
            if (controlPointPoints->GetNumberOfPoints() > 0)
            {
                drawnControlPointsTarget.push_back(name);
                m_TargetPointsMesh[name] = controlPointMesh;
                m_display->AddGroupOfPoints(controlPointMesh, name, false, m_display->POINTHIGHLIGHT_RADIUS, "",
                    DISPLAY_MODE::ENTITIES | DISPLAY_MODE::FULL_MESH | DISPLAY_MODE::POINTS, false, false);
                Context::instance().display().SetObjectColor(name, 30.0 / 255.0, 179.0 / 255.0, 238.0 / 255.0);
                m_display->SetActorVisible(name, true);
            }
            m_display->SetActorVisible("cptarget_" + setname, visible);
            if (refreshDisplay)
                m_display->Refresh();
        }

        void KrigingDisplay::initPreview() {
            //look for entity skin(s)
            vtkSmartPointer<vtkPolyData> skin = Context::instance().project().model().fem().getFEModelVTK()->getSkin(false,
                Context::instance().project().model().metadata().entities(), Context::instance().project().model().fem());
            m_skinPreview = vtkSmartPointer<vtkPolyData>::New();
            m_skinPreview->DeepCopy(skin); // make a copy of the skin so that we can freely deform it
            if (skin->GetNumberOfPoints() == 0) {
                pCritical() << "No skins entities are defined in the current model: it is not possible to generate the preview of the deformation.";
                return;
            }
            preview_source.clear();
            // get copy of nodes that define entities skin(s)
            for (vtkIdType i = 0; i < skin->GetNumberOfPoints(); i++) // for each node in the vtk representation
            {
                NodePtr n = std::make_shared<Node>();
                double *c = skin->GetPoint(i);
                n->setCoord(c[0], c[1], c[2]);
                preview_source.setEntity(n);
            }
            preview_target = hbm::Nodes(preview_source);
            // add preview models as non persistent actors
            m_display->AddVtkPointSet(m_skinPreview, previewMeshName, false, DISPLAY_MODE::ALL, false, true);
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
                    vtkIdType i = 0;
                    for (NodePtr node : preview_target) // for each node in the vtk representation of skin
                        m_skinPreview->GetPoints()->SetPoint(i++, node->getCoordX(), node->getCoordY(), node->getCoordZ());

                    m_skinPreview->Modified();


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
