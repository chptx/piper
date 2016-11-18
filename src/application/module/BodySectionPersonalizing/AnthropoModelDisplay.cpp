#include "AnthropoModelDisplay.h"

#include "hbm/types.h"

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"

#include <vtkIntArray.h>
#include <vtkSmartPointer.h>
#include <vtkPointData.h>

namespace piper {
    namespace anthropometricmodel {


        AnthropoModelDisplay::AnthropoModelDisplay()
            : m_anthropomodel(Context::instance().project().anthropoModel())
            , m_display(Context::instance().display())
        {
        }

        AnthropoModelDisplay::~AnthropoModelDisplay() {
            deleteModuleActors();
        }

        void AnthropoModelDisplay::deleteModuleActors() {
            for (auto const& cur : drawnSection)
                m_display.RemoveActor(cur);
            drawnSection.clear();
            for (auto const& cur : drawnSectionTarget)
                m_display.RemoveActor(cur);
            drawnSectionTarget.clear();
            for (auto const& cur : drawnControlPointsSource) {
                m_display.RemoveActor(cur);
            }
            drawnControlPointsSource.clear();
            for (auto const& cur : drawnControlPointsTarget) {
                m_display.RemoveActor(cur);
            }
            drawnControlPointsTarget.clear();
            for (auto const& cur : drawnControlPointsHeightSource)
                m_display.RemoveActor(cur);
            drawnControlPointsHeightTarget.clear();
            for (auto const& cur : drawnControlPointsHeightTarget)
                m_display.RemoveActor(cur);
            drawnControlPointsHeightTarget.clear();
            for (auto const& cur : m_preview)
                m_display.RemoveActor(cur.first);
        }

        void AnthropoModelDisplay::displaySource(bool const& visible, bool refreshDisplay) {
            if (!visible) {
                for (auto const& cur : drawnSection)
                    m_display.RemoveActor(cur);
                drawnSection.clear();
            }
            else {
                displaySource(false, false);
                std::vector<std::string> listBodysections = m_anthropomodel.listAnthropoBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        vtkSmartPointer<vtkCutter>const & cutter = m_anthropomodel.getBodySectioncontour(cur);
                        if (m_anthropomodel.getAnthropoBodySection(cur).isContourDefined() > 0) {
                            std::string nameactor = "section" + cur;
                            m_display.AddVtkPointSet(cutter->GetOutput(), nameactor, false, DISPLAY_MODE::ALL, false, false);
                            drawnSection.push_back(nameactor);
                        }
                    }
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
        }

        void AnthropoModelDisplay::displayTarget(bool const& visible, bool refreshDisplay) {
            //if (!visible) {
            //    for (auto const& cur : drawnSectionTarget)
            //        m_display.RemoveActor(cur);
            //    drawnSectionTarget.clear();
            //}
            //else {
            //    displayTarget(false, false);
            //    VtkDisplayHighlighters drawer;
            //    std::vector<std::string> listtarget = m_anthropomodel.getListTargets();
            //    if (listtarget.size() > 0) {
            //        for (auto const& cur : listtarget) {
            //            if (m_anthropomodel.getBodySectionTarget(cur).isDefined()) {
            //                Eigen::Matrix3Xd const& curcontour = m_anthropomodel.getBodySectionTarget(cur).getContour();
            //                vtkSmartPointer<vtkPolyData> vtkcontour = vtkSmartPointer<vtkPolyData>::New();
            //                vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
            //                vtkcontour->Allocate();
            //                vtkcontour->SetPoints(points);
            //                vtkcontour->GetPoints()->SetNumberOfPoints(curcontour.cols());
            //                vtkIdType list[2];
            //                for (int n = 0; n < curcontour.cols(); ++n) {
            //                    vtkcontour->GetPoints()->SetPoint(n, curcontour.col(n)[0], curcontour.col(n)[1], curcontour.col(n)[2]);
            //                }
            //                // insert elements 1D
            //                for (auto n = 0; n < curcontour.cols() - 1; ++n) {
            //                    list[0] = n; list[1] = n + 1;
            //                    vtkcontour->InsertNextCell(VTK_LINE, 2, list);
            //                }
            //                list[0] = curcontour.cols() - 1; list[1] = 0;
            //                vtkcontour->InsertNextCell(VTK_LINE, 2, list);

            //                //drawnContourTarget[cur]->GetProperty()->SetDiffuseColor(0, 204, 255);
            //                std::string nameactor = "sectiontarget" + cur;
            //                m_display.AddActor(drawer.polyLine(vtkcontour->GetPoints()), nameactor, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
            //                drawnSectionTarget.push_back(nameactor);
            //                m_display.SetObjectColor(nameactor, BODYSEC_COLOR_TARGET);
            //            }
            //        }
            //    }
            //}
            //if (refreshDisplay)
            //    m_display.Refresh();
        }

