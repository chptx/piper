#ifndef PIPER_CONTOURPERSONALIZATION_H
#define PIPER_CONTOURPERSONALIZATION_H

#include <vtkRenderer.h>
#include <vtkRendererCollection.h>

#include "hbm/HumanBodyModel.h"

#include "common/Context.h"
#include "common/helper.h"

#include "../contourDeformation/ContourGen.h"


namespace piper {
	namespace contourpersonalization {
		class ContourPersonalization : public QObject
		{
			Q_OBJECT
		public:
			ContourPersonalization();
			~ContourPersonalization();
			Q_INVOKABLE void displayModel();

			public slots:

			/// <summary>
			/// Validates countourCL file
			/// </summary>
			/// <param name="modelFile">XML file path</param>
			bool validateContourCLXml(const QUrl& modelFile);
			void loadContourCLXml(const QUrl& modelFile);
			void setOpacity(float value);
			void setCLOpacity(float value);
			void generateContBusyIndicator(int visible);
			void contourDisplay(int visible);
			QList<QString> getContourActorList();
			void scaleContour(float scale_value, QString name);
			std::string getContourBR(std::string name);
			std::vector<std::string> getBRContours(std::string name);
			void scaleBRContours(float scale_value, QString name);
			void resetContours();
		signals:

		private:
		protected:
			vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw; // the window used for current rendering
			vtkSmartPointer<vtkRenderer> renderer; // Default vtkRenderer

			FEModel const& fem = Context::instance().project().model().fem();
			FEModel& fem1 = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			piper::contours::MainRepositioning main_repo;

			ContourGen* pskeleton = NULL;

			boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> *actors;
		};
	}
}
#endif
