#include <QObject>
#include <QString>
#include <QUrl>

#include "hbm/HumanBodyModel.h"
#include "ANSURpersonalizer/ANSURpersonalizer.h"
#include "module/vtkDisplay/VtkDisplay.h"

namespace piper {

    namespace AnsurPersonalizing {

		class AnsurDisplay : VtkDisplay {
			Q_OBJECT
			//Q_PROPERTY(QVTKFrameBufferObjectItem *frameBuffer READ getFrameBuffer WRITE setFrameBuffer NOTIFY onFrameBufferChanged)

		public:
			AnsurDisplay() : VtkDisplay() {}
			/// <summary>
			/// Initializes a new instance of the <see cref="VtkDisplay"/> class.
			/// Use this constructor if you are initializing the display from within c++ and your qml file does not have a VtkDisplay explicitly created in it -
			/// this display will be added as a context property to the root Qt context so that you can access it in your qml file using this name.
			/// </summary>
			/// <param name="displayNameInQML">The display name to be used in qml files.</param>
			AnsurDisplay(std::string displayNameInQML) : VtkDisplay(displayNameInQML) {}
			~AnsurDisplay() {}


			void Refresh() { VtkDisplay::Refresh(); }
			void AddVtkPointSet(vtkPointSet *model, std::string name, DISPLAY_MODE activeIn = DISPLAY_MODE::ALL) { VtkDisplay::AddVtkPointSet(model, name, activeIn); }

			public slots:
			// loads data from the current context hbm and prepares them for rendering
			void loadContextData();
		protected:
			// converts the hbm in the context of the app into a set of envelop of entities, displays each in a different color
			void createActorsEnvEntitybasedContextHBM(); 

		};

		/** @brief AnsurPersonalizing module.
         *
         * @author Erwan Jolivet @date 2016
         */
        class AnsurPersonalizing : public QObject
        {
            Q_OBJECT

        public:
            AnsurPersonalizing();
            ~AnsurPersonalizing();


            Q_INVOKABLE void importAnsurSection(QUrl filename);


        public slots:
            void computeSections();


        signals:
            void modelChanged();


        private:
            ANSURpersonalizer myANSURpersonalizer;

			void importAnsurSectionfile(std::string const& filename);

			void displayDimensions();

			AnsurDisplay display; // a display for visualizing

        };

    }

} // namespace piper
