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

			//DISPLAY --
			void modelDisplay(int type);
			void elementSetDisplay(int index);

			void testr();

			void addElementSet(QString name);

			void clip();
			void makeContour();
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
			boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> actors;


		};

	}
}