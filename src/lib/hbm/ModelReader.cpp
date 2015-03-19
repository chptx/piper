#include "ModelReader.h"
#ifdef _OPENMP
#include "omp.h"
#endif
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
				if (!loadVTKDataArray(element, vcoord,nbpoints)) {
					ss << "[FAILED] Failed to read Points DataArray Points" << endl;
					return false;
				}
			}
			else {
				ss << "[FAILED] No DataArray Points" << endl;
				return false;
			}

			// get node id, get group nodes and get group of group
			element = model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece")
				->FirstChildElement("PointData");
			vector<Id> vnid;
			vector<Id> sidgn, sidgg;
			while (element != NULL) {
				string curdata=element->Attribute("Scalars");
				if (curdata=="nid") {
					if (element->FirstChildElement("DataArray")->Attribute("Name","nid")) {
						if (!loadVTKDataArray(element->FirstChildElement("DataArray"), vnid, nbpoints)) {
							ss << "[FAILED] Failed to read PointData DataArray nid "<< endl;
							return false;
						}
					}
				}
				else if (curdata=="GroupNode") {
					tinyxml2::XMLElement* elementG = element->FirstChildElement("DataArray");
					while(elementG != NULL) {
						string curname=elementG->Attribute("Name");
						Id curid=atoi(curname.substr(curname.find_last_of("_")+1, string::npos).c_str());
						curname = curname.substr(0,curname.find_last_of("_"));
						sidgn.clear();
						loadVTKDataArray(elementG, sidgn);
						GroupNode* gn=new GroupNode( curid);
						set<Id> sid(sidgn.begin(), sidgn.end());
						gn->set( sid);
						femodel->set( gn);
						elementG = elementG->NextSiblingElement("DataArray");
					}
				}
				else if (curdata=="GroupGroup") {
					tinyxml2::XMLElement* elementG = element->FirstChildElement("DataArray");
					while(elementG != NULL) {
						string curname=elementG->Attribute("Name");
						Id curid=atoi(curname.substr(curname.find_last_of("_")+1, string::npos).c_str());
						curname = curname.substr(0,curname.find_last_of("_"));
						sidgg.clear();
						loadVTKDataArray(elementG, sidgg);
						GroupGroups* gn=new GroupGroups( curid);
						set<Id> sid(sidgg.begin(), sidgg.end());
						gn->set( sid);
						femodel->set( gn);
						elementG = elementG->NextSiblingElement("DataArray");
					}
				}

				element = element->NextSiblingElement("PointData");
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





			// get element eid, ge1D, ge2D,ge3D
			element =  model.FirstChildElement("VTKFile")->FirstChildElement("UnstructuredGrid")->FirstChildElement("Piece")
				->FirstChildElement("CellData");
			vector<Id> veid;
			vector<Id> sidg;
			while (element != NULL) {
				string curdata=element->Attribute("Scalars");
				if (curdata=="eid") {
					if (element->FirstChildElement("DataArray")->Attribute("Name","eid")) {
						if (!loadVTKDataArray(element->FirstChildElement("DataArray"), veid, nbcells)) {
							ss << "[FAILED] Failed to read CellData DataArray eid "<< endl;
							return false;
						}
					}
				}
				else if (curdata=="GroupElement1D") {
					tinyxml2::XMLElement* elementG = element->FirstChildElement("DataArray");
					while(elementG != NULL) {
						string curname=elementG->Attribute("Name");
						Id curid=atoi(curname.substr(curname.find_last_of("_")+1, string::npos).c_str());
						curname = curname.substr(0,curname.find_last_of("_"));
						sidg.clear();
						loadVTKDataArray(elementG, sidg);
						GroupElements1D* gn=new GroupElements1D( curid);
						set<Id> sid(sidg.begin(), sidg.end());
						gn->set( sid);
						femodel->set( gn);
						elementG = elementG->NextSiblingElement("DataArray");
					}
				}
				else if (curdata=="GroupElement2D") {
					tinyxml2::XMLElement* elementG = element->FirstChildElement("DataArray");
					while(elementG != NULL) {
						string curname=elementG->Attribute("Name");
						Id curid=atoi(curname.substr(curname.find_last_of("_")+1, string::npos).c_str());
						curname = curname.substr(0,curname.find_last_of("_"));
						sidg.clear();
						loadVTKDataArray(elementG, sidg);
						GroupElements2D* gn=new GroupElements2D( curid);
						set<Id> sid(sidg.begin(), sidg.end());
						gn->set( sid);
						femodel->set( gn);
						elementG = elementG->NextSiblingElement("DataArray");

					}
				}
				else if (curdata=="GroupElement3D") {
					tinyxml2::XMLElement* elementG = element->FirstChildElement("DataArray");
					while(elementG != NULL) {
						string curname=elementG->Attribute("Name");
						Id curid=atoi(curname.substr(curname.find_last_of("_")+1, string::npos).c_str());
						curname = curname.substr(0,curname.find_last_of("_"));
						sidg.clear();
						loadVTKDataArray(elementG, sidg);
						GroupElements3D* gn=new GroupElements3D( curid);
						set<Id> sid(sidg.begin(), sidg.end());
						gn->set( sid);
						femodel->set( gn);
						elementG = elementG->NextSiblingElement("DataArray");

					}
				}
				element = element->NextSiblingElement("CellData");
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
				switch(dim){
                    case 1 : {
					    Element1D* elem=new Element1D(veid.at(n), elemcur) ;
					    femodel->set( elem);
                        break;
				    }
                    case 2 : {
					    Element2D* elem=new Element2D(veid.at(n), elemcur) ;
					    femodel->set( elem);
                        break;
				    }
                    case 3: {
					    Element3D* elem=new Element3D(veid.at(n), elemcur) ;
					    femodel->set( elem);
                        break;
							}
				}

				pos=curoff;
			}

			// get group nodes


			// get group E1D

			// get group E2D

			// get group E3D

			// get group of group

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
		
            //istringstream listValuesis(listValuesStr); 
			//int i = 0;
			//std::string line;
            //std::string linesConcat;
			//while(!listValuesis.eof() && !listValuesis.bad()) {
			//	std::getline(listValuesis, line);
            //   linesConcat.append(line).append(" ");
            // }

#ifdef _OPENMP
            int max_threads = omp_get_max_threads();

            std::vector<std::pair<std::string, vector<T> > > chunks;
            chunks.reserve(max_threads); 
            size_t chunk_size = listValuesStr.size() / max_threads;

            string::size_type cur_iter = 0;
			string::size_type last_iter = 0; 
            for(int i = 0; i < max_threads - 1; ++i)
            {
                if(cur_iter==string::npos){
                    chunks.push_back(std::make_pair(std::string(),vector<T>()));
                }
                else{
                    last_iter=listValuesStr.find(' ',cur_iter+chunk_size);
                    chunks.push_back(std::make_pair(listValuesStr.substr(cur_iter,last_iter-cur_iter),vector<T>()));
                    cur_iter=last_iter;
                }
            }
             if(cur_iter==string::npos)
                    chunks.push_back(std::make_pair(std::string(),vector<T>()));
             else
                chunks.push_back(std::make_pair(listValuesStr.substr(cur_iter,string::npos),vector<T>()));

            int dataInitialSize=data.size();

            #pragma omp parallel shared(chunks) 
            {
                #pragma omp for

                for(int i = 0; i < max_threads; ++i){

                    istringstream listValuesis(chunks[i].first); 
			        std::string line;
                    std::string linesConcat;
			        while(!listValuesis.eof() && !listValuesis.bad()) {
			    	    std::getline(listValuesis, line);
                       linesConcat.append(line).append(" ");
                     }

                    std::istringstream ln(linesConcat);


                    T value;
				    while ( ln >> value) { 
					    chunks[i].second.push_back(value);
				    }
                }

                #pragma omp barrier
                #pragma omp single
                {
                    std::size_t nbElements=0;
                    for(auto it=chunks.begin();it!=chunks.end();it++) {nbElements+=(*it).second.size();}
                    data.resize(data.size()+nbElements);
                }

                #pragma omp barrier
                #pragma omp for
                for(int i=0;i<chunks.size();++i){//auto it=chunks.begin();it!=chunks.end();it++) {
                    int startingIt = dataInitialSize;
                    for(int k=0; k< i;++k){startingIt+=chunks[k].second.size();}
                    for(int j=0;j<chunks[i].second.size();++j){
                        data[startingIt+j] = chunks[i].second[j];
                    }
                }
            }

           

#else
                istringstream listValuesis(listValuesStr); 
			    int i = 0;
			    std::string line;
                std::string linesConcat;
			    while(!listValuesis.eof() && !listValuesis.bad()) {
			    	std::getline(listValuesis, line);
                   linesConcat.append(line).append(" ");
                 }
                std::istringstream ln(linesConcat);
                T value;
				while ( ln >> value) { //i < numberOfComponents*size &&
					data.push_back(value);
					++i;
				}
#endif

				
			//}

			// check size of data with expected size
			if (size>0 && data.size() != (size_t) numberOfComponents*size) { //ThomasD : is this really needed ?
				data.clear();
				return false;
			}
            
			return true;

		}

	}
}
