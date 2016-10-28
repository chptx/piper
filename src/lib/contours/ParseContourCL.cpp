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

		bool ParseContourCL::populateInfo(tinyxml2::XMLElement* element, hbm::Metadata& c_meta, hbm::FEModel& c_fem, ContourCLj* tj = NULL){
			ContourCLbr* tempbr = new ContourCLbr;
			if (tj != NULL){
				tj->childbodyregion = tempbr;
			}
			string bname;
			string bname_info;
			string jtname;
			string jtname_info;
			vector<string> landmarknames;
			vector<string> landmarknames_info;
			vector<string> circumferences;
			vector<string> circumferences_info;
			vector<string> j_circumferences;
			vector<string> j_circumferences_info;
			vector<string> flexionaxes;

			bname = element->Attribute("name");
			tempbr->name = bname;
			if (element->Attribute("info")){
				bname_info = element->Attribute("info");
				tempbr->description = bname_info;
			}
			
			tinyxml2::XMLElement* element1 = element->FirstChildElement("ctrlpointlandmark");
			if (element1 == nullptr){
				return XML_ERROR_PARSING_ELEMENT;
			}

			while (element1 != nullptr){
				cout << element1->GetText() << endl;
				string ctrlpointlandmark = element1->GetText();
				if (element1->Attribute("info")){
					string ctrlpointlandmark_info = element1->Attribute("info");
					std::cout << endl << ctrlpointlandmark_info;
					landmarknames_info.push_back(ctrlpointlandmark_info);
				}
				landmarknames.push_back(ctrlpointlandmark);
				
				element1 = element1->NextSiblingElement("ctrlpointlandmark");
			}


	


			tempbr->cplandmarks = landmarknames;
			tempbr->cplandmarks_info = landmarknames_info;
			landmarknames.clear();

			for (int i = 0; i < tempbr->cplandmarks.size(); i++){
				std::cout << tempbr->cplandmarks.at(i) << std::endl;
			}

			for (int i = 0; i < tempbr->cplandmarks_info.size(); i++){
				std::cout << tempbr->cplandmarks_info.at(i) << std::endl;
			}

			element1 = element->FirstChildElement("skingm");
			if (element1 != NULL){
				tempbr->skingenericmetadata = element1->GetText();
			}

			element1 = element->FirstChildElement("circumference");

			if (element1 != NULL){
				tempbr->circumf = element1->GetText();
			}

			while (element1 != nullptr){
				cout << element1->GetText() << endl;
				string circumfi = element1->GetText();
				if (element1->Attribute("info")){
					string circumfi_info = element1->Attribute("info");
					std::cout << endl << circumfi_info;
					circumferences_info.push_back(circumfi_info);
				}
				circumferences.push_back(circumfi);

				element1 = element1->NextSiblingElement("circumference");
			}

			tempbr->circumfvec = circumferences;
			tempbr->circumfvec_info = circumferences_info;
			

			element1 = element->FirstChildElement("joint");

			while (element1 != nullptr){
				jtname = element1->Attribute("name");
				ContourCLj* tempj = new  ContourCLj;
				tempj->name = jtname;
				tinyxml2::XMLElement* element2 = element1->FirstChildElement("entityjoint");
				if (element2 != NULL){
					tempj->entityjointname = element2->GetText();
				}
				element2 = element1->FirstChildElement("circumference");
				if (element2 != NULL){
					tempj->circum = element2->GetText();
				}
				while (element2 != nullptr){
					cout << element2->GetText() << endl;
					string circumfi = element2->GetText();
					if (element2->Attribute("info")){
						string circumfi_info = element2->Attribute("info");
						std::cout << endl << circumfi_info;
						j_circumferences_info.push_back(circumfi_info);
					}
					j_circumferences.push_back(circumfi);

					element2 = element2->NextSiblingElement("circumference");
				}

				
				element2 = element1->FirstChildElement("flexionaxis");
				while (element2 != nullptr){
					cout << element2->GetText() << endl;
					string flex = element2->GetText();
					flexionaxes.push_back(flex);
					if (element2->Attribute("info")){
						string flexionaxis_info = element2->Attribute("info");
						std::cout << endl << flexionaxis_info;
						tempj->flexionaxeslandmarks_info.push_back(flexionaxis_info);
					}
					element2 = element2->NextSiblingElement("flexionaxis");
				}


				tempj->flexionaxeslandmarks = flexionaxes;
				std::cout << "flexion axis landmarks size" << tempj->flexionaxeslandmarks.size() << std::endl;

			

				tempj->joint_circum_vec = j_circumferences;
				tempj->joint_circum_vec_info = j_circumferences_info;

				int hjkl = 0;
				element2 = element1->FirstChildElement("special_landmark1");
				if (element2 != NULL){
					tempj->special_landmark1 = element2->GetText();
					hjkl = 1;
				}

				int hjkl1 = 0;
				element2 = element1->FirstChildElement("special_landmark2");
				if (element2 != NULL){
					tempj->special_landmark2 = element2->GetText();
					hjkl1 = 1;
				}
			/*	if (element2 != NULL && hjkl==1){
					tempj->special_landmark2 = element2->GetText();
					FEFrame* p = new FEFrame();
					SId flexa;
					flexa = process_func.getLandmarks(c_fem, c_meta, "femur_flexion_axis_a");
					Coord coord1 = c_fem.get<Node>(*flexa.begin())->get();
					double a1, b1, c1;
					a1 = coord1[0];
					b1 = coord1[1];
					c1 = coord1[2];
					
					flexa = process_func.getLandmarks(c_fem, c_meta, "femur_flexion_axis_b");
					Coord coord = c_fem.get<Node>(*flexa.begin())->get();
					double a2, b2, c2;
					a2 = coord[0];
					b2 = coord[1];
					c2 = coord[2];

					a1 = (a1 + a2) / 2;
					b1 = (b1 + b2) / 2;
					c1 = (c1 + c2) / 2;

					NodePtr flexnode = new Node();
					coord1[0] = a1;
					coord1[1] = b1;
					coord1[2] = c1;
					flexnode->setCoord(coord1[0], coord1[1], coord1[2]);
					c_fem.set<Node>(flexnode);
					Id flexid = flexnode->getId();
					p->setOrigin(flexid);

					NodePtr flexnode2 = new Node();
					flexnode2->setCoord(coord[0], coord[1], coord[2]);
					c_fem.set<Node>(flexnode2);
					flexid = flexnode2->getId();
					p->setFirstDirection(flexid);



					flexa = process_func.getLandmarks(c_fem, c_meta, "thighl_proximal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					NodePtr thighlp = new Node();
					thighlp->setCoord(coord[0], coord[1], coord[2]);
					flexa = process_func.getLandmarks(c_fem, c_meta, "thighl_distal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					NodePtr thighld = new Node();
					thighld->setCoord(coord[0], coord[1], coord[2]);
					double x1, y1, z1;

					x1 = thighlp->getCoordX() - thighld->getCoordX();
					y1 = thighlp->getCoordY() - thighld->getCoordY();
					z1 = thighlp->getCoordZ() - thighld->getCoordZ();
					x1 = x1 + flexnode->getCoordX();
					y1 = y1 + flexnode->getCoordY();
					z1 = z1 + flexnode->getCoordZ();

					NodePtr dir3 = new Node();
					coord[0] = x1;
					coord[1] = y1;
					coord[2] = z1;
					dir3->setCoord(coord[0], coord[1], coord[2]);
					c_fem.set<Node>(dir3);
					Id dir3id = dir3->getId();
					p->setSecondDirection(dir3id);
					c_fem.set<FEFrame>(p);
					Id ij = p->getId();

					tempj->c_entity1FrameId = ij;
					
					FEFrame* x = new FEFrame();
					x = c_fem.get<FEFrame>(ij);
					NodePtr kl = new Node();
					kl = c_fem.get<Node>(x->getOriginId());

					NodePtr kl1 = new Node();
					kl1 = c_fem.get<Node>(x->getFirstDirectionId());

					NodePtr kl2 = new Node();
					kl2 = c_fem.get<Node>(x->getPlaneId());
					
					FEFrame* q = new FEFrame();
					flexa = process_func.getLandmarks(c_fem, c_meta, "femur_flexion_axis_a");
					coord1 = c_fem.get<Node>(*flexa.begin())->get();
					a1 = coord1[0];
					b1 = coord1[1];
					c1 = coord1[2];

					flexa = process_func.getLandmarks(c_fem, c_meta, "femur_flexion_axis_b");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					a2 = coord[0];
					b2 = coord[1];
					c2 = coord[2];

					a1 = (a1 + a2) / 2;
					b1 = (b1 + b2) / 2;
					c1 = (c1 + c2) / 2;

					NodePtr originnode = new Node();
					c_fem.set<Node>(originnode, "originnode");
					coord1[0] = a1;
					coord1[1] = b1;
					coord1[2] = c1;
					originnode->setCoord(coord1[0], coord1[1], coord1[2]);
					flexid = originnode->getId();
					q->setOrigin(flexid);

					NodePtr flexnode22b = new Node();
					c_fem.set<Node>(flexnode22b,"firstdir");
					flexnode22b->setCoord(coord[0], coord[1], coord[2]);
					flexid = flexnode22b->getId();
					q->setFirstDirection(flexid);

					flexa = process_func.getLandmarks(c_fem, c_meta, "lowerleg_distal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					NodePtr thighlp2b = new Node();

					thighlp2b->setCoord(coord[0], coord[1], coord[2]);
					flexa = process_func.getLandmarks(c_fem, c_meta, "lowerleg_proximal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					NodePtr thighld2b = new Node();
					thighld2b->setCoord(coord[0], coord[1], coord[2]);
					x1, y1, z1;
					x1 = thighlp2b->getCoordX() - thighld2b->getCoordX();
					y1 = thighlp2b->getCoordY() - thighld2b->getCoordY();
					z1 = thighlp2b->getCoordZ() - thighld2b->getCoordZ();
					x1 = x1 + originnode->getCoordX();
					y1 = y1 + originnode->getCoordY();
					z1 = z1 + originnode->getCoordZ();

					NodePtr dir32b = new Node();
					c_fem.set<Node>(dir32b,"seconddir");
					
					coord[0] = x1;
					coord[1] = y1;
					coord[2] = z1;
					dir32b->setCoord(coord[0], coord[1], coord[2]);
					dir3id = dir32b->getId();
					q->setSecondDirection(dir3id);
					c_fem.set<FEFrame>(q);

					ij = q->getId();
					tempj->c_entity2FrameId = ij;
					FEFrame* x2b = new FEFrame();
					x2b = c_fem.get<FEFrame>(ij);

					Coord klm = c_fem.get<Node>(x2b->getOriginId())->get();
					Coord klm1 = c_fem.get<Node>(x2b->getFirstDirectionId())->get();
					Coord klm2 = c_fem.get<Node>(x2b->getPlaneId())->get();
				}
				*/

				element2 = element1->FirstChildElement("spline");
				if (element2 != NULL){
					tempj->sp = true;
					tinyxml2::XMLElement* elem = element2->FirstChildElement("p0");
					string pt0 = elem->GetText();
					tempj->joint_splinep0 = pt0;
					if (elem->Attribute("info")){
						string spline_info = elem->Attribute("info");
						std::cout << endl << spline_info;
						tempj->spline_vec_info.push_back(spline_info);
					}
					elem = element2->FirstChildElement("p1");
					string pt1 = elem->GetText();
					tempj->joint_splinep1 = pt1;
					if (elem->Attribute("info")){
						string spline_info = elem->Attribute("info");
						std::cout << endl << spline_info;
						tempj->spline_vec_info.push_back(spline_info);
					}

					elem = element2->FirstChildElement("t1");
					string t1 = elem->GetText();
					tempj->joint_splinet1 = t1;
					if (elem->Attribute("info")){
						string spline_info = elem->Attribute("info");
						std::cout << endl << spline_info;
						tempj->spline_vec_info.push_back(spline_info);
					}

					elem = element2->FirstChildElement("t2");
					string t2 = elem->GetText();
					tempj->joint_splinet2 = t2;
					if (elem->Attribute("info")){
						string spline_info = elem->Attribute("info");
						std::cout << endl << spline_info;
						tempj->spline_vec_info.push_back(spline_info);
					}
				}
				//ABSOLUTE ANGLE
/*				std::vector<std::string> landmarkvec;
				if (tempj->flexionaxeslandmarks.size() == 2){
					landmarkvec.push_back(tempj->flexionaxeslandmarks.at(0));
					landmarkvec.push_back(tempj->flexionaxeslandmarks.at(1));
					std::cout << "joint angle computation" << std::endl;
					double angle = comptargets.computeJointAngle(c_meta, c_fem, landmarkvec, tempj->joint_splinet1, tempj->joint_splinet2);
					tempj->jointangle = angle;
				}
*/
				element2 = element1->FirstChildElement("bodyregion");
				if (element2 == nullptr){
					return XML_ERROR_PARSING_ELEMENT;
				}

				tempbr->addChildJoint(tempj);
				
				if (c_meta.ctrl_line.root == NULL){
					c_meta.ctrl_line.root = tempbr;
				}



				bool k = populateInfo(element2, c_meta, c_fem, tempj);
				if (k != true){
					return false;
				}
				element1 = element1->NextSiblingElement("joint");
			}


			return true;
		}


		bool ParseContourCL::readContourCLxml(FEModel& c_fem, hbm::Metadata& c_meta){

            c_meta.ctrl_line.root = nullptr;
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
			bool k = populateInfo(pElement, c_meta, c_fem);

			return k;
		}



	}
}
