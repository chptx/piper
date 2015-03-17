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

			// GroupNode
			if (femodel->getNbGroupNode() > 0) {
					tinyxml2::XMLElement* pointdataGnode = vtudoc.NewElement( "PointData" );
					pointdataGnode->SetAttribute("Scalars","GroupNode");				
					pieceElt->LinkEndChild( pointdataGnode );

					ContGroupNodes::const_iterator itg;
					for(itg=femodel->getGroupNodes().begin(); itg!=femodel->getGroupNodes().end(); ++itg) {
						string gname=itg->second->getName() + "_" + to_string(itg->second->getId());
						tinyxml2::XMLElement* dataArrayGNode = vtudoc.NewElement( "DataArray" );
						dataArrayGNode->SetAttribute("Name",gname.c_str());
						dataArrayGNode->SetAttribute("type","UInt32");
						dataArrayGNode->SetAttribute("NumberOfComponents",1);
						dataArrayGNode->SetAttribute("format","ascii");
						pointdataGnode->LinkEndChild( dataArrayGNode );
						//
						s.str( string() );
						s.clear();
						for(SId::const_iterator itt=femodel->getGroupNodes().curDef( itg)->get().begin(); itt!=femodel->getGroupNodes().curDef( itg)->get().end(); ++itt)
							s << *itt<< " ";
						tinyxml2::XMLText* gnidtext = vtudoc.NewText(  s.str().c_str());
						dataArrayGNode->InsertEndChild(gnidtext);
					}
			}
				// Group of Group
				if (femodel->getNbGroupGroups() > 0) {
					tinyxml2::XMLElement* pointdataGG = vtudoc.NewElement( "PointData" );
					pointdataGG->SetAttribute("Scalars","GroupGroup");				
					pieceElt->LinkEndChild( pointdataGG );

					ContGroupGroups::const_iterator itg;
					for(itg=femodel->getGroupGroups().begin(); itg!=femodel->getGroupGroups().end(); ++itg) {
						string gname=itg->second->getName() + "_" + to_string(itg->second->getId());
						tinyxml2::XMLElement* dataArrayGG = vtudoc.NewElement( "DataArray" );
						dataArrayGG->SetAttribute("Name",gname.c_str());
						dataArrayGG->SetAttribute("type","UInt32");
						dataArrayGG->SetAttribute("NumberOfComponents",1);
						dataArrayGG->SetAttribute("format","ascii");
						pointdataGG->LinkEndChild( dataArrayGG );
						//
						s.str( string() );
						s.clear();
						for(SId::const_iterator itt=femodel->getGroupGroups().curDef( itg)->get().begin(); itt!=femodel->getGroupGroups().curDef( itg)->get().end(); ++itt)
							s << *itt<< " ";
						tinyxml2::XMLText* GG = vtudoc.NewText(  s.str().c_str());
						dataArrayGG->InsertEndChild(GG);
					}
				}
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
						order.clear();
						for (int n=0; n<nbnid; ++n) order.push_back(n);
					}
					else if (curelem->getType()==ElementType::ELT_PENTA) { // WEDGE in LSDyna and VTK are not consistent, Pamcrash??, Radioss?? TOFIX!!
						celltypes.push_back(VTK_Cell_Type::VTK_WEDGE);
						order.clear();
						order.push_back(0);order.push_back(1);order.push_back(4);order.push_back(3);order.push_back(2);order.push_back(5);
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


				// Group Element1D
				if (femodel->getNbGroupNode() > 0) {
					tinyxml2::XMLElement* pointdataGE1D = vtudoc.NewElement( "CellData" );
					pointdataGE1D->SetAttribute("Scalars","GroupElement1D");				
					pieceElt->LinkEndChild( pointdataGE1D );

					ContGroupElements1D::const_iterator itg;
					for(itg=femodel->getGroupElements1D().begin(); itg!=femodel->getGroupElements1D().end(); ++itg) {
						string gname=itg->second->getName() + "_" + to_string(itg->second->getId());
						tinyxml2::XMLElement* dataArrayGE1D = vtudoc.NewElement( "DataArray" );
						dataArrayGE1D->SetAttribute("Name",gname.c_str());
						dataArrayGE1D->SetAttribute("type","UInt32");
						dataArrayGE1D->SetAttribute("NumberOfComponents",1);
						dataArrayGE1D->SetAttribute("format","ascii");
						pointdataGE1D->LinkEndChild( dataArrayGE1D );
						//
						s.str( string() );
						s.clear();
						for(SId::const_iterator itt=femodel->getGroupElements1D().curDef( itg)->get().begin(); itt!=femodel->getGroupElements1D().curDef( itg)->get().end(); ++itt)
							s << *itt<< " ";
						tinyxml2::XMLText* ge1d = vtudoc.NewText(  s.str().c_str());
						dataArrayGE1D->InsertEndChild(ge1d);
					}
				}

				// Group Element2D
				if (femodel->getNbGroupNode() > 0) {
					tinyxml2::XMLElement* pointdataGE2D = vtudoc.NewElement( "CellData" );
					pointdataGE2D->SetAttribute("Scalars","GroupElement2D");				
					pieceElt->LinkEndChild( pointdataGE2D );

					ContGroupElements2D::const_iterator itg;
					for(itg=femodel->getGroupElements2D().begin(); itg!=femodel->getGroupElements2D().end(); ++itg) {
						string gname=itg->second->getName() + "_" + to_string(itg->second->getId());
						tinyxml2::XMLElement* dataArrayGE2D = vtudoc.NewElement( "DataArray" );
						dataArrayGE2D->SetAttribute("Name",gname.c_str());
						dataArrayGE2D->SetAttribute("type","UInt32");
						dataArrayGE2D->SetAttribute("NumberOfComponents",1);
						dataArrayGE2D->SetAttribute("format","ascii");
						pointdataGE2D->LinkEndChild( dataArrayGE2D );
						//
						s.str( string() );
						s.clear();
						for(SId::const_iterator itt=femodel->getGroupElements2D().curDef( itg)->get().begin(); itt!=femodel->getGroupElements2D().curDef( itg)->get().end(); ++itt)
							s << *itt<< " ";
						tinyxml2::XMLText* GE2D = vtudoc.NewText(  s.str().c_str());
						dataArrayGE2D->InsertEndChild(GE2D);
					}
				}


				// Group Element3D
				if (femodel->getNbGroupNode() > 0) {
					tinyxml2::XMLElement* pointdataGE3D = vtudoc.NewElement( "CellData" );
					pointdataGE3D->SetAttribute("Scalars","GroupElement3D");				
					pieceElt->LinkEndChild( pointdataGE3D );

					ContGroupElements3D::const_iterator itg;
					for(itg=femodel->getGroupElements3D().begin(); itg!=femodel->getGroupElements3D().end(); ++itg) {
						string gname=itg->second->getName() + "_" + to_string(itg->second->getId());
						tinyxml2::XMLElement* dataArrayGE3D = vtudoc.NewElement( "DataArray" );
						dataArrayGE3D->SetAttribute("Name",gname.c_str());
						dataArrayGE3D->SetAttribute("type","UInt32");
						dataArrayGE3D->SetAttribute("NumberOfComponents",1);
						dataArrayGE3D->SetAttribute("format","ascii");
						pointdataGE3D->LinkEndChild( dataArrayGE3D );
						//
						s.str( string() );
						s.clear();
						for(SId::const_iterator itt=femodel->getGroupElements3D().curDef( itg)->get().begin(); itt!=femodel->getGroupElements3D().curDef( itg)->get().end(); ++itt)
							s << *itt<< " ";
						tinyxml2::XMLText* GE3D = vtudoc.NewText(  s.str().c_str());
						dataArrayGE3D->InsertEndChild(GE3D);
					}
				}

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
			if (tinyxml2::XML_NO_ERROR  == vtudoc.SaveFile( filename.fullname().c_str() ))
				return true;
			else
				return false;
		}

	}
}
