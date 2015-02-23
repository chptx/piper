#include "ModelReader.h"

#include <iostream>


using namespace std;
namespace piper {
	namespace hbm {
		void ModelReader::read(const string& filename, FEModel *femodel, bool verbose) {
			if (verbose) {
				cout << "Read VTK file : " << endl;
				cout << "----------------- " << endl;
				cout << filename << endl;
			}
			stringstream ss;
			if (readVTK( fileparts( filename), femodel, ss))
				cout << "SUCESS" << endl;
			else
                cout <<ss.str() << endl;
		}


		bool ModelReader::readVTK(const FileParts filename, FEModel *femodel, std::stringstream& ss) {
			tinyxml2::XMLDocument model;
			model.LoadFile(filename.fullname().c_str());
			if (model.Error()) {
				ss << "[FAILED] Load model file" << std::endl;
				if(model.ErrorName())	    ss << model.ErrorName() << std::endl;
				if(model.GetErrorStr1())	ss << model.GetErrorStr1() << std::endl;
				if(model.GetErrorStr2())	ss << model.GetErrorStr2() << std::endl;
				return false;
			}

			tinyxml2::XMLElement* element;
			element = model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece");
			int nbpoints = element->IntAttribute("NumberOfPoints");
			int nbcells = element->IntAttribute("NumberOfCells");

			//check consistency with current model
			if ((femodel->getNbNode() != 0) && ( femodel->getNbNode() != nbpoints)) {
				ss << "[FAILED] Inconsistent number of points in VTK file" << endl;
				return false;
			}
			int checlNbEl=femodel->getNbElement1D()+femodel->getNbElement2D()+femodel->getNbElement3D();
			if ((checlNbEl != 0) && ( checlNbEl != nbcells)) {
				ss << "[FAILED] Inconsistent number of cells in VTK file" << endl;
				return false;
			}

			// get node coord
			vector<double> vcoord;
			element = model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece")
				->FirstChildElement("Points")->FirstChildElement("DataArray");
			if (element->Attribute("Name","Points")) {
				if (!loadVTKDataArray(element, vcoord)) {
					ss << "[FAILED] Failed to read Points DataArray Points" << endl;
					return false;
				}
			}
			else {
				ss << "[FAILED] No DataArray Points" << endl;
				return false;
			}

			// get node id
			vector<Id> vnid;
			element = model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece")
				->FirstChildElement("PointData")->FirstChildElement("DataArray");
			if (element->Attribute("Name","nid")) {
				if (!loadVTKDataArray(element, vnid, nbpoints)) {
					ss << "[FAILED] Failed to read PointData DataArray nid" << endl;
					return false;
				}
			}
			else {
				ss << "[FAILED] No DataArray nid" << endl;
				return false;
			}

			//set nodes
			int nc=0;
			for (int n=0; n<nbpoints; ++n) {
				nc=3*n;
				Node* curnode=new Node(vnid[n], vcoord[nc],vcoord[nc+1],vcoord[nc+2]);
				femodel->set( curnode);
			}


			// get cells
			vector<unsigned int> vconnect, voffset, vtypes;
			element = model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece")
				->FirstChildElement("Cells")->FirstChildElement("DataArray");
			while (element != NULL) {
				if (element->Attribute("Name","connectivity")) {
					if (!loadVTKDataArray(element, vconnect)) {
						ss << "[FAILED] Failed to read Cells DataArray connectivity" << endl;
						return false;
					}
				}
				else if (element->Attribute("Name","offsets")) {
					if (!loadVTKDataArray(element, voffset, nbcells)) {
						ss << "[FAILED] Failed to read Cells DataArray offsets" << endl;
						return false;
					}
				}
				else if (element->Attribute("Name","types")) {
					if (!loadVTKDataArray(element, vtypes, nbcells)) {
						ss << "[FAILED] Failed to read Cells DataArray types" << endl;
						return false;
					}
				}
				element = element->NextSiblingElement("DataArray");
			}

			// get element id
			vector<Id> veid;
			element = model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece")
				->FirstChildElement("CellData")->FirstChildElement("DataArray");
			if (element->Attribute("Name","eid")) {
				if (!loadVTKDataArray(element, veid, nbcells)) {
					ss << "[FAILED] Failed to read CellData DataArray eid" << endl;
					return false;
				}
			}
			else {
				ss << "[FAILED] No DataArray eid" << endl;
				return false;
			}

			//set element
			femodel->setMeshDef_INDEX();
			int pos=0;
			ElementType typ;
			for (int n=0; n<nbcells; ++n) {
				vector<Id> elemcur;
				int curoff=voffset.at(n);
				for (int nn=pos; nn<curoff; ++nn)
					elemcur.push_back(vconnect.at(nn)+1);
				// set depending on size
				int dim;
				switch (vtypes.at(n)) {
				case 1: {
					dim=0;
					typ=ElementType::ELT_UNDEFINED;
					break;
						}
				case 3:	{
					dim=1;
					typ=ElementType::ELT_BAR;
					break;
						}
				case 5:	{
					dim=2;
					typ=ElementType::ELT_TRI;
					break;
						}
				case 9: {
					dim=2;
					typ=ElementType::ELT_QUAD;
					break;
						}
				case 10: {
					dim=3;
					typ=ElementType::ELT_TETRA;
					break;
						}
				case 12: {
					dim=3;
					typ=ElementType::ELT_HEXA;
					break;
						}
				case 13: {
					dim=3;
					typ=ElementType::ELT_PENTA;
					//reordreing penta
					vector<Id> elemcurreorder;
					elemcurreorder.push_back(elemcur[0]);
					elemcurreorder.push_back(elemcur[1]);
					elemcurreorder.push_back(elemcur[4]);
					elemcurreorder.push_back(elemcur[3]);
					elemcurreorder.push_back(elemcur[2]);
					elemcurreorder.push_back(elemcur[5]);
					elemcur=elemcurreorder;
					break;
						}
				case 14: {
					dim=3;
					typ=ElementType::ELT_PYRA;
					break;
						}

				default: {
					dim=0;
					typ=ElementType::ELT_UNDEFINED;
					break;
						}
				}
				if (dim==1) {
					Element1D* elem=new Element1D(veid.at(n), elemcur) ;
					femodel->set( elem);
				}
				if (dim==2) {
					Element2D* elem=new Element2D(veid.at(n), elemcur) ;
					femodel->set( elem);
				}
				else if (dim==3) {
					Element3D* elem=new Element3D(veid.at(n), elemcur) ;
					femodel->set( elem);
				}
				pos=curoff;
			}
			femodel->setMeshDef_NID();
		}

