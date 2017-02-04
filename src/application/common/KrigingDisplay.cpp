#include "KrigingDisplay.h"

#include "hbm/types.h"

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"

#include <vtkIntArray.h>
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
            for (auto const& cur : m_preview)
                m_display->RemoveActor(cur.first);
            m_preview.clear();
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
            m_preview.clear();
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
            hbm::VId skinnodeids;
            for (auto const& cur : listskins) {
                hbm::VId curskinnodeids = Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem());
                skinnodeids.insert(skinnodeids.end(), curskinnodeids.begin(), curskinnodeids.end());
            }
            //get unique node ids
            hbm::SId s(skinnodeids.begin(), skinnodeids.end());
            skinnodeids.assign(s.begin(), s.end());
            // get copy of nodes that define entities skin(s)
            for (auto const& cur : skinnodeids) {
                hbm::NodePtr nd(new hbm::Node(*Context::instance().project().model().fem().get<hbm::Node>(cur)));
                preview_source.setEntity(hbm::NodePtr(nd));
            }
            preview_target = hbm::Nodes(preview_source);
            // extract VTK mesh entities to display them
            for (auto const& cur : listskins) {
                vtkSmartPointer<vtkPolyData> curentity = vtkSmartPointer<vtkPolyData>::New();
                curentity->DeepCopy(Context::instance().project().model().fem().getFEModelVTK()->getEntity2DElements(cur));
                if (curentity == nullptr)
                    pWarning() << "Missing mesh display for entity: " << cur << ".";
                std::string name("preview_" + cur);
                m_preview[name] = curentity;
                // add preview models as non persistent actors
                m_display->AddVtkPointSet(curentity, name, false, DISPLAY_MODE::ALL, false, true);
                m_display->SetActorVisible(name, false);
                // change color and opacity
                m_display->SetObjectColor(name, 1, 0, 0, 0.5);
            }
            m_previewValid = true;
        }

        void KrigingDisplay::setPreviewValid(bool valid)
        {
            m_previewValid = valid;
        }

        void KrigingDisplay::updatePreview() {
            if (!m_previewValid)
            {
                if (Context::instance().hasModel() && m_kriging != nullptr) {
                    if (m_preview.size() == 0) {
                        initPreview();
                    }
                    preview_target = hbm::Nodes(preview_source);
                    m_kriging->applyDeformation(preview_source, &preview_target);
                    for (auto & cur : m_preview) {
                        vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(cur.second->GetPointData()->GetArray("nid"));
                        bool isMeshDefIndex = Context::instance().project().model().fem().getMeshDefType() == hbm::MeshDefType::INDEX;
                        for (int i = 0; i < nid->GetNumberOfTuples(); i++) // for each node in the vtk representation
                        {
                            int feNodeId = isMeshDefIndex ? i : nid->GetValue(i);
                            if (preview_target.getEntity(feNodeId) != nullptr) {
                                cur.second->GetPoints()->SetPoint(i, preview_target.getEntity(feNodeId)->getCoordX(), preview_target.getEntity(feNodeId)->getCoordY(), preview_target.getEntity(feNodeId)->getCoordZ());
                            }
                        }
                        // add preview models as non persistent actors
                        m_display->SetActorVisible(cur.first, true);
                    }
                    m_previewValid = true;
                    m_display->Refresh();
                }
            }
        }

        void KrigingDisplay::visiblePreview(bool const& visible, bool refreshDisplay) {
            if (visible && !m_previewValid)
                updatePreview();
            else
            {
                for (auto const& cur : m_preview)
                    m_display->SetActorVisible(cur.first, visible);
            }
            if (refreshDisplay)
                m_display->Refresh();
        }
    }
}
