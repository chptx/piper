#ifndef PIPER_KRIGINGDISPLAY_H
#define PIPER_KRIGINGDISPLAY_H

#include <QObject>

#include "kriging/KrigingPiperInterface.h"
#include "common/VtkDisplay.h"


#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#define SPHERE_SIZE_CP 10

namespace piper {
    namespace kriging {

        /** This class used to display a kriging control points and association
        *
        * \author Erwan Jolivet \date 2016
        */
        class PIPERCOMMON_EXPORT KrigingDisplay : public QObject {
            Q_OBJECT

        public:
            KrigingDisplay();
            ~KrigingDisplay();

            void init(KrigingPiperInterface* kriging, piper::VtkDisplay* display);
            // deletes all actors, reset all to default
            void reset();
            // set refreshDisplay to false if you are using more display*** calls in a row for better performance - refresh only on the last call
            /// display a set of control points defined in medata
            Q_INVOKABLE void displayControlPointsSource(std::string const& setname, bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void HighlightControlPointsSource(std::string const& setname, bool refreshDisplay);
            /// display a set of control points defined in target
            Q_INVOKABLE void displayControlPointsTarget(std::string const& setname, bool const& visible, bool refreshDisplay);
            Q_INVOKABLE void HighlightControlPointsTarget(std::string const& setname, bool refreshDisplay, std::string const& sourceasso = "");
            /// udpate the preview (only skin entitites are deformed), according to current state of the kriging system
            Q_INVOKABLE void updatePreview();

            Q_INVOKABLE void setPreviewValid(bool valid);
            Q_INVOKABLE void visiblePreview(bool const& visible, bool refreshDisplay);


        signals:

            public slots :
                //void display();


        private:
            KrigingPiperInterface* m_kriging;
            VtkDisplay* m_display;
            vtkSmartPointer<vtkPolyData> m_skinPreview;
            std::vector<std::string> drawnControlPointsSource, drawnControlPointsTarget;
            hbm::Nodes preview_source, preview_target;

            boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_ControlPointsMesh;
            boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_TargetPointsMesh;
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> m_TargetAssoMesh;

            void deleteModuleActors();
            void initPreview();
            bool m_previewValid = false;
            const std::string previewMeshName = "preview_skin";
        };
    }
}

#endif // PIPER_KRIGINGDISPLAY_H
