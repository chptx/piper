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
            
            /// <summary>
            /// Initializes the display.
            /// </summary>
            /// <param name="krigingSkin">The kriging interface that is used for transforming the skin (can be the same as krigingBone).</param>
            /// <param name="krigingBone">The kriging interface that is used for transforming the bones (can be the same as krigingSkin).</param>
            /// <param name="display">The vtk display in which the rendering is done.</param>
            void init(KrigingPiperInterface* krigingSkin, KrigingPiperInterface* krigingBone, piper::VtkDisplay* display);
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
            Q_INVOKABLE void updateSkinPreview(bool forcereset);
            Q_INVOKABLE void updateBonePreview(bool forcereset);

            Q_INVOKABLE void setSkinPreviewValid(bool valid);
            bool getSkinPreviewValid();
            Q_INVOKABLE void setBonePreviewValid(bool valid);
            bool getBonePreviewValid();
            Q_INVOKABLE void visibleSkinPreview(bool const& visible, bool refreshDisplay, bool forcereset = false);
            Q_INVOKABLE void visibleBonePreview(bool const& visible, bool refreshDisplay, bool forcereset = false);

            
            /// <summary>
            /// Assigns the provided mesh as the skin preview for this display - this bypasses creation of the preview
            /// by using the KrigingPiperInterface provided on initialization.
            /// </summary>
            /// <param name="skinMesh">The skin mesh.</param>
            void SetSkinPreview(vtkSmartPointer<vtkPolyData> skinMesh);

            vtkSmartPointer<vtkPolyData> GetSkinPreview();
            
            /// <summary>
            /// Assigns the provided meshes as the preview for bones for this display - this bypasses creation of the preview
            /// by using the KrigingPiperInterface provided on initialization.
            /// </summary>
            /// <param name="bonesPreview">The bones preview, mapped by the name of the bone for each one.</param>
            void SetBonePreview(boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> &bonesPreview);

            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> *GetBonePreview();

            const std::string previewSkinName = "preview_skin";

        protected:
            KrigingPiperInterface* m_krigingSkin;
            KrigingPiperInterface* m_krigingBones;
            VtkDisplay* m_display;
            vtkSmartPointer<vtkPolyData> m_skinPreview;
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> m_bonePreview;
            std::vector<std::string> drawnControlPointsSource, drawnControlPointsTarget;
            hbm::Nodes previewSkin_source, previewSkin_target, previewBone_source, previewBone_target;

            boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_ControlPointsMesh;
            boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_TargetPointsMesh;
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> m_TargetAssoMesh;

            void deleteModuleActors();
            void initSkinPreview();
            void initBonePreview();
            bool m_skinPreviewValid = false;
            bool m_bonePreviewValid = false;
        };
    }
}

#endif // PIPER_KRIGINGDISPLAY_H