		template<typename T>
		bool ModelReader::loadVTKDataArray(tinyxml2::XMLElement* dataArrayElt, vector<T>& data, int size) {
			//
			// get NumberOfComponents 
			int numberOfComponents; 
			if (dataArrayElt->QueryIntAttribute("NumberOfComponents", &numberOfComponents) != tinyxml2::XML_NO_ERROR) 
				numberOfComponents = 1; 
			//get values
			string listValuesStr;
			if (dataArrayElt->GetText() != NULL)
				listValuesStr = string(dataArrayElt->GetText());
			else
				// empty data, this is fine
				return true;
			/*
			if (size==0) { //ThomasD: is this size computing really needed ? and this size counting do not match the way the string is parsed further (repeated spaces are not taken into account when parsing with "ln >> value"  but are counted several times here, and final spaces as well)
				// compute number of value from the string length
				string::size_type begin = 0;
				string::size_type end = listValuesStr.find(' ', begin);
				size=1;
				while (end != string::npos) {
					size++;
					begin = end + 1;
					end = listValuesStr.find(' ', begin);
				}
                size/=numberOfComponents; //ThomasD : size needs to be devided here as it is further multiplied when comparing with "(data.size() < (size_t) numberOfComponents*size)"
                }*/
			//
			istringstream listValuesis(listValuesStr); 
			int i = 0;
			std::string line;
			while(!listValuesis.eof() && !listValuesis.bad()) {
				std::getline(listValuesis, line);                        
				std::istringstream ln(line);
                T value;
				while ( ln >> value) { //i < numberOfComponents*size &&
					data.push_back(value);
					++i;
				}
			}

			// check size of data with expected size
			if (size>0 && data.size() != (size_t) numberOfComponents*size) { //ThomasD : is this really needed ?
				data.clear();
				return false;
			}
            
			return true;

		}

	}
}
