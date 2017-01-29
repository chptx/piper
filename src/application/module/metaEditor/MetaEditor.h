#ifndef PIPER_METAEDITOR_H
#define PIPER_METAEDITOR_H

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
			 
			void getSelectedElementIDsBusyIndicator(QString name, int create = 0); 
			void getSelectedElementIDs(QString name, int create = 0);
			void addEntity(std::string name, piper::hbm::VId vid1D, piper::hbm::VId vid2D, piper::hbm::VId vid3D);
			void getSelectedNodeIDsBusyIndicator(QString name, QString type, int create = 0);
			void getSelectedNodeIDs(QString name, QString type, int create = 0);
			void addLandmark(std::string name, std::string type, piper::hbm::VId vId);
			void addJoint(QString name, QString contrainedType, QString entity1, int entity1Frame, QString entity2, int entity2Frame);
			void addGenericMetadata(std::string name, piper::hbm::VId vid1D, piper::hbm::VId vid2D, piper::hbm::VId vid3D);

			void openMetadata(const QUrl& modelFile) { openMetadata(modelFile.toLocalFile().toStdString()); }
			void saveMetadataBusyIndicator(const QUrl& modelFile);

			void setExportAllMetadata(bool state);

			bool ui_validateContourCLXml(const QUrl& modelFile);
			void ui_loadContourCLXml(const QUrl& modelFile);

			 
			void ui_showContoursForCLElement(QString name, QString type);
			void generateContBusyIndicator(int visible);
			void ui_contourDisplay(int visible);

		private:
			std::vector<std::string> new_entities;
			std::vector<std::string> new_landmarks;
			std::vector<std::string> new_genericmetadatas;
			std::vector<std::string> new_joints;

			void openMetadata(std::string const& modelFile);
			void saveMetadata(std::string const& modelFile);
			bool exportAllMetadata = false;
		};

	}
}

#endif