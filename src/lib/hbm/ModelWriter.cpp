#include "ModelWriter.h"



#include <sstream>


using namespace std;
namespace piper {
	namespace hbm {
		void ModelWriter::write(const string& filename, const FEModel *femodel, bool verbose) {
			if (verbose) {
				cout << "Export VTM file : " << endl;
				cout << "----------------- " << endl;
				cout << filename << endl;
			}
			if (writeVTK( fileparts( filename), femodel))
				cout << "SUCESS" << endl;
			else
				cout << "FAILURE" << endl;
		}

		bool ModelWriter::writeVTK(const FileParts filename, const FEModel *femodel) {	


			//
			stringstream s;
			// number of cells
			int nbcell=femodel->getNbElement3D()+femodel->getNbElement2D();
			// number of points
			int nbnodes=femodel->getNbNode();
			if (nbnodes==0) // no cell to export, use VTK type 1 for vertex cell type
				nbcell = nbnodes;
			vector< Id> vid=femodel->getListNid();

			//
			tinyxml2::XMLDocument vtudoc;
			tinyxml2::XMLDeclaration * decl = vtudoc.NewDeclaration( "1.0");
			vtudoc.LinkEndChild( decl );

			tinyxml2::XMLElement* initialElt = vtudoc.NewElement( "VTKFile" );
			initialElt->SetAttribute("type","UnstructuredGrid");
			initialElt->SetAttribute("version","0.1");
			initialElt->SetAttribute("byte_order","LittleEndian");
			vtudoc.LinkEndChild( initialElt);

			tinyxml2::XMLElement* gridElt = vtudoc.NewElement( "UnstructuredGrid" );
			initialElt->LinkEndChild( gridElt );
			// Piece
			tinyxml2::XMLElement* pieceElt = vtudoc.NewElement( "Piece" );
			pieceElt->SetAttribute("NumberOfPoints", nbnodes);
			pieceElt->SetAttribute("NumberOfCells", nbcell);
			gridElt->LinkEndChild( pieceElt );
			//
			// Point
			//
			tinyxml2::XMLElement* pointElt = vtudoc.NewElement( "Points" );
			pieceElt->LinkEndChild( pointElt );
			// DataArray Point coord
			vector<double> coord;
			for (int n=1; n<=nbnodes; n++) {
				coord.push_back( femodel->get<Node>( n)->getCoordX()) ;
				coord.push_back( femodel->get<Node>( n)->getCoordY()) ;
				coord.push_back( femodel->get<Node>( n)->getCoordZ()) ;
			}
			tinyxml2::XMLElement* dataArrayElt = vtudoc.NewElement( "DataArray" );
			// DataArray 			
			dataArrayElt->SetAttribute("Name","Points");
			dataArrayElt->SetAttribute("type","Float32");
			dataArrayElt->SetAttribute("NumberOfComponents",3);
			dataArrayElt->SetAttribute("format","ascii");
			pointElt->LinkEndChild( dataArrayElt );
			s.str( string() );
			s.clear();
			//if (type.compare("Float32")==0)
			s.setf(ios_base::scientific, ios_base::floatfield);
			for(vector<double>::const_iterator itt=coord.begin(); itt<coord.end(); ++itt) s << *itt<< " ";
			tinyxml2::XMLText* coordtext = vtudoc.NewText(  s.str().c_str());
			dataArrayElt->InsertEndChild(coordtext);




			// PointData NodeData
			tinyxml2::XMLElement* pointdataNodeData = vtudoc.NewElement( "PointData" );
			pointdataNodeData->SetAttribute("Scalars","nid");
			pieceElt->LinkEndChild( pointdataNodeData );
			tinyxml2::XMLElement* dataArrayEltNid = vtudoc.NewElement( "DataArray" );
			dataArrayEltNid->SetAttribute("Name","Nid");
			dataArrayEltNid->SetAttribute("type","UInt32");
			dataArrayEltNid->SetAttribute("NumberOfComponents",1);
			dataArrayEltNid->SetAttribute("format","ascii");
			pointdataNodeData->LinkEndChild( dataArrayEltNid );
			s.str( string() );
			s.clear();
			for(vector<Id>::const_iterator itt=vid.begin(); itt<vid.end(); ++itt) s << *itt<< " ";
			tinyxml2::XMLText* nidtext = vtudoc.NewText(  s.str().c_str());
			dataArrayEltNid->InsertEndChild(nidtext);

			////
			//// Cells
			////
			//if (!listpart.empty()) {
			//	//
			//	TiXmlElement* cellElt = new TiXmlElement( "Cells" );
			//	pieceElt->LinkEndChild( cellElt );
			//	// DataArray cells
			//	TiXmlElement* dataarraycellElt = new TiXmlElement( "DataArray" );
			//	dataarraycellElt->SetAttribute("type","Int32");
			//	dataarraycellElt->SetAttribute("Name","connectivity");
			//	dataarraycellElt->SetAttribute("format","ascii");
			//	dataarraycellElt->SetAttribute("RangeMin",0);
			//	dataarraycellElt->SetAttribute("RangeMax",nbnodes-1);
			//	cellElt->LinkEndChild( dataarraycellElt );
			//	// 
			//	vector<int> celltypes;
			//	vector<int> celloffset;
			//	vector<Eid> celleid;
			//	vector<Pid> cellpid;
			//	vector<FEM::ElementType> elttype;
			//	s.str( string() );
			//	s.clear();
			//	for(vector<string>::iterator it=listpart.begin(); it<listpart.end(); ++it) {
			//		Part * partcur=mesh->getPart(*it) ;
			//		if (partcur->getElement()->getNbElements() != 0) {
			//			partcur->convertNidtoIndexElementDef(mapnode) ;
			//			vector<Eid> listEid=partcur->getElement()->getListEid();
			//			for (vector<Eid>::const_iterator itt = listEid.begin(); itt != listEid.end(); ++itt) {
			//				celleid.push_back(*itt);
			//				cellpid.push_back(partcur->getpid());
			//				Elem curelem=partcur->getElement()->getElemEid(*itt);
			//				FEM::ElementType curtype = partcur->getElement()->getTypeEid(*itt);
			//				elttype.push_back(curtype);
			//				//int nbnid = uniqueValue<Nid>( curelem );
			//				int nbnid=curelem.size();
			//				celloffset.push_back(nbnid);
			//				vector<int> order=linspace<int>(0, nbnid-1, nbnid);
			//				if (curtype==FEM::HEXAHEDRON) {
			//					celltypes.push_back(VTK::VTK_HEXAHEDRON);
			//					order.clear();
			//					for (int n=0; n<nbnid; ++n) order.push_back(n);
			//				}
			//				else if (curtype==FEM::WEDGE) {
			//					celltypes.push_back(VTK::VTK_WEDGE);
			//					order.clear();
			//					order.push_back(0);order.push_back(1);order.push_back(4);order.push_back(3);order.push_back(2);order.push_back(5);
			//				}
			//				else if (curtype==FEM::TETRA) {
			//					celltypes.push_back(VTK::VTK_TETRA);
			//					order.clear();
			//					for (int n=0; n<nbnid; ++n) order.push_back(n);
			//				}
			//				else if (curtype==FEM::TRIANGLE || curtype==FEM::TRIANGLE_THICK) {
			//					celltypes.push_back(VTK::VTK_TRIANGLE);
			//					order.clear();
			//					for (int n=0; n<nbnid; ++n) order.push_back(n);
			//				}
			//				else if (curtype==FEM::QUAD || curtype==FEM::QUAD_THICK) {
			//					celltypes.push_back(VTK::VTK_QUAD);
			//					order.clear();
			//					for (int n=0; n<nbnid; ++n) order.push_back(n);
			//				}
			//				else cerr<< "undefined VTK type cell with " << curtype << " nodes" << endl;
			//				for (int n=0; n<nbnid; ++n) s << curelem.at(order.at(n))-1 << " ";
			//			}
			//		}
			//	}
			//	TiXmlText niddata(s.str().c_str());
			//	dataarraycellElt->InsertEndChild(niddata  );
			//	// offset cell
			//	vector<int> offsetsum;
			//	partial_sum(celloffset.begin(), celloffset.end(), back_inserter(offsetsum), std::plus<int>());
			//	TiXmlElement* dataoffsetcellElt = new TiXmlElement( "DataArray" );
			//	dataoffsetcellElt->SetAttribute("type","Int32");
			//	dataoffsetcellElt->SetAttribute("Name","offsets");
			//	dataoffsetcellElt->SetAttribute("format","ascii");
			//	dataoffsetcellElt->SetAttribute("RangeMin", *min_element(offsetsum.begin(),offsetsum.end()));
			//	dataoffsetcellElt->SetAttribute("RangeMax", *max_element(offsetsum.begin(),offsetsum.end()));
			//	cellElt->LinkEndChild( dataoffsetcellElt );
			//	s.str( string() );
			//	s.clear();
			//	for (size_t n=0; n<offsetsum.size(); ++n) s << offsetsum[n]<< " ";
			//	TiXmlText offdata(s.str().c_str());
			//	dataoffsetcellElt->InsertEndChild(offdata );
			//	// cell type
			//	TiXmlElement* datatypecellElt = new TiXmlElement( "DataArray" );
			//	datatypecellElt->SetAttribute("type","UInt8");
			//	datatypecellElt->SetAttribute("Name","types");
			//	datatypecellElt->SetAttribute("format","ascii");
			//	datatypecellElt->SetAttribute("RangeMin", *min_element(celltypes.begin(),celltypes.end()));
			//	datatypecellElt->SetAttribute("RangeMax", *max_element(celltypes.begin(),celltypes.end()));
			//	cellElt->LinkEndChild( datatypecellElt );
			//	s.str( string() );
			//	s.clear();
			//	for (size_t n=0; n<celltypes.size(); ++n) s << celltypes[n]<< " ";
			//	TiXmlText typedata(s.str().c_str());
			//	datatypecellElt->InsertEndChild(typedata  );
			//	// CellData ElementData
			//	TiXmlElement* celldataElementData = new TiXmlElement( "CellData" );
			//	celldataElementData->SetAttribute("Scalars","eid");
			//	pieceElt->LinkEndChild( celldataElementData );
			//	// DataArray eid
			//	writeDataArray<Nid>(celldataElementData, "eid", "UInt32", 1, celleid);
			//	// DataArray pid
			//	writeDataArray<Pid>(celldataElementData, "pid", "UInt32", 1, cellpid);
			//	// DataArray ElementType
			//	writeDataArray<FEM::ElementType>(celldataElementData, "element_type", "UInt32", 1, elttype);
			//	//
			//}
			//else {
			//	//
			//	TiXmlElement* cellElt = new TiXmlElement( "Cells" );
			//	pieceElt->LinkEndChild( cellElt );
			//	// DataArray cells
			//	TiXmlElement* dataarraycellElt = new TiXmlElement( "DataArray" );
			//	dataarraycellElt->SetAttribute("type","Int32");
			//	dataarraycellElt->SetAttribute("Name","connectivity");
			//	dataarraycellElt->SetAttribute("format","ascii");
			//	dataarraycellElt->SetAttribute("RangeMin",0);
			//	dataarraycellElt->SetAttribute("RangeMax",nbnodes-1);
			//	cellElt->LinkEndChild( dataarraycellElt );
			//	for (int n=0; n<nbcell; ++n) s << n << " ";
			//	TiXmlText niddata(s.str().c_str());
			//	dataarraycellElt->InsertEndChild(niddata  );
			//	// offset cell
			//	TiXmlElement* dataoffsetcellElt = new TiXmlElement( "DataArray" );
			//	dataoffsetcellElt->SetAttribute("type","Int32");
			//	dataoffsetcellElt->SetAttribute("Name","offsets");
			//	dataoffsetcellElt->SetAttribute("format","ascii");
			//	dataoffsetcellElt->SetAttribute("RangeMin", 1);
			//	dataoffsetcellElt->SetAttribute("RangeMax", nbnodes);
			//	cellElt->LinkEndChild( dataoffsetcellElt );
			//	s.str( string() );
			//	s.clear();
			//	for (int n=0; n<nbcell; ++n) s << n+1 << " ";
			//	TiXmlText offdata(s.str().c_str());
			//	dataoffsetcellElt->InsertEndChild(offdata );
			//	// cell type
			//	TiXmlElement* datatypecellElt = new TiXmlElement( "DataArray" );
			//	datatypecellElt->SetAttribute("type","UInt8");
			//	datatypecellElt->SetAttribute("Name","types");
			//	datatypecellElt->SetAttribute("format","ascii");
			//	datatypecellElt->SetAttribute("RangeMin", 0);
			//	datatypecellElt->SetAttribute("RangeMax", nbnodes-1);
			//	cellElt->LinkEndChild( datatypecellElt );
			//	s.str( string() );
			//	s.clear();
			//	for (int n=0; n<nbcell; ++n) s << VTK::VTK_VERTEX << " ";
			//	TiXmlText typedata(s.str().c_str());
			//	datatypecellElt->InsertEndChild(typedata  );
			//	//// CellData ElementData
			//	//TiXmlElement* celldataElementData = new TiXmlElement( "CellData" );
			//	//celldataElementData->SetAttribute("Scalars","eid");
			//	//pieceElt->LinkEndChild( celldataElementData );
			//	//// DataArray eid
			//	//writeDataArray<Nid>(celldataElementData, "eid", "UInt32", 1, celleid);
			//	//// DataArray pid
			//	//writeDataArray<Pid>(celldataElementData, "pid", "UInt32", 1, cellpid);
			//	//// DataArray ElementType
			//	//writeDataArray<FEM::ElementType>(celldataElementData, "element_type", "UInt32", 1, elttype);
			//}
			if (tinyxml2::XML_NO_ERROR  == vtudoc.SaveFile( filename.fullname().c_str() ))
				return true;
			else
				return false;
		}

		template<typename T>
		void ModelWriter::writeDataArray(tinyxml2::XMLElement * elt, const string name, const string type, int nbcomponent, const vector<T> & data) {
			stringstream s;
			// DataArray 
			
			dataArrayElt->SetAttribute("Name",name.c_str());
			dataArrayElt->SetAttribute("type",type.c_str());
			dataArrayElt->SetAttribute("NumberOfComponents",nbcomponent);
			   dataArrayElt->SetAttribute("format","ascii");
			elt->LinkEndChild( dataArrayElt );
			s.str( string() );
			s.clear();
			if (type.compare("Float32")==0)
				s.setf(ios_base::scientific, ios_base::floatfield);
			for(typename vector<T>::const_iterator itt=data.begin(); itt<data.end(); ++itt) s << *itt<< " ";
			tinyxml2::XMLText datatext(s.str().c_str());
			dataArrayElt->InsertEndChild(datatext );
		}


	}
}