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

 
			void getSelectedElementIDsBusyIndicator(QString name, int type);
			//void addEntity(QString name);
 
			void getSelectedElementIDs(QString name, int type=0);
			void addEntity(std::string name, piper::hbm::VId vid1D, piper::hbm::VId vid2D, piper::hbm::VId vid3D);
 
			void addLandmark(QString name, QString type);
			void addJoint(QString name, QString contrainedType, QString entity1, int entity1Frame, QString entity2, int entity2Frame);
			void getCentroid(QString name, DISPLAY_MODE mode = DISPLAY_MODE::LANDMARKS);
			void addGenericMetadata(std::string name, piper::hbm::VId vid1D, piper::hbm::VId vid2D, piper::hbm::VId vid3D);

			/// <summary>
			/// For each actor, if it has at least three selected points, it takes the first three selected points and creates a frame from them.
			/// </summary>
			void makeFrame();

			void openMetadata(const QUrl& modelFile) { openMetadata(modelFile.toLocalFile().toStdString()); }
			void saveMetadata(const QUrl& modelFile) { saveMetadata(modelFile.toLocalFile().toStdString()); }		

		private:
			VtkDisplayHighlighters draw;
			std::vector<std::string> new_entities;
			std::vector<std::string> new_landmarks;
			std::vector<std::string> new_genericmetadatas;
			std::vector<std::string> new_joints;

			void openMetadata(std::string const& modelFile);
			void saveMetadata(std::string const& modelFile);

			void loadLandmark(std::string name, std::string type, piper::hbm::VId gNode);
			void loadCentroid(std::string name, piper::hbm::VId gNode, DISPLAY_MODE mode = DISPLAY_MODE::LANDMARKS);

		};

	}
}

#endif