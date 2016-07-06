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

		bool ParseContourCL::populateInfo(tinyxml2::XMLElement* element, hbm::Metadata& c_meta, ContourCLj* tj , hbm::FEModel& c_fem){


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

				int hjkl = 0;
				element2 = element1->FirstChildElement("special_landmark1");
				if (element2 != NULL){
					tempj->special_landmark1 = element2->GetText();
					hjkl = 1;
		





		




				}

				element2 = element1->FirstChildElement("special_landmark2");
				if (element2 != NULL && hjkl==1){
					tempj->special_landmark2 = element2->GetText();
					std::ofstream framein("femein.txt");
					Frame* p = new Frame();
					framein << c_fem.getNbFrames() << std::endl;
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

					framein << a1 << " as  " << b1 << " as  " << c1 <<  " as  " << std::endl;


					Node* flexnode = new Node();
					coord1[0] = a1;
					coord1[1] = b1;
					coord1[2] = c1;
					flexnode->setCoord(coord1[0], coord1[1], coord1[2]);
					c_fem.set<Node>(flexnode);
					Id flexid = flexnode->getId();
					p->setOrigin(flexid);

					Node* flexnode2 = new Node();
					flexnode2->setCoord(coord[0], coord[1], coord[2]);
					c_fem.set<Node>(flexnode2);
					flexid = flexnode2->getId();
					p->setFirstDirection(flexid);
					framein << coord[0] << " " << coord[1] << "  " << coord[2] << std::endl;



					flexa = process_func.getLandmarks(c_fem, c_meta, "thighl_proximal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					Node* thighlp = new Node();
					thighlp->setCoord(coord[0], coord[1], coord[2]);
					flexa = process_func.getLandmarks(c_fem, c_meta, "thighl_distal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					Node* thighld = new Node();
					thighld->setCoord(coord[0], coord[1], coord[2]);
					double x1, y1, z1;

					x1 = thighlp->getCoordX() - thighld->getCoordX();
					y1 = thighlp->getCoordY() - thighld->getCoordY();
					z1 = thighlp->getCoordZ() - thighld->getCoordZ();
					x1 = x1 + flexnode->getCoordX();
					y1 = y1 + flexnode->getCoordY();
					z1 = z1 + flexnode->getCoordZ();

					Node* dir3 = new Node();
					coord[0] = x1;
					coord[1] = y1;
					coord[2] = z1;
					dir3->setCoord(coord[0], coord[1], coord[2]);
					c_fem.set<Node>(dir3);
					Id dir3id = dir3->getId();
					p->setSecondDirection(dir3id);
					c_fem.set<Frame>(p);


					framein << c_fem.getNbFrames();

					//		frames_vec.push_back(axis_id);
					//		parser.xmlparser();
					Id ij = p->getId();

					tempj->c_entity1FrameId = ij;
					
					Frame* x = new Frame();
					x = c_fem.get<Frame>(ij);
					framein << std::endl << "origin :" << x->getOriginId() << "  first dir " << x->getFirstDirectionId() << "  second dir" << p->getPlaneId();


					Node* kl = new Node();
					kl = c_fem.get<Node>(x->getOriginId());
					framein << std::endl << "frame1 origin "<< kl->getCoordX() << kl->getCoordY() << kl->getCoordZ();

					Node* kl1 = new Node();
					kl1 = c_fem.get<Node>(x->getFirstDirectionId());
					framein << std::endl << "frame1 1st  dir " << kl1->getCoordX() << kl1->getCoordY() << kl1->getCoordZ();

					Node* kl2 = new Node();
					kl2 = c_fem.get<Node>(x->getPlaneId());
					framein << std::endl << "frame3 2nd dir " << kl2->getCoordX() << "  " << kl2->getCoordY() << "  " << kl2->getCoordZ();



					
					Frame* q = new Frame();
					framein << c_fem.getNbFrames() << std::endl;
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

					Node* originnode = new Node();
					c_fem.set<Node>(originnode, "originnode");
					coord1[0] = a1;
					coord1[1] = b1;
					coord1[2] = c1;
					originnode->setCoord(coord1[0], coord1[1], coord1[2]);
					flexid = originnode->getId();
					q->setOrigin(flexid);

					Node* flexnode22b = new Node();
					c_fem.set<Node>(flexnode22b,"firstdir");
					flexnode22b->setCoord(coord[0], coord[1], coord[2]);
					flexid = flexnode22b->getId();
					q->setFirstDirection(flexid);

					flexa = process_func.getLandmarks(c_fem, c_meta, "lowerleg_distal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					Node* thighlp2b = new Node();

					thighlp2b->setCoord(coord[0], coord[1], coord[2]);
					flexa = process_func.getLandmarks(c_fem, c_meta, "lowerleg_proximal");
					coord = c_fem.get<Node>(*flexa.begin())->get();
					Node* thighld2b = new Node();
					thighld2b->setCoord(coord[0], coord[1], coord[2]);
					x1, y1, z1;
					x1 = thighlp2b->getCoordX() - thighld2b->getCoordX();
					y1 = thighlp2b->getCoordY() - thighld2b->getCoordY();
					z1 = thighlp2b->getCoordZ() - thighld2b->getCoordZ();
					x1 = x1 + originnode->getCoordX();
					y1 = y1 + originnode->getCoordY();
					z1 = z1 + originnode->getCoordZ();

					Node* dir32b = new Node();
					c_fem.set<Node>(dir32b,"seconddir");
					
					coord[0] = x1;
					coord[1] = y1;
					coord[2] = z1;
					dir32b->setCoord(coord[0], coord[1], coord[2]);
					dir3id = dir32b->getId();
					q->setSecondDirection(dir3id);
					c_fem.set<Frame>(q);


					framein << c_fem.getNbFrames();

					//		frames_vec.push_back(axis_id);
					//		parser.xmlparser();
					ij = q->getId();

					tempj->c_entity2FrameId = ij;
					framein << std::endl << tempj->c_entity2FrameId << std::endl;
					Frame* x2b = new Frame();
					x2b = c_fem.get<Frame>(ij);
					framein << std::endl << "origin :" << x2b->getOriginId() << "  first dir " << x2b->getFirstDirectionId() << "  second dir" << x2b->getPlaneId();
					


					Node* okm1 = new Node();

					okm1 = c_fem.get<Node>(x2b->getOriginId());
					Coord moka = c_fem.get<Node>(x2b->getOriginId())->get();
					framein << std::endl << "mokayo  " << moka[0] << "  " << moka[1] << "  " << moka[2] << std::endl;

					c_fem.set<Node>(okm1);
					framein << "yo" << okm1->getCoordY();

					framein << "id1: " << tempj->c_entity1FrameId << "  id2" << tempj->c_entity2FrameId << std::endl;
					

//					Node* klm = new Node();
					Coord klm = c_fem.get<Node>(x2b->getOriginId())->get();
					framein << std::endl << "frame2 origin  " << klm[0] << "  " << klm[1] << "  " << klm[2] << std::endl;

//					framein << std::endl << klm->getCoordY();

					Coord klm1 = c_fem.get<Node>(x2b->getFirstDirectionId())->get();
					framein << std::endl << "frame2 1st dir " << klm1[0] << "  " << klm1[1] << "  " << klm1[2] << std::endl;

					Coord klm2 = c_fem.get<Node>(x2b->getPlaneId())->get();
					framein << std::endl << "frame2 2nd dir " << klm2[0] << "  " << klm2[1] << "  " << klm2[2] << std::endl;
					if (c_fem.hasNode(x2b->getOriginId())){
						framein << "yeeyyyy" << std::endl;
					}
					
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



				bool k = populateInfo(element2, c_meta, tempj , c_fem);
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
			bool k = populateInfo(pElement, c_meta, tempj, c_fem);




//			c_meta.ctrl_line.printSkele();

			cout << "hey" << endl;
			return k;
		}



	}
}
