#ifndef PIPER_ANTHROPOMODELDISPLAY_H
#define PIPER_ANTHROPOMODELDISPLAY_H

#include <QObject>

#include "BodySectionPersonalizer/AnthropoModel.h"
#include "common/VtkDisplay.h"

#define BODYSEC_COLOR_TARGET 0xFF00CCFF
#define BODYSEC_COLOR_HEIGHTSRC 0xFFFF6600
#define BODYSEC_COLOR_HEIGHTTRG 0xFFFFCC33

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
            Q_INVOKABLE void displaySource(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayControlPointsSource(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayControlPointsHeightSource(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayTarget(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayControlPointsTarget(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void displayControlPointsHeightTarget(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void updatePreview();

        signals:

   public slots:
        void display();


        private:
            AnthropoModel& m_anthropomodel;
            VtkDisplay& m_display;
            std::vector<std::string> drawnSection, drawnSectionTarget, drawnControlPointsSource, drawnControlPointsTarget, drawnControlPointsHeightSource, drawnControlPointsHeightTarget;
            std::map<std::string, vtkSmartPointer<vtkPolyData>> m_preview;
            hbm::Nodes preview_source, preview_target;

            void deleteModuleActors();
            void initPreview();


        };
    }
}

#endif // PIPER_ANTHROPOMODELDISPLAY_H
