#ifndef PIPER_METAEDITOR_H
#define PIPER_METAEDITOR_H

#include "lib/hbm/Metadata.h"

#include "common/Context.h"

#include "common/VtkDisplay.h"
#include "common/VtkDisplayHighlighters.h"
#include "common/VtkMouseInteract.h"
#include <boost/container/map.hpp>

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

			void SetPickingType(int = 0);
            
            /// <summary>
            /// Turns on or off rendering of frames.
            /// </summary>
            /// <param name="activateFrames">If set to <c>true</c>, all frames will be rendered in the display.</param>
            void FramesActive(bool activateFrames);

			//DISPLAY --
			void modelDisplay(int type);
			void elementSetDisplay(int index);

			void addElementSet(QString name);
			void addEntity(QString name);
            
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

			void saveMetadata(QString file="text.xml");
			void openMetadata(QString file = "text.xml");

		private:
			vtkSmartPointer<vtkMousePickStylePIPER> style;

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

			vtkSmartPointer<vtkBoxWidget2> boxWidget;

			std::vector<std::string> new_entities;

		};

	}
}

#endif