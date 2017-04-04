#include "ContourPersonalization.h"

using namespace std;
using namespace piper::contourpersonalization;
namespace piper {
	namespace contourpersonalization {
#pragma region Display
		ContourPersonalization::ContourPersonalization(){}

		ContourPersonalization::~ContourPersonalization() { }

		void ContourPersonalization::displayModel(){
			Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES);
			Context::instance().display().Refresh();

			rw = Context::instance().display().GetRenderWindow();
			renderer = rw->GetDefaultRenderer();

			actors = Context::instance().display().GetDisplayActors();
		}
#pragma endregion
#pragma region UICalls
		bool ContourPersonalization::validateContourCLXml(const QUrl& modelFile){
			std::string filename = modelFile.toLocalFile().toStdString();
			ifstream infile(filename);

			if (infile.good())
			{
				string sLine;
				getline(infile, sLine);
				infile.close();
				if (sLine == "<hbmSkeleton>"){
					pInfo() << "The file selected is a contourCl xml file." << endl;
					return true;
				}
				else{
					pInfo() << "The file selected is not a contourCL xml file." << endl;
					return false;
				}
			}
			else
				return false;
		}

		void  ContourPersonalization::loadContourCLXml(const QUrl& modelFile){
			m_meta.ctrl_line.undefinedCLElements.clear();
			std::string file = modelFile.toLocalFile().toStdString();
			pskeleton = ContourGen::getInstance();
			pskeleton->Init();  // set display mode and refresh actors
			if (main_repo.is_file_exist(file.c_str())){
				if (pskeleton->ReadContourCL(file) == true)
				{
					pskeleton->ComputeSkeleton();
				}
				else
					pCritical() << "file parsing error";
			}
			else{
				pCritical() << "file does not exist";
			}
		}

		void ContourPersonalization::setOpacity(float value){
			Context::instance().display().SetDisplayModeOpacity(DISPLAY_MODE::ENTITIES, value);
			Context::instance().display().Refresh();
		}

		void ContourPersonalization::setCLOpacity(float value){
			Context::instance().display().SetDisplayModeOpacity(DISPLAY_MODE::GEBOD, value);
			Context::instance().display().Refresh();
		}

		void ContourPersonalization::generateContBusyIndicator(int visible)
		{
			Context::instance().performAsynchronousOperation(std::bind(&ContourPersonalization::contourDisplay, this, visible), false, false, false, false, false);
		}

		void ContourPersonalization::contourDisplay(int visible){
			if (visible == 1){
				pskeleton = ContourGen::getInstance();
				pskeleton->ComputeContours();
			}
			else{
				pskeleton = ContourGen::getInstance();
				pskeleton->HideContoursListForBR();
			}
		}

		/// <summary>
		/// Fill Cobntour Actors QML List
		/// </summary>
		/// <returns>QList of QStings containing Contour Actor Names</returns>
		QList<QString> ContourPersonalization::getContourActorList(){
			QList<QString> dataList;
			if (!Context::instance().project().model().empty()) {
				pskeleton = ContourGen::getInstance();
				std::vector< std::string > contourActors = pskeleton->getContourActors();

				for (auto const& value : contourActors) {
					dataList.append(QString::fromStdString(value));
				}
			}
			return dataList;
		}

		void ContourPersonalization::scaleContour(float scale_value, QString name){
			pskeleton = ContourGen::getInstance();
			pskeleton->scaleContour(scale_value, name.toStdString());
		}

#pragma endregion

	}
}

