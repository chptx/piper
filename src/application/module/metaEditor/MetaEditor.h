#ifndef PIPER_METAEDITOR_H
#define PIPER_METAEDITOR_H

#include "lib/hbm/Metadata.h"

#include "common/Context.h"

#include "common/VtkDisplay.h"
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
			/// <summary>
			/// Turns on or off rendering of frames.
			/// </summary>
			/// <param name="activateFrames">If set to <c>true</c>, all frames will be rendered in the display.</param>
			void FramesActive(bool activateFrames);

			//DISPLAY --
			void modelDisplay(int type);

			void addEntity(QString name);
			void addLandmark(QString name, QString type);
			void addJoint(QString name, QString entity1, int entity1Frame, QString entity2, int entity2Frame);
			void getCentroid(QString name, DISPLAY_MODE mode = DISPLAY_MODE::LANDMARKS);
			void addGenericMetadataElements(QString name);
			void addGenericMetadataNodes(QString name);

			/// <summary>
			/// For each actor, if it has at least three selected points, it takes the first three selected points and creates a frame from them.
			/// </summary>
			void makeFrame();

			void openMetadata(const QUrl& modelFile) { openMetadata(modelFile.toLocalFile().toStdString()); }
			void saveMetadata(const QUrl& modelFile) { saveMetadata(modelFile.toLocalFile().toStdString()); }

		private:
			VtkDisplayHighlighters draw;
			std::vector<std::string> new_entities;

			void openMetadata(std::string const& modelFile);
			void saveMetadata(std::string const& modelFile);

		};

	}
}

#endif