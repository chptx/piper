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

		std::string ContourPersonalization::getContourBR(std::string name){
			std::string delimiter = "_contourelem";
			std::string br_name = name.substr(0, name.find(delimiter));
			return br_name;
		}

		std::vector<std::string> ContourPersonalization::getBRContours(std::string name){
			std::vector<std::string> controlPoints;
			pskeleton = ContourGen::getInstance();
			std::vector< std::string > contourActors = pskeleton->getContourActors();

			for (auto const& value : contourActors) {
				if (value.find(name) != std::string::npos){
					controlPoints.push_back(value);
				}
			}
			return controlPoints;
		}

		void ContourPersonalization::scaleBRContours(float scale_value, QString name){
			std::string contour_name = name.toStdString();
			std::string br = getContourBR(contour_name);
			std::vector<std::string> contours = getBRContours(br);
			ptrdiff_t pos = std::find(contours.begin(), contours.end(), contour_name) - contours.begin();

			float factor = (scale_value - 1) / pos;
			float max_factor = (scale_value - 1) / (contours.size() - pos - 1);

			int i = 0;
			for (auto const& value : contours) {
				if (i <= pos){
					float scl = 1 + (factor * i);
					scaleContour(scl, QString::fromStdString(value));
				}
				else{
					float scl = 1 + (max_factor * (contours.size() - i - 1));
					scaleContour(scl, QString::fromStdString(value));
				}
				i++;
			}
		}

		void ContourPersonalization::resetContours(){
			pskeleton = ContourGen::getInstance();
			pskeleton->UpdateContoursListForBR();
		}



#pragma endregion

	}
}

