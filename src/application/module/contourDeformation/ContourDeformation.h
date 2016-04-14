#include "module/vtkDisplay/VtkDisplay.h"

namespace piper {
	namespace contourdeformation {

		class ContourDeformation : public QObject
		{
			Q_OBJECT
				Q_PROPERTY(VtkDisplay *display READ getDisplay NOTIFY displayChanged)

			public:
				ContourDeformation();
				~ContourDeformation();
				Q_INVOKABLE void displayModel();
				Q_INVOKABLE VtkDisplay *getDisplay();

			signals:
				void displayChanged();

			private:
				VtkDisplay display;
		};

	}
}