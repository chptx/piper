#ifndef PIPER_ANTHROPOMODELDISPLAY_H
#define PIPER_ANTHROPOMODELDISPLAY_H

#include <QObject>

#include "BodySectionPersonalizer/AnthropoModel.h"
#include "common/VtkDisplayHighlighters.h"
#include "common/MetaViewManager.h"

const unsigned int ANTHROPO_COLOR_SOURCE_UNSELECTED = 0xFFFFFFFF;
const unsigned int ANTHROPO_COLOR_SOURCE_SELECTED_1 = 0xFFFF0000;
const unsigned int ANTHROPO_COLOR_SOURCE_SELECTED_2 = 0xFF33FF00;
const unsigned int ANTHROPO_COLOR_TARGET_UNSELECTED = 0xFF00CCFF;
const unsigned int ANTHROPO_COLOR_TARGET_SELECTED_1 = 0xFFFF6600;
const unsigned int ANTHROPO_COLOR_TARGET_SELECTED_2 = 0xFF33FF99;

const std::string COMPONENT = "component";
const std::string COMPONENT_TARGET = "componentTarget";
const std::string COMPONENT_CP = "controlpoints";
const std::string COMPONENT_CP_TARGET = "controlpointsTarget";
const std::string COMPONENT_CP_HIGHLIGHT = "controlpointshighlight";
const std::string COMPONENT_HIGHLIGHT = "componenthighlight";
const std::string COMPONENT_LANDMARK = "componentlandmark";
const std::string COMPONENT_FRAME = "componentFrame";

namespace piper {
    namespace anthropometricmodel {


        /** This class used to display a anthropometric model
        *
        * \author Erwan Jolivet \date 2016
        */
        class AnthropoModelDisplay : public QObject {
            Q_OBJECT

        public:
            AnthropoModelDisplay();
            ~AnthropoModelDisplay();

            ///// <summary>
            ///// Handle skin entities opacity
            ///// </summary>
            ///// <param name="refreshDisplay">If set to <c>true</c>, the display will be refreshed .</param>
            ///// <param name="restore">If set to <c>false</c>, the opacity is set to 0.2 and save current values. If set to <c>true</c>, restore saved opacity value.</param>
            ///// <returns>The value of the opacity - 1 totally opaque, 0 transparent.</returns>
            //Q_INVOKABLE void setupDisplay(bool const& refreshDisplay, bool restore = false);

            // set refreshDisplay to false if you are using more display*** calls in a row for better performance - refresh only on the last call
            Q_INVOKABLE void displaySourceSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceComponent(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame=COMPONENT);
            Q_INVOKABLE void displaySourceControlPointsSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceControlPointsSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceControlPointsComponent(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT_CP);

            Q_INVOKABLE void displayTargetSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetComponent(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT_TARGET);
            Q_INVOKABLE void displayTargetControlPointsSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetControlPointsSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetControlPointsComponent(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT_CP_TARGET);

            Q_INVOKABLE void highlightComponent(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void highlightSourceSegment(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void highlightSourceSegmentLandmark(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void highlightSourceSection(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void displayPreview(bool const& visible, bool refreshDisplay, bool forcereset=false);
            //
            //           
            Q_INVOKABLE void highlightDimension(QString const& name, bool const& refreshDisplay);
            Q_INVOKABLE void highlightDimensionComponent(QString const& name, bool const& refreshDisplay);
            //
            Q_INVOKABLE void deleteComponent(QString const& name, bool const& refreshDisplay);

            void displaySourceComponent(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT);
            void displaySourceControlPointsComponent(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT_CP);

            void displayTargetComponent(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT_TARGET);
            void displayTargetControlPointsComponent(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = COMPONENT_CP_TARGET);

            void highlightComponent(std::string const& name, bool const& refreshDisplay, bool const& subcompo = true);
            void highlightSourceSection(std::string const& name, bool const& refreshDisplay, bool const& subcompo = true);
            void highlightSourceSegment(std::string const& name, bool const& refreshDisplay, bool const& subcompo = true);
            void highlightDimension(std::string const& name, bool const& refreshDisplay);

            void updateHighlight();
        private:
            AnthropoModel& m_anthropomodel;
            VtkDisplay& m_display;
            //std::set<std::string> drawnLandmark;
            std::map<std::string, std::vector<std::string>> drawnHightlight;
            std::string highlightLandmark, highlightcomp, highlightDimensionComp;
            std::map<std::string, vtkSmartPointer<vtkPolyData>> m_preview;
            bool m_previewValid = false;
            hbm::Nodes preview_source, preview_target;
            std::map<std::string, double> m_skinopacity;

            void initPreview();
            void updatePreview(bool forcereset = false);
            void AddGroupOfPoints(hbm::VCoord const& vcoord, std::string const& nameactor);
            void AddGroupOfPoints(Eigen::Matrix3Xd const& vcoord, std::string const& nameactor);
            void clearHighlight();
            void highlightSourceSegmentLandmark(std::string const& name, bool const& refreshDisplay);
            void highlightDimensionComponent(std::string const& name, bool const& refreshDisplay);

            VtkDisplayHighlighters drawer;
            QVariantList m_visibleLandmarks;
        };
    }
}

#endif // PIPER_ANTHROPOMODELDISPLAY_H
