#include "module/vtkDisplay/VtkDisplay.h"

#include "common/Context.h"
#include "common/message.h"
#include "hbm/HumanBodyModel.h"
#include "contours/main_repositioning.h"
#include "contours/ContoursHbmInterface.h"
#include "contours/ParserContourFile.h"

namespace piper {
	namespace metaeditor {
		class MetaEditor : public QObject
		{
			Q_OBJECT
				Q_PROPERTY(VtkDisplay *display READ getDisplay NOTIFY displayChanged)

			public:
				MetaEditor();
				~MetaEditor();
				Q_INVOKABLE void displayModel();
				Q_INVOKABLE VtkDisplay *getDisplay();

			signals:
				void displayChanged();

			private:
				VtkDisplay display;
		};
	}
}