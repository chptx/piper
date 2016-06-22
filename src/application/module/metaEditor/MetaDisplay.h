#ifndef METADISPLAY_H_
#define METADISPLAY_H_

#include <QObject>
#include <QString>
#include <QQmlApplicationEngine>

#include "common/VtkDisplay.h"
#include "common/VtkDisplayHighlighters.h"
#include "contours/main_repositioning.h"

#include <boost/container/map.hpp>

namespace piper {

	class MetaDisplay : public QObject
	{
		Q_OBJECT

		public:
			MetaDisplay();
			MetaDisplay(std::string displayNameInQML);
			~MetaDisplay();		

			static QQmlApplicationEngine* qmlEngine;
			void RegisterToQmlContextAs(std::string name = "myMetaDisplay");

            void initialize(VtkDisplay *display);
            
		public slots:
			void openContour(const QUrl& modelFile) { openContour(modelFile.toLocalFile().toStdString()); }

			//TABLES ---
			QList<QString> getEntityList();
			QList<QString> getLandmarkList();
			QList<int> getFrameList();
            QList<int> getContourList(int bodyRegionNo = 0, int contourNo = 0);
			QList<QString> getGenericMetadataList();

			//DISPLAY ---
			void entityDisplay(int visible, QString name);
			void genericMetadataDisplay(int visible, QString name);
            void landmarkDisplay(int visible, QString name, bool visualizeAsPoints);
			void frameDisplay(int visible, int frameNo);
			void contourBodyRegionDisplay(int visible, int bodyRegion);
			void contourDisplay(int visible, int bodyRegion, int contourNo);
			void contourPointDisplay(int visible, int bodyRegion, int contourNo, int point_no);

			void setOpacity(float value);

            // Sets a given display mode as active of inactive
            // DISPLAY_MODE: { FULL_MESH = 1, ENTITIES = 2, LANDMARKS = 4, POINTS = 8, AXES = 16, SELECTION_HIGHLIGHTERS = 512, ALL = 0x7FFFFFFF };
            void setDisplayModeActive(unsigned int displayMode, bool active = true);

			void test();

		protected:
			void openContour(std::string const& modelFile);
			int maxBodyRegions = 34;

            VtkDisplay *display; // the display used for current rendering

            VtkDisplayHighlighters draw;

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
	};


} // namespace piper

#endif
