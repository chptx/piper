#include "module/vtkDisplay/VtkDisplay.h"
#include "interactors.h"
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
				Q_PROPERTY(VtkDisplay *display READ getDisplay NOTIFY displayChanged)

		public:
			MetaEditor();
			~MetaEditor();
			Q_INVOKABLE void displayModel();
			Q_INVOKABLE VtkDisplay *getDisplay();

			//UI CALLS ---

			Q_INVOKABLE void frameDisplay(int visible, int frameNo);
			Q_INVOKABLE void elementSetDisplay(int index);

			//CONTOURS ---
			std::vector<std::vector<vtkSmartPointer<vtkActor>>> contourBRSet;

			std::vector<piper::hbm::Contour*> getBodyRegion(piper::hbm::Metadata& m_meta, int body_region);
			std::string getBodyRegionName(int body_region);

			piper::contours::MainRepositioning main_repo;

			std::vector<piper::hbm::Node*> vec_node;
			std::vector<piper::hbm::Node*> vec_node_new;
			std::vector<piper::hbm::Node*> vec_spline_new;
			std::map<int, piper::hbm::Plane*> contour_plane;
			std::map<int, piper::hbm::Plane*> contour_plane_new;
			std::map<int, piper::hbm::Contour*> contour_map;
			std::vector<piper::hbm::Contour*> vec_circle_cont;
			std::vector<piper::hbm::Contour*> vec_spline_cont;
			std::vector<piper::hbm::Contour*> vec_poly_cont;
						
			int maxBodyRegions = 34;

			//CONTOURS ---

			void openContour(std::string const& modelFile);

			Q_INVOKABLE void addElementSet(QString name);

			Q_INVOKABLE void clip();
			Q_INVOKABLE void makeContour();
			Q_INVOKABLE void makeFrame();
			Q_INVOKABLE void selectBoxWidget(QString state);
			Q_INVOKABLE void boundSelector();

		signals:
			void displayChanged();

			public slots:
			void setPickingType(int = 0);

			//TABLES ---
			QList<QString> getEntityList();
			QList<QString> getLandmarkList();
			QList<int> getFrameList();
			QList<int> getContourList(int bodyRegionNo = NULL, int contourNo = NULL);
			QList<QString> getElementSetList();

			//UI CALLS
			void openContour(const QUrl& modelFile) { openContour(modelFile.toLocalFile().toStdString()); }

			void modelDisplay(int type);
			void entityDisplay(int visible, QString name);
			void landmarkDisplay(int visible, QString name);
			void contourBodyRegionDisplay(int visible, int bodyRegion);
			void contourDisplay(int visible, int bodyRegion, int contourNo);
			void contourPointDisplay(int visible, int bodyRegion, int contourNo, int point_no);

			void setOpacity(float value);
			void testr();

		private:
			VtkDisplay display;

			vtkSmartPointer<vtkRenderWindow> rw; // the window used for current rendering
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

			Draw draw;

			vtkSmartPointer<vtkBoxWidget2> boxWidget;
			std::map<int, vtkSmartPointer<vtkAxesActor>> drawnFrames;

			boost::container::map<std::string, vtkSmartPointer<vtkActor>> actors;


		};

	}
}