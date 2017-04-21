#ifndef PIPER_CONTOURPERSONALIZATION_H
#define PIPER_CONTOURPERSONALIZATION_H

#include <vtkRenderer.h>
#include <vtkRendererCollection.h>
#include <vtkMath.h>
#include <vtkAppendPolyData.h>
#include <vtkCleanPolyData.h>

#include "hbm/HumanBodyModel.h"

#include "common/Context.h"
#include "common/helper.h"

#include "../contourDeformation/ContourGen.h"


namespace piper {
	namespace contourpersonalization {
		/** @brief 	A class for Contour based Personalization.
		*
		* @author Sachiv Paruchuri @date 2016
		*/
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

			void scaleBRContours(float scale_value, QString name);
			void scaleTargetContourBR();
			void resetContours();
			void saveBRContours(QString contour_name, bool is_br_name = false);
			void personalizeBusyIndicator(QString name, bool is_br_name = false, bool is_translate = false, bool refresh = true);
			void personalize(QString contour_name, bool is_br_name = false, bool is_translate = false, bool refresh = true);
			void personalizeTargetsBusyIndicator();
			void personalizeTargets();
			double contourBRLength(QString br_name);
			void scaleContourBRLength(float scale, QString br_name, bool reset = true);
			void scaleTargetContourBRLength();

			//Tables
			QList<QString> getContourActorList();
			QList<QString> getContourBRList();
			QList<double> getContourCircumferenceList();

			QList<double> getContourBRCircumferenceList();
			QList<QString> getContourBRCircumferenceTargetList(bool get_name = false);
			QList<double> getContourBRCircumferenceTargetValueList();

			QList<double> getContourBRLengthList();
			QList<QString> getContourBRLengthTargetList(bool get_name = false);
			QList<double> getContourBRLengthTargetValueList();

			// TARGETS
			Q_INVOKABLE void loadTargets();
			/// import a target from file, stores it in project's target list and loads it into the bodysection's target list
			Q_INVOKABLE void loadTargetsFromFile(const QUrl& targetFile) { doLoadTargetsFromFile(targetFile.toLocalFile().toStdString()); };

		signals:

		private:
			void saveInitialContourData();
			void refreshDisplay();
			void getNodesWithinBounds(std::string contour1, std::string contour2, std::vector<piper::hbm::NodePtr>* nodes_vector);
			void scaleContour(float scale_value, QString name);
			std::string getContourBR(std::string name);
			std::vector<std::string> getBRContours(std::string name);
			std::vector<piper::hbm::Node> getContourActorNodes(std::string name);
			vtkSmartPointer<vtkPoints> getContourActorPoints(std::string name);
			double distance2BetweenContourActors(std::string contour1, std::string contour2);
			void centerOfMass(std::string actor_name, double center[3]);
			void translatePointOnLine(double p1[3], double p2[3], double distance, double point[3]);
			void translateContourActor(std::string name, double translate[3]);
			void translateContourBRChildren(std::string br_name);
			void getContourBRChildren(std::string br_name, std::vector<std::string>* body_regions);
			double getContourCircumference(std::string contour_name);
			double getContourBRCircumference(std::string br_name);
			double getContourBRLength(std::string br_name);
			void getDimensions();
			void changeContourBRCircumference(double scale_value, std::string br_name, std::string contour_name = "");

			//TARGETS
			void doLoadTargetsFromFile(std::string const& targetFile);

		protected:
			vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw; // the window used for current rendering
			vtkSmartPointer<vtkRenderer> renderer; // Default vtkRenderer

			FEModel const& fem = Context::instance().project().model().fem();
			FEModel& fem1 = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			std::map<std::string, std::vector<Node>> initial_contour_data, final_contour_data;
			std::map<std::string, vtkSmartPointer<vtkPoints>> initial_contour_points;

			piper::contours::MainRepositioning main_repo;

			ContourGen* pskeleton = NULL;

			boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> *actors;

			piper::contours::ProcessingFunc repo;
			piper::contours::DelaunnayFunc dmp;

			QList<QString> contourActorList;
			QList<double> contourCircumferenceList;
			QList<QString> contourBRList;

			std::map<std::string, double[3]> contourBRTotalTranslation;

			std::map<std::string, std::map<std::string, std::map<std::string, std::string>>> contourBRDimensions;
			std::map<std::string, std::string> contourBRCircumferenceAnsur;
			std::map<std::string, double> contourBRCircumferenceAnsurValues;
			std::map<std::string, std::string> contourBRCircumferenceGebod;
			std::map<std::string, std::string> contourBRLengthAnsur;
			std::map<std::string, double> contourBRLengthAnsurValues;
			std::map<std::string, std::string> contourBRLengthGebod;
		};
	}
}
#endif
