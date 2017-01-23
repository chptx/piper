#ifndef METAVIEWMANAGER_H_
#define METAVIEWMANAGER_H_

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include "VtkDisplay.h"

#include <QObject>
#include <QString>
#include <QQmlApplicationEngine>


namespace piper {

    class PIPERCOMMON_EXPORT MetaViewManager : public QObject
	{
		Q_OBJECT

		public:
			MetaViewManager();
            ~MetaViewManager();
			
			piper::hbm::ContourCLbr* getBodyRegionObject(std::string name);
			piper::hbm::ContourCLj* getJointObject(std::string name);
			

		public slots:
			void openContour(const QUrl& modelFile) { openContour(modelFile.toLocalFile().toStdString()); }

			//TABLES ---
			QList<QString> getEntityList();
			QList<QString> getLandmarkList();
			QList<QString> getLandmarkTypeList();
			QList<QString> getAnatomyDBEntityList();
			QList<QString> getAnatomyDBLandmarksList();
			QList<QString> getAnatomyDBJointList();

			QVariantMap  ui_getUndefinedContourCLElements();
			 
			QString getAnatomyDBDescription(QString);			
			QList<int> getFrameList();
			QList<QString> getJointList();
			QList<QString> getJointEntity1List();
			QList<QString> getJointEntity2List();
			QList<QString> getJointEntity1FrameList();
			QList<QString> getJointEntity2FrameList();
            QList<int> getContourList(int bodyRegionNo = 0, int contourNo = 0);
			QList<QString> getGenericMetadataList();
			QList<QString> getControlPointList();
			QList<QString> getControlPointRoleList();
			QList<QString> getTargetList();
			QList<QString> getTargetTypeList();

			QVariantMap ui_getContourCLTree();

			QList<QString> ui_getAnatomyDBLandmarks();
			QString ui_getLandmarkDescriptionFromAnatomyDB(QString);

			QString ui_getBRDescription(QString);
			QString ui_getJointDescription(QString);

			QList<QString> ui_getCtrlPtLandmarks(QString);
			void ui_addCtrlPtLandmark(QString, QString, QString);
			void ui_removeCtrlPtLandmark(QString, QString);
			void ui_moveUpCtrlLandmark(QString, QString);
			void ui_moveDownCtrlLandmark(QString, QString);
			QList<QString> ui_getCplLandmarksDesc(QString);

			QString ui_getSkingm(QString);
			void ui_setSkingm(QString, QString);
			
			QList<QString> ui_getSplineInfo(QString);
			void ui_addSplineInfo(QString, QString);
			void ui_removeSplineInfo(QString, QString);
			void ui_moveUpSplineLandmark(QString, QString);
			void ui_moveDownSplineLandmark(QString, QString);
			QList<QString> ui_getSplineDesc(QString);

			/*QList<QString> ui_getSplLandmarks(QString);
			QList<QString> ui_getSplLandmarksDesc(QString);*/

			QList<QString> ui_getFlexionAxesLandmarks(QString);
			void ui_addFlexionAxesLandmark(QString, QString);
			void ui_removeFlexionAxesLandmarks(QString, QString);
			QList<QString> ui_getFlexionAxesLandmarksDesc(QString);
			
			QList<double> ui_getJointTangentMagnitude(QString);
			void ui_setJointTangentMagnitude(QString,int,double);

			QList<QString> ui_getTwistAxesLandmarks(QString);
			void ui_addTwistAxesLandmark(QString, QString);
			void ui_removeTwistAxesLandmarks(QString, QString);
			QList<QString> ui_getTwistAxesLandmarksDesc(QString);

			QList<QString> ui_getBRCircumference(QString);
			void ui_addBRCircumference(QString, QString);
			void ui_removeBRCircumference(QString, QString);
			QList<QString> ui_getJointCircumference(QString);
			void ui_addJointCircumference(QString, QString);
			void ui_removeJointCircumference(QString, QString);
			QList<QString> ui_getBRCircumDesc(QString);
			QList<QString> ui_getJointCircumDesc(QString);

			
			void ui_highlightCLElement(QString name, QString type);

			QString getTypeOfLandmark(QString name);
			
			
			

			//DISPLAY ---
            /// <summary>
            /// Show/hide Specific Entity
            /// </summary>
            /// <param name="visible">Boolean value indicating the visibility of Entity, false: Hide, true: Show</param>
            /// <param name="name">QSting value indicating the name of Entity</param>
            void entityDisplay(bool visible, QString name);

            /// <summary>
            /// Show/hide Specific genericMetadata
            /// </summary>
            /// <param name="visible">Integer value indicating the visibility of genericMetadata, 0: Hide, 1: Show</param>
            /// <param name="name">QSting value indicating the name of genericMetadata</param>
            void genericMetadataDisplay(bool visible, QString name);

            /// <summary>
            /// Show/hide Specific Landmark
            /// </summary>
            /// <param name="visible">Bool value indicating the visibility of Landmark.</param>
            /// <param name="name">QSting value indicating the name of Landmark</param>
            /// <param name="visualizeAsPoints">If set to <c>true</c>, landmarks will be visualized as sets of points that define the landmark.
            /// If set to <c>false</c>, they will be visualized as a single sphere around the point defined by Landmark::position().</param>
            void landmarkDisplay(bool visible, QString name, bool visualizeAsPoints);

            /// <summary>
            /// Updates visibility of all landmarks in the provided lists
            /// </summary>
            /// <param name="landmarkNames">Names of landmarks to be updated.</param>
            /// <param name="landmarkVisibility">For each landmark in <c>landmarkNames</c>, a bool indicating whether it should be visible or not.
            /// The order (and size) must match <c>landmarkNames</c>.</param>
            /// <param name="visualizeAsPoints">If set to <c>true</c>, landmarks will be visualized as sets of points that define the landmark.
            /// If set to <c>false</c>, they will be visualized as a single sphere around the point defined by Landmark::position().</param>
            void landmarkDisplayList(QVariantList landmarkNames, QVariantList landmarkVisibility, bool visualizeAsPoints);

