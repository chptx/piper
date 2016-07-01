#include "ParseContourCL.h"

#ifndef XMLCheckResult
#define XMLCheckResult(a_eResult) if (a_eResult != XML_SUCCESS) { printf("Error: %i\n", a_eResult); return a_eResult; }
#endif
using namespace tinyxml2;

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

        ParseContourCL::ParseContourCL() {
		}

        ParseContourCL::~ParseContourCL()
		{
		}


		bool  ParseContourCL::skeleParse(tinyxml2::XMLElement* element, ContourCLj* temprj, hbm::Metadata& c_meta){
			
			cout << "internal func starts" << endl;

			ContourCLbr* tempbr = new ContourCLbr;
			
			ContourCLj* tempj = new  ContourCLj;
			string bname;
			string jtname;
			vector<string> landmarknames;
			
			bname = element->Attribute("name");
			cout << endl << "bname  " << bname << endl;
			tempbr->setName(bname);
			cout << "op:   " << tempbr->name << endl;

			tinyxml2::XMLElement* element1 = element->FirstChildElement("ctrlpointlandmark");
			if (element1 == nullptr){
				return XML_ERROR_PARSING_ELEMENT;
			}

			while (element1 != nullptr){
				cout << element1->GetText() << endl;
				string ctrlpointlandmark = element1->GetText();
				landmarknames.push_back(ctrlpointlandmark);
				cout << "ctrlpointlandmark:  " << ctrlpointlandmark << endl;
				element1 = element1->NextSiblingElement("ctrlpointlandmark");
			}
			tempbr->setBodyRegionLandmarks(landmarknames);
			landmarknames.clear();

			if (c_meta.ctrl_line.root != NULL){
				temprj->setChildBodyRegion(tempbr);
			}

			element1 = element->FirstChildElement("joint");





			while (element1 != nullptr){
				cout << element1->Attribute("name");
				jtname = element1->Attribute("name");
				cout << "jtname:  " << jtname  << endl;
				tempj->setName(jtname);

				tinyxml2::XMLElement* element2 = element1->FirstChildElement("bodyregion");
				if (element2 == nullptr){
					return XML_ERROR_PARSING_ELEMENT;
				}

				if (c_meta.ctrl_line.root == NULL){
					c_meta.ctrl_line.root = tempbr;
				}

				tempbr->addChildJoint(tempj);
				tempj->setParentBodyRegion(tempbr);
				bool k = skeleParse(element2, tempj, c_meta);
				if (k != true){
					return false;
				}
				element1 = element1->NextSiblingElement("joint");
			}


			return true;
		}

		ContourCLbr* ParseContourCL::parseSkeleInfo(tinyxml2::XMLElement * element){
			std::cout << "start " << std::endl;
			ContourCLbr* tempbr = new ContourCLbr;
			ContourCLj* tempj = new  ContourCLj;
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


		

		bool ParseContourCL::readSkeletonXml(FEModel& c_fem, hbm::Metadata& c_meta){

			c_meta.ctrl_line.root = NULL;
			tinyxml2::XMLDocument xmldoc;

			tinyxml2::XMLError eResult = xmldoc.LoadFile("testxml.xml");
			if (eResult != tinyxml2::XML_SUCCESS){
				return false;
			}

			XMLNode * pRoot = xmldoc.FirstChild();
			if (pRoot == nullptr){
				return XML_ERROR_FILE_READ_ERROR;
			}


			XMLElement * pElement = pRoot->FirstChildElement("bodyregion");
			if (pElement == nullptr){
				return XML_ERROR_PARSING_ELEMENT;
			}

			ContourCLj* temprj = new  ContourCLj;
			bool k = skeleParse(pElement, temprj, c_meta);

			c_meta.ctrl_line.printSkele();

			cout << "hey" << endl;
			return k;
		}

		bool ParseContourCL::populateInfo(tinyxml2::XMLElement* element, hbm::Metadata& c_meta, ContourCLj* tj ){


			ContourCLbr* tempbr = new ContourCLbr;

			cout << "internal func starts" << endl;
			
			if (tj != NULL){
				tj->childbodyregion = tempbr;
			}

			string bname;

			string jtname;
			vector<string> landmarknames;

			bname = element->Attribute("name");
			cout << "bname  " << bname << endl;
			tempbr->name = bname;
			cout << endl << "DS: " << tempbr->name;

			tinyxml2::XMLElement* element1 = element->FirstChildElement("ctrlpointlandmark");
			if (element1 == nullptr){
				return XML_ERROR_PARSING_ELEMENT;
			}

			while (element1 != nullptr){
				cout << element1->GetText() << endl;
				string ctrlpointlandmark = element1->GetText();
				landmarknames.push_back(ctrlpointlandmark);
				cout << "ctrlpointlandmark:  " << ctrlpointlandmark << endl;
				element1 = element1->NextSiblingElement("ctrlpointlandmark");
			}
//			landmarknames.clear();

//			tempbr->setBodyRegionLandmarks(landmarknames);



			tempbr->cplandmarks = landmarknames;

			landmarknames.clear();



			std::cout << "starts " << std::endl;

			for (int i = 0; i < tempbr->cplandmarks.size(); i++){
				std::cout << tempbr->cplandmarks.at(i) << std::endl;
			}

			std::cout << "ends " << std::endl;


			element1 = element->FirstChildElement("skingm");
			if (element1 != NULL){
				tempbr->skingenericmetadata = element1->GetText();
			}


			element1 = element->FirstChildElement("circumference");
			if (element1 != NULL){
				tempbr->circumf = element1->GetText();
			}

			element1 = element->FirstChildElement("joint");





			while (element1 != nullptr){
				cout << element1->Attribute("name");

				jtname = element1->Attribute("name");

				cout << "jtname:  " << jtname << endl;
				ContourCLj* tempj = new  ContourCLj;
				tempj->name = jtname;
				cout << "DS: " << tempj->name;






				tinyxml2::XMLElement* element2 = element1->FirstChildElement("entityjoint");
				if (element2 != NULL){
					tempj->entityjointname = element2->GetText();
				}
				element2 = element1->FirstChildElement("circumference");
				if (element2 != NULL){
					tempj->circum = element2->GetText();
				}

				element2 = element1->FirstChildElement("special_landmark1");
				if (element2 != NULL){
					tempj->special_landmark1 = element2->GetText();
				}

				element2 = element1->FirstChildElement("special_landmark2");
				if (element2 != NULL){
					tempj->special_landmark2 = element2->GetText();
				}


				element2 = element1->FirstChildElement("spline");
				if (element2 != NULL){
					tempj->sp = true;
					tinyxml2::XMLElement* elem = element2->FirstChildElement("p0");
					string pt0 = elem->GetText();
					tempj->joint_splinep0 = pt0;
					cout << tempj->joint_splinep0 << endl;

					elem = element2->FirstChildElement("p1");
					string pt1 = elem->GetText();
					tempj->joint_splinep1 = pt1;
					cout << tempj->joint_splinep1 << endl;

					elem = element2->FirstChildElement("t1");
					string t1 = elem->GetText();
					tempj->joint_splinet1 = t1;
					cout << tempj->joint_splinet1 << endl;

					elem = element2->FirstChildElement("t2");
					string t2 = elem->GetText();
					tempj->joint_splinet2 = t2;
					cout << tempj->joint_splinet2 << endl;
				}


				element2 = element1->FirstChildElement("bodyregion");
				if (element2 == nullptr){
					return XML_ERROR_PARSING_ELEMENT;
				}

				tempbr->addChildJoint(tempj);
				
				if (c_meta.ctrl_line.root == NULL){
					c_meta.ctrl_line.root = tempbr;
				}



				bool k = populateInfo(element2, c_meta, tempj );
				if (k != true){
					return false;
				}
				element1 = element1->NextSiblingElement("joint");
			}


			return true;
		}


		bool ParseContourCL::readContourCLxml(FEModel& c_fem, hbm::Metadata& c_meta){

			c_meta.ctrl_line.root = NULL;
			tinyxml2::XMLDocument xmldoc;

			tinyxml2::XMLError eResult = xmldoc.LoadFile("contourCL.xml");
			if (eResult != tinyxml2::XML_SUCCESS){
				return false;
			}

			XMLNode * pRoot = xmldoc.FirstChild();
			if (pRoot == nullptr){
				return XML_ERROR_FILE_READ_ERROR;
			}


			XMLElement * pElement = pRoot->FirstChildElement("bodyregion");
			if (pElement == nullptr){
				return XML_ERROR_PARSING_ELEMENT;
			}
			ContourCLj* tempj = new ContourCLj;
			tempj = NULL;
			bool k = populateInfo(pElement, c_meta, tempj);




//			c_meta.ctrl_line.printSkele();

			cout << "hey" << endl;
			return k;
		}



	}
}