        void AnthropoModelDisplay::displayControlPointsSource(bool const& visible, bool refreshDisplay) {
            if (!visible) {
                for (auto const& cur : drawnControlPointsSource) {
                    m_display.RemoveActor(cur);
                }
                drawnControlPointsSource.clear();
            }
            else {
                displayControlPointsSource(false, false);
                VtkDisplayHighlighters drawer;
                std::vector<std::string> listBodysections = m_anthropomodel.listAnthropoBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        piper::hbm::VCoord const& vcoord = m_anthropomodel.getAnthropoBodySection(cur).getControlPoints();
                        if (vcoord.size() > 0) {
                            // create a vtk polydata for cotrol points
                            vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
                            vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
                            controlPointPoints->Allocate(vcoord.size());
                            controlPointMesh->SetPoints(controlPointPoints);
                            for (auto const& cur : vcoord)
                                controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
                            std::string nameactor = "controlpoints_" + cur;
                            drawnControlPointsSource.push_back(nameactor);
                            m_display.AddGroupOfPoints(controlPointMesh, nameactor, false, "", DISPLAY_MODE::ALL,
                                SPHERE_SIZE, false, false);
                        }
                    }
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
        }

        void AnthropoModelDisplay::displayControlPointsTarget(bool const& visible, bool refreshDisplay) {
        //    if (!visible) {
        //        for (auto const& cur : drawnControlPointsTarget) {
        //            m_display.RemoveActor(cur);
        //        }
        //        drawnControlPointsTarget.clear();
        //    }
        //    else {
        //        displayControlPointsTarget(false, false);
        //        VtkDisplayHighlighters drawer;
        //        std::vector<std::string> listtarget = m_anthropomodel.getListTargets();
        //        for (auto const& cur : listtarget) {
        //            // display control points
        //            if (m_anthropomodel.getBodySectionTarget(cur).isDefined()) {
        //                std::vector<hbm::Coord> const& points = m_anthropomodel.getBodySectionTarget(cur).getControlPoints();
        //                // create a vtk polydata for cotrol points
        //                vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
        //                vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
        //                controlPointPoints->Allocate(points.size());
        //                controlPointMesh->SetPoints(controlPointPoints);
        //                for (auto const& cur : points)
        //                    controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
        //                std::string nameactor = "controlpointstarget_" + cur;
        //                drawnControlPointsTarget.push_back(nameactor);
        //                m_display.AddGroupOfPoints(controlPointMesh, nameactor, false, "", DISPLAY_MODE::ALL,
        //                    SPHERE_SIZE, false, false);
        //                m_display.SetObjectColor(nameactor, BODYSEC_COLOR_TARGET);
        //            }
        //        }
        //    }
        //    if (refreshDisplay)
        //        m_display.Refresh();
        }