            /// <summary>
            /// Show/hide Specific Frame
            /// </summary>
            /// <param name="visible">Boolean value indicating the visibility of Frame, false: Hide, true: Show</param>
            /// <param name="name">QSting value indicating the name of Frame</param>
            void frameDisplay(bool visible, int frameNo);

            /// <summary>
            /// Updates visibility of all frames in the provided lists
            /// </summary>
            /// <param name="frameNumbers">ID numbers of frames to be updated.</param>
            /// <param name="frameVisibility">For each frame in <c>frameNumbers</c>, a bool indicating whether it should be visible or not.
            /// The order (and size) must match <c>frameNumbers</c>.</param>
            void frameDisplayList(QVariantList frameNumbers, QVariantList frameVisibility);
            /// <summary>
            /// Show/hide Specific Joint
            /// </summary>
            /// <param name="visible">Boolean value indicating the visibility of Joint, false: Hide, true: Show</param>
            /// <param name="name">QSting value indicating the name of Joint</param>
            void jointDisplay(bool visible, QString name);

            /// <summary>
            /// Updates visibility of all joints in the provided lists
            /// </summary>
            /// <param name="jointNames">Names of joints to be updated.</param>
            /// <param name="jointVisibility">For each joint in <c>jointNames</c>, a bool indicating whether it should be visible or not.
            /// The order (and size) must match <c>jointNames</c>.</param>
            void jointDisplayList(QVariantList jointNames, QVariantList jointVisibility);

			/// <summary>
			/// Updates visibility of all Control Points in the provided lists
			/// </summary>
			/// <param name="names">Names of Control Points to be updated.</param>
			/// <param name="visibility">For each Control Point in <c>names</c>, a bool indicating whether it should be visible or not.
			/// The order (and size) must match <c>names</c>.</param>
			void controlPointDisplayList(QVariantList names, QVariantList visibility);

			void contourBodyRegionDisplay(bool visible, int bodyRegion);
            void contourDisplay(bool visible, int bodyRegion, int contourNo);
            void contourPointDisplay(bool visible, int bodyRegion, int contourNo, int point_no);

            /// <summary>
            /// Show/hide Specific Target
            /// </summary>
            /// <param name="visible">Integer value indicating the visibility of Target, 0: Hide, 1: Show</param>
            /// <param name="name">QSting value indicating the name of Target</param>
            /// <param name="type">QSting value indicating the type of Target</param>
            void targetDisplay(bool visible, QString name, QString type);

            /// <summary>
            /// Updates visibility of all targets in the provided lists
            /// </summary>
            /// <param name="targetNames">Names of targets to be updated.</param>
            /// <param name="targetVisibility">For each joint in <c>targetNames</c>, a bool indicating whether it should be visible or not.
            /// The order (and size) must match <c>targetNames</c>.</param>
            /// <param name="targetTypes">For each joint in <c>targetNames</c>, its type.
            /// The order (and size) must match <c>targetNames</c>.</param>
            void targetDisplayList(QVariantList targetNames, QVariantList targetVisibility, QVariantList targetTypes);

            // sets the same opacity to all actors that are registered under the display mode FULL_MESH
            void setFullModelOpacity(float value);

            // sets the same opacity to all actors that are registered under the display mode ENTITIES
            void setEntitiesOpacity(float value);

            // Sets a given display mode as active of inactive
            // DISPLAY_MODE: { FULL_MESH = 1, ENTITIES = 2, LANDMARKS = 4, POINTS = 8, AXES = 16, SELECTION_HIGHLIGHTERS = 512, ALL = 0x7FFFFFFF };
            void setDisplayModeActive(unsigned int displayMode, bool active = true);

			//DISPLAY CONFIGS ---
			void changeColor(QString color, QString name, float alpha = 0.8);
			void changeRadius(QString name, float radius);

			bool getIsModelChanged();
			void setIsModelChanged(bool val);

			std::vector<std::string> explode(const std::string& str, const char& ch);
			std::vector<std::string> getLandmarkActorNames(std::string name);

			void displayOriginAxis(bool visible);

		protected:
			void openContour(std::string const& modelFile);
			int maxBodyRegions = 34;

            VtkDisplayHighlighters draw;

			//CONTOURS ---
			std::vector<std::vector<vtkSmartPointer<vtkActor>>> contourBRSet;

			std::vector<piper::hbm::Contour*> getBodyRegion(piper::hbm::Metadata& m_meta, int body_region);
			std::string getBodyRegionName(int body_region);

			std::vector<piper::hbm::Node*> vec_node;
			std::vector<piper::hbm::Node*> vec_node_new;
			std::vector<piper::hbm::NodePtr> vec_spline_new;
			std::map<int, piper::hbm::Plane*> contour_plane;
			std::map<int, piper::hbm::Plane*> contour_plane_new;
			std::map<int, piper::hbm::Contour*> contour_map;
			std::vector<piper::hbm::Contour*> vec_circle_cont;
			std::vector<piper::hbm::Contour*> vec_spline_cont;
			std::vector<piper::hbm::Contour*> vec_poly_cont;

			void toggleLandmarkDisplay(std::string name, bool visisble);

			//HEX to RGB colorConverter
			float HexadecimalToDecimal(std::string hex);
			std::vector<float> HexadecimalToRGB(std::string hex);

			bool is_model_changed = false;		

	};


} // namespace piper

#endif
