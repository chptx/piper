#include "common/VtkDisplay.h"
#include "common/VtkDisplayHighlighters.h"
#include "common/VtkMouseInteract.h"
#include <boost/container/map.hpp>
#include "MetaDisplay.h"

namespace piper {
	namespace metaeditor {
		/** @brief 	A class for Metadata Editing Module.
		*
		* @author Sachiv Paruchuri @date 2016
		*/
		class MetaEditor : public QObject
		{
			Q_OBJECT

		public:
			MetaEditor();
			~MetaEditor();					

		public slots:
			void displayModel();		

			void SetPickingType(int = 0);
            
            /// <summary>
            /// Turns on or off rendering of frames.
            /// </summary>
            /// <param name="activateFrames">If set to <c>true</c>, all frames will be rendered in the display.</param>
            void FramesActive(bool activateFrames);

			//DISPLAY --
			void modelDisplay(int type);
			void elementSetDisplay(int index);

			void testr();

			void addElementSet(QString name);
            
            /// <summary>
            /// I am not sure how is this supposed to work...currently used by the landmark editor, 
            /// but it does not work with points but instead with cells and their points while the user interface does work with points...
            /// it is quite confusing and probably does not do what its supposed to do, I am guessing it is a work in progress.
            /// This was originally the addElementSet method, which is succesfully used for entity editor, but I have changed it,
            /// so I kept the original version in this method, it is still called by the Landmark editor. Do whatever you want with it.
            /// </summary>
            /// <param name="name">The name.</param>
            void addElementSet_LegacyForLandmarkEditor(QString name);

			void clip();
			void makeContour();            
            /// <summary>
            /// For each actor, if it has at least three selected points, it takes the first three selected points and creates a frame from them.
            /// </summary>
            void makeFrame();
			void selectBoxWidget(QString state);
			void boundSelector();

			//TABLES --
			QList<QString> getElementSetList();

		private:
			VtkDisplay display;
			MetaDisplay metaDisplay;

            vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw; // the window used for current rendering
			vtkSmartPointer<vtkRenderer> renderer; // Default vtkRenderer

			struct point{
				double cords[3];
			};

			struct element {
				int Type;
				std::vector <point> Points;
			};

			struct elementSet {
				std::string Name;
				std::vector <element> Elements;
			};

			std::vector<elementSet> activeElementSets;

            VtkDisplayHighlighters draw;

            vtkSmartPointer<vtkMousePickStylePIPER> style;

			vtkSmartPointer<vtkBoxWidget2> boxWidget;
			boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> *actors;


		};

	}
}