#include "ModelWriter.h"



#include <sstream>
#include <numeric>

using namespace std;
namespace piper {
	namespace hbm {
		void ModelWriter::write(const string& filename, const FEModel *femodel, bool verbose) {
			if (verbose) {
				cout << "Export VTK file : " << endl;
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
			int nbcell=femodel->getNbElement3D()+femodel->getNbElement2D()+femodel->getNbElement1D();
			// number of points
			int nbnodes=femodel->getNbNode();
			bool spycell=true;
			if (nbcell==0) {// no cell to export, use VTK type 1 for vertex cell type
				nbcell = nbnodes;
				spycell=false;
			}
			vector< Id> vid=femodel->getListNid();

			//
			tinyxml2::XMLDocument vtudoc;
			tinyxml2::XMLDeclaration * decl = vtudoc.NewDeclaration( );
			vtudoc.LinkEndChild( decl );
			decl->SetValue("xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"no\"");

			tinyxml2::XMLElement* VTKFileElt = vtudoc.NewElement( "VTKFile" );
			VTKFileElt->SetAttribute("type","UnstructuredGrid");
			VTKFileElt->SetAttribute("version","0.1");
			VTKFileElt->SetAttribute("byte_order","LittleEndian");
			vtudoc.LinkEndChild( VTKFileElt);

			tinyxml2::XMLElement* gridElt = vtudoc.NewElement( "UnstructuredGrid" );
			VTKFileElt->LinkEndChild( gridElt );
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
			tinyxml2::XMLElement* dataArrayPoint = vtudoc.NewElement( "DataArray" );
			// DataArray 			
			dataArrayPoint->SetAttribute("Name","Points");
			dataArrayPoint->SetAttribute("type","Float32");
			dataArrayPoint->SetAttribute("NumberOfComponents",3);
			dataArrayPoint->SetAttribute("format","ascii");
			pointElt->LinkEndChild( dataArrayPoint );
			s.str( string() );
			s.clear();
			//if (type.compare("Float32")==0)
			s.setf(ios_base::scientific, ios_base::floatfield);
			for(vector<double>::const_iterator itt=coord.begin(); itt<coord.end(); ++itt) s << *itt<< " ";
			tinyxml2::XMLText* coordtext = vtudoc.NewText(  s.str().c_str());
			dataArrayPoint->InsertEndChild(coordtext);




			// PointData NodeData
			tinyxml2::XMLElement* pointdataNid = vtudoc.NewElement( "PointData" );
			pointdataNid->SetAttribute("Scalars","nid");
			pieceElt->LinkEndChild( pointdataNid );
			tinyxml2::XMLElement* dataArrayNid = vtudoc.NewElement( "DataArray" );
			dataArrayNid->SetAttribute("Name","nid");
			dataArrayNid->SetAttribute("type","UInt32");
			dataArrayNid->SetAttribute("NumberOfComponents",1);
			dataArrayNid->SetAttribute("format","ascii");
			pointdataNid->LinkEndChild( dataArrayNid );
			s.str( string() );
			s.clear();
			for(vector<Id>::const_iterator itt=vid.begin(); itt<vid.end(); ++itt) s << *itt<< " ";
			tinyxml2::XMLText* nidtext = vtudoc.NewText(  s.str().c_str());
			dataArrayNid->InsertEndChild(nidtext);


			//
			// Cells
			//
			if (spycell) {
				//
				tinyxml2::XMLElement* cellElt = vtudoc.NewElement( "Cells" );
				pieceElt->LinkEndChild( cellElt );
				// DataArray cells
				tinyxml2::XMLElement* dataarraycellElt = vtudoc.NewElement( "DataArray" );
				dataarraycellElt->SetAttribute("type","Int32");
				dataarraycellElt->SetAttribute("Name","connectivity");
				dataarraycellElt->SetAttribute("format","ascii");
				dataarraycellElt->SetAttribute("RangeMin",0);
				dataarraycellElt->SetAttribute("RangeMax",nbnodes-1);
				cellElt->LinkEndChild( dataarraycellElt );
				// 
				vector<int> celltypes;
				vector<int> celloffset;
				vector<Id> celleid;
				vector<ElementType> elttype;
				s.str( string() );
				s.clear();
				// Element2D
				const Elements1D elem1D=femodel->getElements1D();
				for (Elements1D::const_iterator ite=elem1D.begin(); ite!=elem1D.end(); ++ite) {
					celleid.push_back( ite->first);
					const Element1D* curelem= ite->second;
					int nbnid=curelem->size();
					celloffset.push_back(nbnid);
					vector<int> order=linspace<int>(0, nbnid-1, nbnid);
					celltypes.push_back(VTK_Cell_Type::VTK_LINE);
					order.clear();
					for (int n=0; n<nbnid; ++n) order.push_back(n);
					for (int n=0; n<nbnid; ++n) s << curelem->get().at(order.at(n))-1 << " ";
				}

				// Element2D
				const Elements2D elem2D=femodel->getElements2D();
				for (Elements2D::const_iterator ite=elem2D.begin(); ite!=elem2D.end(); ++ite) {
					celleid.push_back( ite->first);
					const Element2D* curelem= ite->second;
					int nbnid=curelem->size();
					celloffset.push_back(nbnid);
					vector<int> order=linspace<int>(0, nbnid-1, nbnid);
					if (curelem->getType()==ElementType::ELT_QUAD || curelem->getType()==ElementType::ELT_QUAD_THICK) {
						celltypes.push_back(VTK_Cell_Type::VTK_QUAD);
						order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
					}
					else if (curelem->getType()==ElementType::ELT_TRI || curelem->getType()==ElementType::ELT_TRI_THICK) {
						celltypes.push_back(VTK_Cell_Type::VTK_TRIANGLE);
						order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
					}
					for (int n=0; n<nbnid; ++n) s << curelem->get().at(order.at(n))-1 << " ";
				}
				// Element3D
				const Elements3D elem3D=femodel->getElements3D();
				for (Elements3D::const_iterator ite=elem3D.begin(); ite!=elem3D.end(); ++ite) {
					celleid.push_back( ite->first);
					const Element3D* curelem= ite->second;
					int nbnid=curelem->size();
					celloffset.push_back(nbnid);
					vector<int> order=linspace<int>(0, nbnid-1, nbnid);
					if (curelem->getType()==ElementType::ELT_HEXA) {
						celltypes.push_back(VTK_Cell_Type::VTK_HEXAHEDRON);
						//order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
					}
					else if (curelem->getType()==ElementType::ELT_PENTA) { // WEDGE in LSDyna and VTK are not consistent, Pamcrash??, Radioss?? TOFIX!!
						celltypes.push_back(VTK_Cell_Type::VTK_WEDGE);
						order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
						//order.push_back(0);order.push_back(1);order.push_back(4);order.push_back(3);order.push_back(2);order.push_back(5);
					}
					else if (curelem->getType()==ElementType::ELT_PYRA) {
						celltypes.push_back(VTK_Cell_Type::VTK_PYRAMID);
						order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
					}
					else if (curelem->getType()==ElementType::ELT_TETRA) {
						celltypes.push_back(VTK_Cell_Type::VTK_TETRA);
						order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
					}
					for (int n=0; n<nbnid; ++n) s << curelem->get().at(order.at(n))-1 << " ";
				}
				tinyxml2::XMLText* niddata = vtudoc.NewText(  s.str().c_str());
				dataarraycellElt->InsertEndChild(niddata);

				// offset cell
				vector<int> offsetsum;
				partial_sum(celloffset.begin(), celloffset.end(), back_inserter(offsetsum), std::plus<int>());
				tinyxml2::XMLElement* DataArrayOffSet = vtudoc.NewElement( "DataArray" );
				DataArrayOffSet->SetAttribute("type","Int32");
				DataArrayOffSet->SetAttribute("Name","offsets");
				DataArrayOffSet->SetAttribute("format","ascii");
				DataArrayOffSet->SetAttribute("RangeMin", *min_element(offsetsum.begin(),offsetsum.end()));
				DataArrayOffSet->SetAttribute("RangeMax", *max_element(offsetsum.begin(),offsetsum.end()));
				cellElt->LinkEndChild( DataArrayOffSet );
				s.str( string() );
				s.clear();
				for (size_t n=0; n<offsetsum.size(); ++n) s << offsetsum[n]<< " ";
				tinyxml2::XMLText* offdata = vtudoc.NewText(s.str().c_str());
				DataArrayOffSet->InsertEndChild(offdata );

				// cell type
				tinyxml2::XMLElement* DataArrayType = vtudoc.NewElement( "DataArray" );
				DataArrayType->SetAttribute("type","UInt8");
				DataArrayType->SetAttribute("Name","types");
				DataArrayType->SetAttribute("format","ascii");
				DataArrayType->SetAttribute("RangeMin", *min_element(celltypes.begin(),celltypes.end()));
				DataArrayType->SetAttribute("RangeMax", *max_element(celltypes.begin(),celltypes.end()));
				cellElt->LinkEndChild( DataArrayType );
				s.str( string() );
				s.clear();
				for (size_t n=0; n<celltypes.size(); ++n) s << celltypes[n]<< " ";
				tinyxml2::XMLText* typedata = vtudoc.NewText(s.str().c_str());
				DataArrayType->InsertEndChild(typedata  );
				//
				// CellData ElementData
				tinyxml2::XMLElement* CellDataElt = vtudoc.NewElement( "CellData" );
				CellDataElt->SetAttribute("Scalars","eid");
				pieceElt->LinkEndChild( CellDataElt );
				tinyxml2::XMLElement* dataArrayEltNid = vtudoc.NewElement( "DataArray" );
				dataArrayEltNid->SetAttribute("Name","eid");
				dataArrayEltNid->SetAttribute("type","UInt32");
				dataArrayEltNid->SetAttribute("NumberOfComponents",1);
				dataArrayEltNid->SetAttribute("format","ascii");
				CellDataElt->LinkEndChild( dataArrayEltNid );
				s.str( string() );
				s.clear();
				for(vector<Id>::const_iterator itt=celleid.begin(); itt<celleid.end(); ++itt) s << *itt<< " ";
				tinyxml2::XMLText* eidtext = vtudoc.NewText(  s.str().c_str());
				dataArrayEltNid->InsertEndChild(eidtext);



			}
			else {
				//
				tinyxml2::XMLElement* cellElt = vtudoc.NewElement( "Cells" );
				pieceElt->LinkEndChild( cellElt );
				// DataArray cells
				tinyxml2::XMLElement* dataarraycellElt = vtudoc.NewElement( "DataArray" );
				dataarraycellElt->SetAttribute("type","Int32");
				dataarraycellElt->SetAttribute("Name","connectivity");
				dataarraycellElt->SetAttribute("format","ascii");
				dataarraycellElt->SetAttribute("RangeMin",0);
				dataarraycellElt->SetAttribute("RangeMax",nbnodes-1);
				cellElt->LinkEndChild( dataarraycellElt );
				s.str( string() );
				s.clear();
				for (int n=0; n<nbcell; ++n) s << n << " ";
				tinyxml2::XMLText* niddata = vtudoc.NewText(  s.str().c_str());
				dataarraycellElt->InsertEndChild(niddata);

				// offset cell
				tinyxml2::XMLElement* DataArrayOffSet = vtudoc.NewElement( "DataArray" );
				DataArrayOffSet->SetAttribute("type","Int32");
				DataArrayOffSet->SetAttribute("Name","offsets");
				DataArrayOffSet->SetAttribute("format","ascii");
				DataArrayOffSet->SetAttribute("RangeMin", 1);
				DataArrayOffSet->SetAttribute("RangeMax", nbcell);
				cellElt->LinkEndChild( DataArrayOffSet );
				s.str( string() );
				s.clear();
				for (int n=0; n<nbcell; ++n) s << n+1 << " ";
				tinyxml2::XMLText* offdata = vtudoc.NewText(s.str().c_str());
				DataArrayOffSet->InsertEndChild(offdata );

				// cell type
				tinyxml2::XMLElement* DataArrayType = vtudoc.NewElement( "DataArray" );
				DataArrayType->SetAttribute("type","UInt8");
				DataArrayType->SetAttribute("Name","types");
				DataArrayType->SetAttribute("format","ascii");
				DataArrayType->SetAttribute("RangeMin", VTK_Cell_Type::VTK_VERTEX);
				DataArrayType->SetAttribute("RangeMax", VTK_Cell_Type::VTK_VERTEX);
				cellElt->LinkEndChild( DataArrayType );
				s.str( string() );
				s.clear();
				for (int n=0; n<nbcell; ++n) s << VTK_Cell_Type::VTK_VERTEX<< " ";
				tinyxml2::XMLText* typedata = vtudoc.NewText(s.str().c_str());
				DataArrayType->InsertEndChild(typedata  );

				//
				// CellData ElementData
				tinyxml2::XMLElement* CellDataElt = vtudoc.NewElement( "CellData" );
				CellDataElt->SetAttribute("Scalars","eid");
				pieceElt->LinkEndChild( CellDataElt );
				tinyxml2::XMLElement* dataArrayEltNid = vtudoc.NewElement( "DataArray" );
				dataArrayEltNid->SetAttribute("Name","eid");
				dataArrayEltNid->SetAttribute("type","UInt32");
				dataArrayEltNid->SetAttribute("NumberOfComponents",1);
				dataArrayEltNid->SetAttribute("format","ascii");
				CellDataElt->LinkEndChild( dataArrayEltNid );
				s.str( string() );
				s.clear();
				for(vector<Id>::const_iterator itt=vid.begin(); itt<vid.end(); ++itt) s << *itt<< " ";
				tinyxml2::XMLText* eidtext = vtudoc.NewText(  s.str().c_str());
				dataArrayEltNid->InsertEndChild(eidtext);
			}


			// GroupNode
			if (femodel->getNbGroupNode() > 0) {
				ContGroupNodes::const_iterator itg;
				for(itg=femodel->getGroupNodes().begin(); itg!=femodel->getGroupNodes().end(); ++itg) {
					string gname=itg->second->getName() + "_GNode_" + to_string(itg->second->getId());
					SId sid=itg->second->get();
					writeGroupInPiece( vtudoc, VTKFileElt, gname, sid);
				}
			}
			// Group of Group
			if (femodel->getNbGroupGroups() > 0) {
				ContGroupGroups::const_iterator itg;
				for(itg=femodel->getGroupGroups().begin(); itg!=femodel->getGroupGroups().end(); ++itg) {
					string gname=itg->second->getName() + "_GGroups_" + to_string(itg->second->getId());
					SId sid=itg->second->get();
					writeGroupInPiece( vtudoc, VTKFileElt, gname, sid);
				}
			}

			// Group Element1D
			if (femodel->getNbGroupNode() > 0) {
				ContGroupElements1D::const_iterator itg;
				for(itg=femodel->getGroupElements1D().begin(); itg!=femodel->getGroupElements1D().end(); ++itg) {
					string gname=itg->second->getName() + "_GElement1D_" + to_string(itg->second->getId());
					SId sid=itg->second->get();
					writeGroupInPiece( vtudoc, VTKFileElt, gname, sid);
				}
			}

			// Group Element2D
			if (femodel->getNbGroupNode() > 0) {
				ContGroupElements2D::const_iterator itg;
				for(itg=femodel->getGroupElements2D().begin(); itg!=femodel->getGroupElements2D().end(); ++itg) {
					string gname=itg->second->getName() + "_GElement2D_" + to_string(itg->second->getId());
					SId sid=itg->second->get();
					writeGroupInPiece( vtudoc, VTKFileElt, gname, sid);
				}
			}


			// Group Element3D
			if (femodel->getNbGroupNode() > 0) {
				ContGroupElements3D::const_iterator itg;
				for(itg=femodel->getGroupElements3D().begin(); itg!=femodel->getGroupElements3D().end(); ++itg) {
					string gname=itg->second->getName() + "_GElement3D_" + to_string(itg->second->getId());
					SId sid=itg->second->get();
					writeGroupInPiece( vtudoc, VTKFileElt, gname, sid);
				}
			}


			if (tinyxml2::XML_NO_ERROR  == vtudoc.SaveFile( filename.fullname().c_str() ))
				return true;
			else
				return false;
		}

		void ModelWriter::writeGroupInPiece( tinyxml2::XMLDocument& vtudoc, tinyxml2::XMLElement* VTKFileElt, const std::string& name, SId& sid) {
			tinyxml2::XMLText* sidtext;
			tinyxml2::XMLElement* EmptycellElt;
			tinyxml2::XMLElement* dataelt;
			tinyxml2::XMLText* polyvertex1;
			tinyxml2::XMLText* polyvertex2;
			tinyxml2::XMLText* polyvertex3;
			tinyxml2::XMLElement* pieceElt;
			tinyxml2::XMLElement* dataArrayPoint;
			stringstream s;
			s.str( string() );

			tinyxml2::XMLElement* gridElt = vtudoc.NewElement( "UnstructuredGrid" );
			VTKFileElt->LinkEndChild( gridElt );


			// Piece
			int nb=sid.size();
			pieceElt = vtudoc.NewElement( "Piece" );
			pieceElt->SetAttribute("NumberOfPoints", nb);
			pieceElt->SetAttribute("NumberOfCells", 1);
			gridElt->LinkEndChild( pieceElt );

			tinyxml2::XMLElement* pointElt = vtudoc.NewElement( "Points" );
			pieceElt->LinkEndChild( pointElt );
			dataArrayPoint = vtudoc.NewElement( "DataArray" );
			// DataArray 			
			dataArrayPoint->SetAttribute("Name",name.c_str());
			dataArrayPoint->SetAttribute("type","UInt32");
			dataArrayPoint->SetAttribute("NumberOfComponents",1);
			dataArrayPoint->SetAttribute("format","ascii");
			pointElt->LinkEndChild( dataArrayPoint );
			s.str( string() );
			s.clear();
			s.setf(ios_base::scientific, ios_base::floatfield);
			for(SId::const_iterator itt=sid.begin(); itt!=sid.end(); ++itt) s << *itt<< " ";
			sidtext = vtudoc.NewText(  s.str().c_str());
			dataArrayPoint->InsertEndChild(sidtext);
			//
			EmptycellElt = vtudoc.NewElement( "Cells" );
			pieceElt->LinkEndChild( EmptycellElt );
			dataelt = vtudoc.NewElement( "DataArray" );
			dataelt->SetAttribute("type","Int32");
			dataelt->SetAttribute("Name","connectivity");
			dataelt->SetAttribute("format","ascii");
			dataelt->SetAttribute("RangeMin",0);
			dataelt->SetAttribute("RangeMax",nb-1);
			EmptycellElt->LinkEndChild( dataelt );
			s.str( string() );
			s.clear();
			for(size_t n=0; n<sid.size(); n++) s << n << " ";
			polyvertex1 = vtudoc.NewText(  s.str().c_str());
			dataelt->InsertEndChild(polyvertex1);
			// offset cell
			dataelt = vtudoc.NewElement( "DataArray" );
			dataelt->SetAttribute("type","Int32");
			dataelt->SetAttribute("Name","offsets");
			dataelt->SetAttribute("format","ascii");
            dataelt->SetAttribute("RangeMin", (int)sid.size()-1);
            dataelt->SetAttribute("RangeMax", (int)sid.size()-1);
			EmptycellElt->LinkEndChild( dataelt );
			s.str( string() );
			s.clear();
			s << sid.size()-1 << " ";
			polyvertex2 = vtudoc.NewText(s.str().c_str());
			dataelt->InsertEndChild(polyvertex2 );
			// cell type
			dataelt = vtudoc.NewElement( "DataArray" );
			dataelt->SetAttribute("type","UInt8");
			dataelt->SetAttribute("Name","types");
			dataelt->SetAttribute("format","ascii");
			dataelt->SetAttribute("RangeMin", VTK_Cell_Type::VTK_POLY_VERTEX);
			dataelt->SetAttribute("RangeMax", VTK_Cell_Type::VTK_POLY_VERTEX);
			EmptycellElt->LinkEndChild( dataelt );
			s.str( string() );
			s.clear();
			s << VTK_Cell_Type::VTK_POLY_VERTEX<< " ";
			polyvertex3 = vtudoc.NewText(s.str().c_str());
			dataelt->InsertEndChild(polyvertex3 );

		}

	}
}