        void AnthropoModelDisplay::displayControlPointsHeightSource(bool const& visible, bool refreshDisplay) {
        //    if (!visible) {
        //        for (auto const& cur : drawnControlPointsHeightSource) {
        //            m_display.RemoveActor(cur);
        //        }
        //        drawnControlPointsHeightSource.clear();
        //    }
        //    else {
        //        displayControlPointsHeightSource(false, false);
        //        if (m_anthropomodel.optionScaleSkeleton()) {
        //            VtkDisplayHighlighters drawer;
        //            std::vector<hbm::Coord> const& points_source = m_anthropomodel.controlpointsHeight_source();
        //            if (points_source.size() > 0) {
        //                // create a vtk polydata for cotrol points
        //                vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
        //                vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
        //                controlPointPoints->Allocate(points_source.size());
        //                controlPointMesh->SetPoints(controlPointPoints);
        //                for (auto const& cur : points_source)
        //                    controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
        //                std::string nameactor = "ControlPointsHeightSource";
        //                drawnControlPointsHeightSource.push_back(nameactor);
        //                m_display.AddGroupOfPoints(controlPointMesh, nameactor, false, "", DISPLAY_MODE::ALL,
        //                    SPHERE_SIZE, false, false);
        //                m_display.SetObjectColor(nameactor, BODYSEC_COLOR_HEIGHTSRC);
        //            }
        //        }
        //    }
        //    if (refreshDisplay)
        //        m_display.Refresh();
        }

        void AnthropoModelDisplay::displayControlPointsHeightTarget(bool const& visible, bool refreshDisplay) {
        //    if (!visible) {
        //        for (auto const& cur : drawnControlPointsHeightTarget) {
        //            m_display.RemoveActor(cur);
        //        }
        //        drawnControlPointsHeightTarget.clear();
        //    }
        //    else {
        //        displayControlPointsHeightTarget(false, false);
        //        if (m_anthropomodel.optionScaleSkeleton()) {
        //            VtkDisplayHighlighters drawer;
        //            std::vector<hbm::Coord> const& points_target = m_anthropomodel.controlpointsHeight_target();
        //            if (points_target.size() > 0) {
        //                // create a vtk polydata for cotrol points
        //                vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
        //                vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
        //                controlPointPoints->Allocate(points_target.size());
        //                controlPointMesh->SetPoints(controlPointPoints);
        //                for (auto const& cur : points_target)
        //                    controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
        //                std::string nameactor = "ControlPointsHeightTarget";
        //                drawnControlPointsHeightTarget.push_back(nameactor);
        //                m_display.AddGroupOfPoints(controlPointMesh, nameactor, false, "", DISPLAY_MODE::ALL,
        //                    SPHERE_SIZE, false, false);
        //                m_display.SetObjectColor(nameactor, BODYSEC_COLOR_HEIGHTTRG);
        //            }
        //        }
        //    }
        //    if (refreshDisplay)
        //        m_display.Refresh();
        }

        void AnthropoModelDisplay::initPreview() {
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
                hbm::VId curskinnodeids;
                Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem(), curskinnodeids);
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
                m_display.AddVtkPointSet(curentity, name, false, DISPLAY_MODE::ALL, false, true);
                m_display.SetActorVisible(name, false);
                // change color and opacity
                m_display.SetObjectColor(name, 1, 0, 0, 0.5);

            }
        }

        void AnthropoModelDisplay::display() {
            //// remove module actor:
            //deleteModuleActors();
            //// display of VTK to generate contour of intersections for source contour
            ////if (m_displaySource)
            ////    displaySource();
            //// display of targets
            //if (m_displayTarget)
            //    displayTarget();
            ////if (m_displayControlPointSource)
            ////    displayControlPointsSource();
            //if (m_displayControlPointTarget)
            //    displayControlPointsTarget();
            //if (m_displayControlPointsHeightSource)
            //    displayControlPointsHeightSource();
            //if (m_displayControlPointsHeightTarget)
            //    displayControlPointsHeightTarget();
        }

        void AnthropoModelDisplay::updatePreview() {
            if (Context::instance().hasModel() && m_anthropomodel.isDefined()) {
                if (m_preview.size() == 0) {
                    initPreview();
                }
                preview_target = hbm::Nodes(preview_source);
                m_anthropomodel.applyDeformation(preview_source, &preview_target);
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
                    m_display.SetActorVisible(cur.first, true);
                }
                m_display.Refresh();
            }
        }

    }
}