#ifndef PIPER_ANTHROPOMODELDISPLAY_H
#define PIPER_ANTHROPOMODELDISPLAY_H

#include <QObject>

#include "BodySectionPersonalizer/AnthropoModel.h"
#include "common/VtkDisplay.h"
#include "common/VtkDisplayHighlighters.h"

#define ANTHROPO_COLOR_SOURCE_UNSELECTED 0xFFFFFFFF
#define ANTHROPO_COLOR_SOURCE_SELECTED_1 0xFFFF0000
#define ANTHROPO_COLOR_SOURCE_SELECTED_2 0xFF33FF00
#define ANTHROPO_COLOR_TARGET_UNSELECTED 0xFF00CCFF
#define ANTHROPO_COLOR_TARGET_SELECTED_1 0xFFFF6600
#define ANTHROPO_COLOR_TARGET_SELECTED_2 0xFF33FF99

namespace piper {
    namespace anthropometricmodel {

#define SPHERE_SIZE 4

        /** This class used to display a anthropometric model
        *
        * \author Erwan Jolivet \date 2016
        */
        class AnthropoModelDisplay : public QObject {
            Q_OBJECT

        public:
            AnthropoModelDisplay();
            ~AnthropoModelDisplay();


            // set refreshDisplay to false if you are using more display*** calls in a row for better performance - refresh only on the last call
            Q_INVOKABLE void displaySourceSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "segment");
            Q_INVOKABLE void highlightSourceSegment(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void highlightSourceSegmentLandmark(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void displaySourceSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "section");
            Q_INVOKABLE void highlightSourceSection(QString const& name, bool refreshDisplay);
            Q_INVOKABLE void displayPreview(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceControlPointsSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceControlPointsSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsSourceSegment");
            Q_INVOKABLE void displaySourceControlPointsSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displaySourceControlPointsSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsSourceSection");
            //
            Q_INVOKABLE void displayTargetSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "segmentTarget");
            Q_INVOKABLE void displayTargetSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "sectionTarget");
            Q_INVOKABLE void displayTargetControlPointsSegment(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetControlPointsSegment(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsTargetSegment");
            Q_INVOKABLE void displayTargetControlPointsSection(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTargetControlPointsSection(QString const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsTargetceSection");
            //           
            Q_INVOKABLE void highlightDimension(QString const& name, bool const& refreshDisplay);
            Q_INVOKABLE void highlightDimensionComponent(QString const& name, bool const& refreshDisplay);
            //
            Q_INVOKABLE void updatePreview();
            Q_INVOKABLE void setPreviewValid(bool valid);

            void displaySourceSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "segment", bool const& record=true);
            void highlightSourceSegment(std::string const& name, bool const& refreshDisplay, bool const& subcompo = true);
            void highlightSourceSegmentLandmark(std::string const& name, bool const& refreshDisplay);
            void displaySourceSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "section", bool const& record = true);
            void highlightSourceSection(std::string const& name, bool const& refreshDisplay, bool const& subcompo = true);
            void displaySourceControlPointsSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsSourceSegment");
            void displaySourceControlPointsSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsSourceSection");
            //
            void displayTargetSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "segmentTarget");
            void displayTargetSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "sectionTarget");
            void displayTargetControlPointsSegment(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsTargetSegment");
            void displayTargetControlPointsSection(std::string const& name, bool const& visible, bool refreshDisplay, std::string const& trame = "controlpointsTargetSection");

            void highlightDimension(std::string const& name, bool const& refreshDisplay);
            void highlightDimensionComponent(std::string const& name, bool const& refreshDisplay);

            void updateHighlight();

        signals:

            public slots :
        void display();


        private:
            AnthropoModel& m_anthropomodel;
            VtkDisplay& m_display;
            std::set<std::string> drawnLandmark, drawnSegment, drawnSection, drawnControlPointsSegment, drawnControlPointsSection;
            std::set<std::string> drawnSegmentTarget, drawnSectionTarget, drawnControlPointsSegmentTarget, drawnControlPointsSectionTarget;
            std::map<std::string, std::vector<std::string>> drawnHightlight;
            std::string highlightLandmark, highlightcomp, highlightDimensionComp;
            std::map<std::string, vtkSmartPointer<vtkPolyData>> m_preview;
            bool m_previewValid = false;
            hbm::Nodes preview_source, preview_target;


            void deleteModuleActors();
            void initPreview();
            void AddGroupOfPoints(hbm::VCoord const& vcoord, std::string const& nameactor);
            void AddGroupOfPoints(Eigen::Matrix3Xd const& vcoord, std::string const& nameactor);
            void clearHighlight();
            VtkDisplayHighlighters drawer;
        };
    }
}

#endif // PIPER_ANTHROPOMODELDISPLAY_H
