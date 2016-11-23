#ifndef PIPER_ANTHROPOMODELDISPLAY_H
#define PIPER_ANTHROPOMODELDISPLAY_H

#include <QObject>

#include "BodySectionPersonalizer/BodySectionPersonalizer.h"
#include "common/VtkDisplay.h"

namespace piper {
    namespace BodySectionPersonalizing {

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
            Q_INVOKABLE void displayPreview(bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void updatePreview();
            Q_INVOKABLE void setPreviewValid(bool valid);

        signals:

   public slots:
        void display();


        private:
            BodySectionPersonalizer& m_anthropomodel;
            VtkDisplay& m_display;
            std::vector<std::string> drawnSection, drawnSectionTarget, drawnControlPointsSource, drawnControlPointsTarget, drawnControlPointsHeightSource, drawnControlPointsHeightTarget;
            std::map<std::string, vtkSmartPointer<vtkPolyData>> m_preview;
            bool m_previewValid = false;
            hbm::Nodes preview_source, preview_target;

            void deleteModuleActors();
            void initPreview();

        };
    }
}

#endif // PIPER_ANTHROPOMODELDISPLAY_H
