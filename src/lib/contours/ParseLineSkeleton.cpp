#include "ParseLineSkeleton.h"


using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

        ParseLineSkeleton::ParseLineSkeleton() {
		}

        ParseLineSkeleton::~ParseLineSkeleton()
		{
		}


		BodyRegion* ParseLineSkeleton::parseSkeleInfo(tinyxml2::XMLElement * element){
			std::cout << "start " << std::endl;
			BodyRegion* tempbr = new BodyRegion;
			Joint* tempj = new  Joint;
			string bname;
			string jtname;
			vector<string> landmarknames;


			while (element != NULL){
				element = element->FirstChildElement("bodyregion");
				bname = element->Attribute("name");
				cout << bname << endl;
				tempbr->setName(bname);
				int num = 1;
				while (element != NULL){
					element = element->FirstChildElement("ctrlpointlandmark");
					string ctrlpointlandmark = element->GetText();
					ostringstream oss;
					oss << ctrlpointlandmark << num;
					num++;
					landmarknames.push_back(oss.str());
					cout << ctrlpointlandmark << endl;
 					element = element->NextSiblingElement("ctrlpointlandmark");
				}
				tempbr->setBodyRegionLandmarks(landmarknames);
				landmarknames.clear();
				while (element != NULL){
					element = element->FirstChildElement("joint");
					jtname = element->Attribute("name");
					cout << jtname;
					tempj->setName(jtname);
					if (skele.root == NULL){
						skele.root = tempbr;
					}
					tempbr = parseSkeleInfo(element);
					
					tempbr->addChildJoint(tempj);
					element = element->NextSiblingElement("joint");
				}
			}
			return tempbr;
		}

		void ParseLineSkeleton::readSkeletonXml(FEModel& c_fem, hbm::Metadata& c_meta){

			skele.root = NULL;

			tinyxml2::XMLDocument model;
			model.LoadFile("controlLine.xml");
			if (model.Error()) {
				stringstream str;
				str << "Failed to load model file: " << "controlLine.xml" << std::endl;
				if (model.ErrorName())	    str << model.ErrorName() << std::endl;
				if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
				if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
				throw runtime_error(str.str().c_str());

			}

			tinyxml2::XMLElement* element;
			element = model.FirstChildElement("hbmSkeleton");

//			std::string no = model.FirstChildElement("hbmSkeleton")->Attribute("name");

			


			BodyRegion* br = parseSkeleInfo(element);



		}


	}
}
