#ifndef PIPER_METAEDITOR_H
#define PIPER_METAEDITOR_H

#include <boost/container/map.hpp>


#include "lib/hbm/Metadata.h"

#include "common/Context.h"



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
			/// <summary>
			/// Turns on or off rendering of frames.
			/// </summary>
			/// <param name="activateFrames">If set to <c>true</c>, all frames will be rendered in the display.</param>
			void FramesActive(bool activateFrames);

			//DISPLAY --
			void modelDisplay(int type);
			 
			void getSelectedElementIDsBusyIndicator(QString name, int create = 0, int update = 0); 
			void getSelectedElementIDs(QString name, int create = 0, int update = 0);
			void addEntity(std::string name, piper::hbm::VId vid1D, piper::hbm::VId vid2D, piper::hbm::VId vid3D, int update = 0);
			void getSelectedNodeIDsBusyIndicator(QString name, QString type, int create = 0, int update = 0);
			void getSelectedNodeIDs(QString name, QString type, int create = 0, int update = 0);
			void addLandmark(std::string name, std::string type, piper::hbm::VId vId, int update = 0);
			//void updateLandmarkPoints();
			void addJoint(QString name, QString contrainedType, QString entity1, int entity1Frame, QString entity2, int entity2Frame, int update = 0);
			void addGenericMetadata(std::string name, piper::hbm::VId vid1D, piper::hbm::VId vid2D, piper::hbm::VId vid3D, int update = 0);

			void removeEntity(QString name);
			void removeLandmark(QString name);
			void removeGenericMetadata(QString name);
			void removeJoint(QString name);

			void openMetadata(const QUrl& modelFile) { openMetadata(modelFile.toLocalFile().toStdString()); }
			void saveMetadataBusyIndicator(const QUrl& modelFile);

			void setEntityExportList(QVariantList names);
			void setLandmarkExportList(QVariantList names);
			void setGenericMetadataExportList(QVariantList names);
			void setJointExportList(QVariantList names);

			void selectActor(bool visible, QString name);	
			//void selectLandmarkActors(bool visible, QString name);

			bool ui_validateContourCLXml(const QUrl& modelFile);
			void ui_loadContourCLXml(const QUrl& modelFile);

			 
			void ui_showContoursForCLElement(QString name, QString type);
			void generateContBusyIndicator(int visible);
			void ui_contourDisplay(int visible);
			void ui_computeSkeleton();

		private:
			std::vector<std::string> new_entities;
			std::vector<std::string> new_landmarks;
			std::vector<std::string> new_genericmetadatas;
			std::vector<std::string> new_joints;

			void openMetadata(std::string const& modelFile);
			void saveMetadata(std::string const& modelFile);

			void writeGroupElementsXML(FEModel& m_fem, std::string name, tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, std::vector < std::map<hbm::Id, IdKey> >& IDKeys, VId ge1D, VId ge2D, VId ge3D);
			void writeEntityXML(tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, Entity entity, FEModel& m_fem, std::vector < std::map<hbm::Id, IdKey> >& keyIDs);
			void writeGenericMetadataXML(tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, GenericMetadata genericMetadata, FEModel& m_fem, std::vector < std::map<hbm::Id, IdKey> >& IDKeys);
			void writeLandmarkXML(tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, Landmark landmark, FEModel& m_fem, std::map<hbm::Id, IdKey> nIDKey);

			boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> *m_actors;

			VtkDisplayHighlighters draw;

			MetaViewManager metaViewManager;

			//void removeLandmarkActors(std::string name);

			std::vector<std::string> entityExportList;
			std::vector<std::string> landmarkExportList;
			std::vector<std::string> genericMetadataExportList;
			std::vector<std::string> jointExportList;
		};

	}
}

#endif