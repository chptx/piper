#include "ParseLineSkeleton.h"

#ifndef XMLCheckResult
#define XMLCheckResult(a_eResult) if (a_eResult != XML_SUCCESS) { printf("Error: %i\n", a_eResult); }
#endif
using namespace tinyxml2;
#include "ParserContourFile.h"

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
				element = element->FirstChildElement("tiger");
				bname = element->Attribute("name");
				cout << bname << endl;
				tempbr->setName(bname);
				tinyxml2::XMLElement* element1 = element->FirstChildElement("tiger");
				if (element1 == NULL){
					cout << "fuckoff";
				}
				cout << "1uo" << endl;
				cout << element1->GetText() << endl;
/*				cout << "1";
				tinyxml2::XMLElement* element1 = element->FirstChildElement("ctrlpoint");
				if (element1 == NULL){
					cout << "fuckoff" << endl;
				}
				*/
/*				tinyxml2::XMLElement* element2 = element1->FirstChildElement("ctrlpointlandmark");
				if (element2 == NULL){
					cout << "fuckoff" << endl;
				}
				cout << element2->GetText() << endl;
				while (element2 != NULL){
					string ctrlpointlandmark = element2->GetText();
					landmarknames.push_back(ctrlpointlandmark);
					cout << ctrlpointlandmark << endl;
 					element2 = element2->NextSiblingElement("ctrlpointlandmark");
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
				} */
//				element = element->NextSiblingElement("joint");
			} 
			return tempbr;
		}

		void ParseLineSkeleton::readSkeletonXml(FEModel& c_fem, hbm::Metadata& c_meta){
			cout << "yo";
			skele.root = NULL;

			tinyxml2::XMLDocument model;
			model.LoadFile("controlLine.xml");
			if (model.Error()) {
				cout << "error" << endl;
				stringstream str;
				str << "Failed to load model file: " << "controlLine.xml" << std::endl;
				if (model.ErrorName())	    str << model.ErrorName() << std::endl;
				if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
				if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
				throw runtime_error(str.str().c_str());

			}

			tinyxml2::XMLElement* element;
			element = model.FirstChildElement("hbmSkeleton");
			cout << "ohh";
			std::string no = model.FirstChildElement("hbmSkeleton")->Attribute("name");
			cout << no << endl;
			tinyxml2::XMLElement* element1 = element->FirstChildElement("bodyregion");
			cout << element1->Attribute("name") << endl;
			
			tinyxml2::XMLElement* element2 = element1->FirstChildElement("tiger");
			cout << element2->Attribute("name");

			


//			BodyRegion* br = parseSkeleInfo(element);



		}


	}
}
