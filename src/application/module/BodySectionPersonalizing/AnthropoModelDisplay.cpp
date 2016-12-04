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
            for (auto const& cur : drawnLandmark)
                m_display.RemoveActor(cur);
            drawnLandmark.clear();
            for (auto const& cur : drawnSegment)
                m_display.RemoveActor(cur);
            drawnSegment.clear();
            for (auto const& cur : drawnSection)
                m_display.RemoveActor(cur);
            drawnSection.clear();
            //for (auto const& cur : drawnSectionTarget)
            //    m_display.RemoveActor(cur);
            //drawnSectionTarget.clear();
            for (auto const& cur : drawnControlPointsSection) {
                m_display.RemoveActor(cur);
            }
            drawnControlPointsSection.clear();
            for (auto const& cur : drawnControlPointsSegment) {
                m_display.RemoveActor(cur);
            }
            drawnControlPointsSegment.clear();
            for (auto const& cur : drawnHightlight) {
                for (auto const& curactor : cur.second)
                    m_display.RemoveActor(curactor);
            }
            drawnHightlight.clear();
            //for (auto const& cur : drawnControlPointsTarget) {
            //    m_display.RemoveActor(cur);
            //}
            //drawnControlPointsTarget.clear();
            //for (auto const& cur : drawnControlPointsHeightSource)
            //    m_display.RemoveActor(cur);
            //drawnControlPointsHeightTarget.clear();
            //for (auto const& cur : drawnControlPointsHeightTarget)
            //    m_display.RemoveActor(cur);
            //drawnControlPointsHeightTarget.clear();
            //for (auto const& cur : m_preview)
            //    m_display.RemoveActor(cur.first);
        }

        void AnthropoModelDisplay::displaySourceSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame, bool const& record) {
            //if (visible && record)
                //std::cout << "displaySourceSection start " << name << std::endl;
            if (!visible) {
                m_display.RemoveActor(trame + name);
                drawnSection.erase(trame + name);
            }
            else {
                displaySourceSection(name, false, false, trame);
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                Eigen::Matrix3Xd const& segcoord = m_anthropomodel.getAnthropoBodySection(name)->getComponentCoord(phbm);
                if (segcoord.cols()>0) {
                    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                    points->SetNumberOfPoints(segcoord.cols()+1);
                    for (Eigen::Matrix3Xd::Index n = 0; n < segcoord.cols(); n++)
                        points->SetPoint(n, segcoord(0, n), segcoord(1, n), segcoord(2, n));
                    points->SetPoint(segcoord.cols(), segcoord(0, 0), segcoord(1, 0), segcoord(2, 0));
                    std::string nameactor = trame + name;
                    if (record)
                        drawnSection.insert(nameactor);
                    m_display.AddActor(drawer.polyLine(points), nameactor, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
            //if (visible && record)
                //std::cout << "displaySourceSection ok " << name << std::endl;
        }

        void AnthropoModelDisplay::displaySourceSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displaySourceSection(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displaySourceSection(bool const& visible, bool refreshDisplay) {
            if (visible)
                std::cout << "displaySourceSection start" << std::endl;
            if (!visible) {
                for (auto const& cur : drawnSection)
                    m_display.RemoveActor(cur);
                drawnSection.clear();
            }
            else {
                displaySourceSection(false, false);
                std::vector<std::string> listBodysections = m_anthropomodel.listAnthropoBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        displaySourceSection(cur, visible, false);
                    }
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
            if (visible)
                std::cout << "displaySourceSection end" << std::endl;
        }

        void AnthropoModelDisplay::displaySourceSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame, bool const& record) {
            //if (visible && record)
                //std::cout << "displaySourceSegment start " << name << std::endl;
            if (!visible) {
                m_display.RemoveActor(trame + name);
                drawnSegment.erase(trame + name);
            }
            else {
                displaySourceSegment(name, false, false, trame);
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                Eigen::Matrix3Xd const& segcoord = m_anthropomodel.getAnthropoBodySegment(name)->getComponentCoord(phbm);
                if (segcoord.cols()>0) {
                    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                    points->SetNumberOfPoints(segcoord.cols());
                    for (Eigen::Matrix3Xd::Index n = 0; n < segcoord.cols(); n++)
                        points->SetPoint(n, segcoord(0, n), segcoord(1, n), segcoord(2, n));
                    std::string nameactor = trame + name;
                    if (record)
                        drawnSegment.insert(nameactor);
                    m_display.AddActor(drawer.polyLine(points), nameactor, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
            //if (visible && record)
                //std::cout << "displaySourceSegment end " << name << std::endl;

        }

        void AnthropoModelDisplay::displaySourceSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displaySourceSegment(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displaySourceSegment(bool const& visible, bool refreshDisplay) {
            if (visible)
                std::cout << "displaySourceSegment start" << std::endl;
            if (!visible) {
                for (auto const& cur : drawnSegment)
                    m_display.RemoveActor(cur);
                drawnSegment.clear();
            }
            else {
                displaySourceSegment(false, false);
                std::vector<std::string> listBodysegment = m_anthropomodel.listAnthropoBodySegment();
                if (listBodysegment.size() > 0) {
                    for (auto const& cur : listBodysegment) {
                        displaySourceSegment(cur, visible, false);
                    }
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
            if (visible)
                std::cout << "displaySourceSegment end" << std::endl;
        }

        void AnthropoModelDisplay::displaySourceControlPointsSection(bool const& visible, bool refreshDisplay) {
            if (!visible) {
                for (auto const& cur : drawnControlPointsSection) {
                    m_display.RemoveActor(cur);
                }
                drawnControlPointsSection.clear();
            }
            else {
                displaySourceControlPointsSection(false, false);
                std::vector<std::string> listBodysections = m_anthropomodel.listAnthropoBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        displaySourceControlPointsSection(cur, visible, false);
                    }
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
        }

        void AnthropoModelDisplay::displaySourceControlPointsSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displaySourceControlPointsSection(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displaySourceControlPointsSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            if (!visible) {
                m_display.RemoveActor(trame + name);
                drawnControlPointsSection.erase(trame + name);
            }
            else {
                displaySourceControlPointsSection(name, false, false, trame);
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                Eigen::Matrix3Xd const& vcoord = m_anthropomodel.getAnthropoBodySection(name)->getComponentControlPoints(phbm);
                if (vcoord.cols() > 0) {
                    AddGroupOfPoints(vcoord, trame + name);
                    drawnControlPointsSection.insert(trame + name);
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
        }

        void AnthropoModelDisplay::displaySourceControlPointsSegment(bool const& visible, bool refreshDisplay) {
            if (!visible) {
                for (auto const& cur : drawnControlPointsSegment) {
                    m_display.RemoveActor(cur);
                }
                drawnControlPointsSegment.clear();
            }
            else {
                displaySourceControlPointsSegment(false, false);
                std::vector<std::string> listBodysegment = m_anthropomodel.listAnthropoBodySegment();
                if (listBodysegment.size() > 0) {
                    for (auto const& cur : listBodysegment) {
                        displaySourceControlPointsSegment(cur, visible, false);
                    }
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
        }

        void AnthropoModelDisplay::displaySourceControlPointsSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displaySourceControlPointsSegment(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displaySourceControlPointsSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            if (!visible) {
                m_display.RemoveActor(trame + name);
                drawnControlPointsSegment.erase(trame + name);
            }
            else {
                displaySourceControlPointsSegment(name, false, false, trame);
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                Eigen::Matrix3Xd const& vcoord = m_anthropomodel.getAnthropoBodySegment(name)->getComponentControlPoints(phbm);
                if (vcoord.cols()>0)
                {
                    AddGroupOfPoints(vcoord, trame + name);
                    drawnControlPointsSegment.insert(trame + name);
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
        }

        void AnthropoModelDisplay::displayTargetSegment(bool const& visible, bool refreshDisplay) {
            if (!visible) {
                for (auto const& cur : drawnSegmentTarget)
                    m_display.RemoveActor(cur);
                drawnSegmentTarget.clear();
            }
            else {
                displayTargetSegment(false, false);
                std::vector<std::string> listBodysegment = m_anthropomodel.listAnthropoBodySegment();
                if (listBodysegment.size() > 0) {
                    for (auto const& cur : listBodysegment) {
                        displayTargetSegment(cur, visible, false);
                    }
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
        }

        void AnthropoModelDisplay::displayTargetSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displayTargetSegment(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displayTargetSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            std::cout << "displayTargetSegment " << name << std::endl;
            if (!visible) {
                m_display.RemoveActor(trame + name);
                drawnSegment.erase(trame + name);
            }
            else {
                displayTargetSegment(name, false, false, trame);
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                Eigen::Matrix3Xd const& segcoord = m_anthropomodel.getAnthropoBodySegment(name)->getComponentCoordTarget(phbm);
                std::cout << "displayTargetSegment size " << segcoord.cols() << std::endl;
                if (segcoord.cols()>0) {
                    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                    points->SetNumberOfPoints(segcoord.cols());
                    for (Eigen::Matrix3Xd::Index n = 0; n < segcoord.cols(); n++)
                        points->SetPoint(n, segcoord(0, n), segcoord(1, n), segcoord(2, n));
                    std::string nameactor = trame + name;
                    drawnSegment.insert(nameactor);
                    m_display.AddActor(drawer.polyLine(points), nameactor, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                    m_display.SetObjectColor(nameactor, ANTHROPO_COLOR_TARGET_UNSELECTED);
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
            std::cout << "displayTargetSegment " << name << " ok" << std::endl;
        }

        void AnthropoModelDisplay::displayTargetSection(bool const& visible, bool refreshDisplay) {
            if (!visible) {
                for (auto const& cur : drawnSectionTarget)
                    m_display.RemoveActor(cur);
                drawnSectionTarget.clear();
            }
            else {
                displayTargetSection(false, false);
                std::vector<std::string> listBodysections = m_anthropomodel.listAnthropoBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        displayTargetSection(cur, visible, false);
                    }
                }
            }
            if (refreshDisplay) {
                updateHighlight();
                m_display.Refresh();
            }
        }

        void AnthropoModelDisplay::displayTargetSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displayTargetSection(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displayTargetSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            if (!visible) {
                m_display.RemoveActor(trame + name);
                drawnSectionTarget.erase(trame + name);
            }
            else {
                displayTargetSection(name, false, false, trame);
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                Eigen::Matrix3Xd const& segcoord = m_anthropomodel.getAnthropoBodySection(name)->getComponentCoordTarget(phbm);
                if (segcoord.cols()>0) {
                    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                    points->SetNumberOfPoints(segcoord.cols() + 1);
                    for (Eigen::Matrix3Xd::Index n = 0; n < segcoord.cols(); n++)
                        points->SetPoint(n, segcoord(0, n), segcoord(1, n), segcoord(2, n));
                    points->SetPoint(segcoord.cols(), segcoord(0, 0), segcoord(1, 0), segcoord(2, 0));
                    std::string nameactor = trame + name;
                    drawnSection.insert(nameactor);
                    m_display.AddActor(drawer.polyLine(points), nameactor, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                    m_display.SetObjectColor(nameactor, ANTHROPO_COLOR_TARGET_UNSELECTED);
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
        }

        void AnthropoModelDisplay::displayTargetControlPointsSegment(bool const& visible, bool refreshDisplay) {
            if (refreshDisplay)
                m_display.Refresh();

        }

        void AnthropoModelDisplay::displayTargetControlPointsSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displayTargetControlPointsSegment(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displayTargetControlPointsSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            if (refreshDisplay)
                m_display.Refresh();

        }

        void AnthropoModelDisplay::displayTargetControlPointsSection(bool const& visible, bool refreshDisplay) {
            if (refreshDisplay)
                m_display.Refresh();

        }

        void AnthropoModelDisplay::displayTargetControlPointsSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            displayTargetControlPointsSection(name.toStdString(), visible, refreshDisplay, trame);
        }

        void AnthropoModelDisplay::displayTargetControlPointsSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame) {
            if (refreshDisplay)
                m_display.Refresh();
        }

        void AnthropoModelDisplay::highlightSourceSegment(QString const& name, bool refreshDisplay) {
            highlightSourceSegment(name.toStdString(), refreshDisplay);
        }

        void AnthropoModelDisplay::highlightSourceSegment(std::string const& name, bool const& refreshDisplay, bool const& subcompo) {
            //std::cout << "highlightSourceSegment start" << name << std::endl;
            if (subcompo) {
                highlightcomp = name;
                clearHighlight();
            }
            if (name.size() > 0) {
                // highlight new segment
                m_display.SetActorVisible("segment" + name, false);
                if (!m_display.HasActor("highlightcomponent" + name))
                    displaySourceSegment(name, true, false, "highlightcomponent", false);
                m_display.SetObjectColor("highlightcomponent" + name, ANTHROPO_COLOR_SOURCE_SELECTED_1);
                drawnHightlight[name].push_back("highlightcomponent" + name);
                if (subcompo) {
                    // highlight target
                    m_display.SetObjectColor("segmentTarget" + name, ANTHROPO_COLOR_TARGET_SELECTED_1);
                    //draw landmark
                    std::vector<std::string> listLand = m_anthropomodel.getAnthropoBodySegment(name)->getProxLandmarks();
                    std::vector<std::string> const& tmp = m_anthropomodel.getAnthropoBodySegment(name)->getDistLandmarks();
                    listLand.insert(listLand.end(), tmp.begin(), tmp.end());
                    if (listLand.size() > 0) {
                        for (auto const& cur : listLand) {
                            hbm::Coord curcoord = Context::instance().project().model().metadata().landmark(cur).position(Context::instance().project().model().fem());
                            vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curcoord[0], curcoord[1], curcoord[2], SPHERE_SIZE);
                            m_display.AddActor(pointActor, "landmark" + cur, false, DISPLAY_MODE::ALL, false, false);
                            m_display.SetObjectColor("landmark" + cur, ANTHROPO_COLOR_SOURCE_SELECTED_1);
                            drawnLandmark.insert("landmark" + cur);
                            drawnHightlight[name].push_back("landmark" + cur);
                        }
                    }
                }
            }
            if (refreshDisplay)
                m_display.Refresh();
            //std::cout << "highlightSourceSegment ok" << name << std::endl;
        }

        void AnthropoModelDisplay::highlightSourceSegmentLandmark(QString const& name, bool refreshDisplay) {
            highlightSourceSegmentLandmark(name.toStdString(), refreshDisplay);
        }

        void AnthropoModelDisplay::highlightSourceSegmentLandmark(std::string const& name, bool const& refreshDisplay) {
            // un highlight previous one
            if (highlightLandmark.size() > 0) {
                m_display.SetObjectColor(highlightLandmark, ANTHROPO_COLOR_SOURCE_SELECTED_1);
                highlightLandmark.clear();
            }
            if (name.size() > 0) {
                highlightLandmark = "landmark" + name;
                m_display.SetObjectColor(highlightLandmark, ANTHROPO_COLOR_SOURCE_SELECTED_2);
            }
            if (refreshDisplay)
                m_display.Refresh();
        }

        void AnthropoModelDisplay::highlightSourceSection(QString const& name, bool refreshDisplay) {
            std::cout << "highlightSourceSection " << name.toStdString() << std::endl;
            highlightSourceSection(name.toStdString(), refreshDisplay);
        }

        void AnthropoModelDisplay::highlightSourceSection(std::string const& name, bool const& refreshDisplay, bool const& subcompo) {
            if (subcompo) {
                clearHighlight();
                highlightcomp = name;
            }
            if (name.size() > 0) {
                hbm::HumanBodyModel *const phbm = &Context::instance().project().model();
                // highlight section
                m_display.SetActorVisible("section" + name, false);
                if (!m_display.HasActor("highlightcomponent" + name))
                    displaySourceSection(name, true, false, "highlightcomponent", false);
                m_display.SetObjectColor("highlightcomponent" + name, ANTHROPO_COLOR_SOURCE_SELECTED_1);
                drawnHightlight[name].push_back("highlightcomponent" + name);
                if (subcompo) {
                    m_display.SetObjectColor("sectionTarget" + name, ANTHROPO_COLOR_TARGET_SELECTED_1);
                    //highlight ref segment
                    std::string segname = m_anthropomodel.getAnthropoBodySection(name)->bodySegment();
                    if (segname.size() > 0) {
                        highlightSourceSegment(segname, false, false);
                        //drawnHightlight[name].push_back("highlightcomponent" + segname);
                    }
                    // display section frame
                    double const* tmp = m_anthropomodel.getAnthropoBodySection(name)->getLocalFrameMatrix(phbm);
                    double tmp_transpose[16];
                    for (int i = 0; i < 4; ++i) {
                        for (int j = 0; j < 4; ++j) {
                            double value = tmp[i + j * 4];
                            tmp_transpose[j + i * 4] = value;
                        }
                    }
                    drawnHightlight[name].push_back("highlightcomponent_bodysectionframe");
                    m_display.AddAxesActor(drawer.frame(tmp_transpose, 50.0), "highlightcomponent_bodysectionframe", false);
                    // display control points
                    Eigen::Matrix3Xd const& points = m_anthropomodel.getAnthropoBodySection(name)->getComponentControlPoints(phbm);
                    //std::cout << "hightlight section " << name << " - " << points.cols() << std::endl;
                    if (points.cols() > 0) {
                        std::string nameactor = "highlightcomponent_control_point";
                        drawnHightlight[name].push_back(nameactor);
                        AddGroupOfPoints(points, nameactor);
                        m_display.SetObjectColor(nameactor, ANTHROPO_COLOR_SOURCE_SELECTED_1);
                    }
                }
            }
            if (refreshDisplay)
                m_display.Refresh();

        }

        void AnthropoModelDisplay::setPreviewValid(bool valid)
        {
            m_previewValid = valid;
        }

        void AnthropoModelDisplay::displayPreview(bool const& visible, bool refreshDisplay) {
            if (visible && !m_previewValid)
                updatePreview();
            else
            {
                for (auto & cur : m_preview)
                    m_display.SetActorVisible(cur.first, visible);
            }
            if (refreshDisplay)
                m_display.Refresh();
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
                m_previewValid = true;
            }
        }

        void AnthropoModelDisplay::AddGroupOfPoints(Eigen::Matrix3Xd const& vcoord, std::string const& nameactor) {
            hbm::VCoord vectorcoord;
            for (Eigen::Matrix3Xd::Index n = 0; n < vcoord.cols(); n++)
                vectorcoord.push_back(vcoord.col(n));
            AddGroupOfPoints(vectorcoord, nameactor);
        }

        void AnthropoModelDisplay::AddGroupOfPoints(hbm::VCoord const& vcoord, std::string const& nameactor) {
            if (vcoord.size() > 0) {
                // create a vtk polydata for cotrol points
                vtkSmartPointer<vtkPolyData> controlPointMesh = vtkSmartPointer<vtkPolyData>::New();
                vtkSmartPointer<vtkPoints> controlPointPoints = vtkSmartPointer<vtkPoints>::New();
                controlPointPoints->Allocate(vcoord.size());
                controlPointMesh->SetPoints(controlPointPoints);
                for (auto const& cur : vcoord)
                    controlPointMesh->GetPoints()->InsertNextPoint(cur[0], cur[1], cur[2]);
                m_display.AddGroupOfPoints(controlPointMesh, nameactor, false, "", DISPLAY_MODE::ALL, SPHERE_SIZE, false, false);
            }

        }

        void AnthropoModelDisplay::updateHighlight() {
            //std::cout << "updateHighlight with " << highlightcomp << std::endl;
            clearHighlight();
            if (highlightcomp.size() > 0) {
                if (m_anthropomodel.hasAnthropoBodySection(highlightcomp))
                    highlightSourceSection(highlightcomp, false);
                else if (m_anthropomodel.hasAnthropoBodySegment(highlightcomp))
                    highlightSourceSegment(highlightcomp, false);
                else
                    highlightDimension(highlightcomp, false);
            }
            highlightSourceSegmentLandmark(highlightLandmark, false);
            highlightDimensionComponent(highlightDimensionComp, false);
            //std::cout << "updateHighlight with " << highlightcomp << " ok " << std::endl;
        }

        void AnthropoModelDisplay::clearHighlight() {
            if (drawnHightlight.size() > 0) {
                for (std::map<std::string, std::vector<std::string>>::iterator it = drawnHightlight.begin(); it != drawnHightlight.end(); ++it) {
                    //std::cout << "clearHighlight for " << it->first << std::endl;
                    for (auto const& curactor : it->second)
                        m_display.RemoveActor(curactor);
                    if (m_anthropomodel.hasAnthropoBodySection(it->first)) {
                        m_display.SetObjectColor("sectionTarget" + it->first, ANTHROPO_COLOR_TARGET_UNSELECTED);
                        m_display.SetActorVisible("section" + it->first, true);
                    }
                    else if (m_anthropomodel.hasAnthropoBodySegment(it->first)) {
                        m_display.SetObjectColor("segmentTarget" + it->first, ANTHROPO_COLOR_TARGET_UNSELECTED);
                        m_display.SetActorVisible("segment" + it->first, true);
                    }
                }
                drawnHightlight.clear();
                //std::cout << "clearHighlight ok " << drawnHightlight.size() << std::endl;
            }
        }

        void AnthropoModelDisplay::highlightDimension(QString const& name, bool const& refreshDisplay) {
            highlightDimension(name.toStdString(), refreshDisplay);
        }

        void AnthropoModelDisplay::highlightDimension(std::string const& name, bool const& refreshDisplay) {
            std::cout << "highlightDimension start" << std::endl;
            clearHighlight();
            highlightcomp = name;
            if (name.size() > 0) {
                if (m_anthropomodel.getAnthropoBodyDimension(name)->isDefined()) {
                    std::string const& ref = m_anthropomodel.getAnthropoBodyDimension(name)->getReferenceAnthropoComponent();
                    if (m_anthropomodel.hasAnthropoBodySegment(ref)) {
                        highlightSourceSegment(ref, false, false);
                    }
                    else {
                        highlightSourceSection(ref, false, false);
                    }
                    // 
                    std::map<anthropometricmodel::AbstractAnthropoComponentNode*, double> const& listcomp = m_anthropomodel.getAnthropoBodyDimension(name)->getAnthropoComponent();
                    for (auto const& cur : listcomp) {
                        if (ref != cur.first->name()) {
                            if (m_anthropomodel.hasAnthropoBodySegment(cur.first->name())) {
                                highlightSourceSegment(cur.first->name(), false, false);
                            }
                            else {
                                highlightSourceSection(cur.first->name(), false, false);
                            }
                        }
                    }
                }
            }
            std::cout << "highlightDimension ok" << std::endl;
            if (refreshDisplay)
                m_display.Refresh();
        }

        void AnthropoModelDisplay::highlightDimensionComponent(QString const& name, bool const& refreshDisplay) {
            highlightDimensionComponent(name.toStdString(), refreshDisplay);
        }

        void AnthropoModelDisplay::highlightDimensionComponent(std::string const& name, bool const& refreshDisplay) {
            // un highlight previous one
            if (highlightDimensionComp.size() > 0) {
                m_display.SetObjectColor(highlightDimensionComp, ANTHROPO_COLOR_SOURCE_SELECTED_1);
                highlightDimensionComp.clear();
            }
            if (name.size() > 0) {
                highlightDimensionComp = "highlightcomponent" + name;
                m_display.SetObjectColor(highlightDimensionComp, ANTHROPO_COLOR_SOURCE_SELECTED_2);
            }
            if (refreshDisplay)
                m_display.Refresh();
        }


    }
}