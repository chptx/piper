#include "Element.h"

#include "FEModel.h"

#include <iostream>
#include <iomanip>


using namespace std;
namespace piper { 
	namespace hbm {

		Element3D::Element3D(): Element<Element3D>( ) {};

		Element3D::Element3D( const std::string& key, bool registration): Element<Element3D>( key,registration) {};

		Element3D::Element3D( const std::string& key, const Id& id, const std::string& idstr, bool registration): 
			Element<Element3D>( key, id, idstr, registration) {};

		Element3D::Element3D( const std::string& key, const std::string& idstr, const Id& id, bool registration):
			Element<Element3D>( key, id, idstr,registration) {};

		Element3D::Element3D(const Id& nid): Element<Element3D>( nid) {};


		void Element3D::setElemDef(const ElemDef& elemdef) {
			m_type = Element3D::getTypeFromN( elemdef.size());
			Element<Element3D>::setElemDef( elemdef);
		}


		vector<ElemDef> Element3D::extractElement2DfromElement3Ddefinition( vector<ElemDef>& elem3d) {
			// extract 2D free faces of this set
			ElemDef facecur;
			vector<ElemDef> vface;
			for (auto it=elem3d.begin(); it!=elem3d.end(); ++it) {
				ElemDef elemcur=*it;
				int nb=elemcur.size();
				if (nb==8) { // HEXA
					//face1
					facecur.clear();
					facecur.push_back(elemcur[3]) ;
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[0]) ;
					vface.push_back(facecur);
					//face2
					facecur.clear();
					facecur.push_back(elemcur[5]) ;
					facecur.push_back(elemcur[6]) ;
					facecur.push_back(elemcur[7]) ;
					facecur.push_back(elemcur[4]) ;
					vface.push_back(facecur);
					//face3
					facecur.clear();
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[6]) ;
					facecur.push_back(elemcur[5]) ;
					facecur.push_back(elemcur[1]) ;
					vface.push_back(facecur);
					//face4
					facecur.clear();
					facecur.push_back(elemcur[4]) ;
					facecur.push_back(elemcur[7]) ;
					facecur.push_back(elemcur[3]) ;
					facecur.push_back(elemcur[0]) ;
					vface.push_back(facecur);
					//face5
					facecur.clear();
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[5]) ;
					facecur.push_back(elemcur[4]) ;
					facecur.push_back(elemcur[0]) ;
					vface.push_back(facecur);
					//face6
					facecur.clear();
					facecur.push_back(elemcur[7]) ;
					facecur.push_back(elemcur[6]) ;
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[3]) ;
					vface.push_back(facecur);
				}
				else if (nb==6) { //PENTA 
					//face1
					facecur.clear();
					facecur.push_back(elemcur[0]) ;
					facecur.push_back(elemcur[3]) ;
					facecur.push_back(elemcur[4]) ;
					facecur.push_back(elemcur[1]) ;
					vface.push_back(facecur);
					//face2
					facecur.clear();
					facecur.push_back(elemcur[0]) ;
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[5]) ;
					facecur.push_back(elemcur[3]) ;
					vface.push_back(facecur);
					//face3
					facecur.clear();
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[4]) ;
					facecur.push_back(elemcur[5]) ;
					facecur.push_back(elemcur[2]) ;
					vface.push_back(facecur);
					//face4
					facecur.clear();
					facecur.push_back(elemcur[0]) ;
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[2]) ;
					vface.push_back(facecur);
					//face5
					facecur.clear();
					facecur.push_back(elemcur[3]) ;
					facecur.push_back(elemcur[5]) ;
					facecur.push_back(elemcur[4]) ;
					vface.push_back(facecur);
				}
				else if (nb==4) { //TETA 
					//face1
					facecur.clear();
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[0]) ;
					vface.push_back(facecur);
					//face2
					facecur.clear();
					facecur.push_back(elemcur[0]) ;
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[3]) ;
					vface.push_back(facecur);
					//face3
					facecur.clear();
					facecur.push_back(elemcur[1]) ;
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[3]) ;
					vface.push_back(facecur);
					//face4
					facecur.clear();
					facecur.push_back(elemcur[2]) ;
					facecur.push_back(elemcur[0]) ;
					facecur.push_back(elemcur[3]) ;
					vface.push_back(facecur);
				}
			}
			// 
			if (vface.size()>0) {
				sort(vface.begin(), vface.end(), CompElem());
				map< ElemDef, unsigned int, CompElem> elemocurence;
				for (vector<ElemDef>::iterator it=vface.begin(); it<vface.end(); ++it) {
					if (elemocurence.find( *it) == elemocurence.end())
						elemocurence[ *it] = 1;
					else
						elemocurence[ *it]++;
				}
				// keep only face that appear once
				vector<ElemDef> freeface;
				for (map< ElemDef, unsigned int, CompElem>::const_iterator it=elemocurence.begin(); it!=elemocurence.end(); ++it) {
					if (it->second == 1)
						freeface.push_back( it->first);
				}
				return freeface;
			}
		}

		ElementType Element3D::getTypeFromN( const int& n) {
			switch(n) {
			case 8: return ElementType::ELT_HEXA;
			case 4: return ElementType::ELT_TETRA;
			case 6: return ElementType::ELT_PENTA;
			case 5: return ElementType::ELT_PYRA;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		Element2D::Element2D(): Element<Element2D>( ) {};

		Element2D::Element2D( const std::string& key, bool registration): Element<Element2D>( key,registration) {};

		Element2D::Element2D( const std::string& key, const Id& id, const std::string& idstr, bool registration): 
			Element<Element2D>( key, id, idstr, registration) {};

		Element2D::Element2D( const std::string& key, const std::string& idstr, const Id& id, bool registration):
			Element<Element2D>( key, id, idstr,registration) {};

		Element2D::Element2D(const Id& nid): Element<Element2D>( nid) {};


		void Element2D::setElemDef(const ElemDef& elemdef) {
			m_type = Element2D::getTypeFromN( elemdef.size());
			Element<Element2D>::setElemDef( elemdef);
		}

		ElementType Element2D::getTypeFromN( const int& n){
			switch(n) {
			case 4: return ElementType::ELT_QUAD;
			case 3: return ElementType::ELT_TRI;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		bool Element2D::checkFreeEdge( vector<ElemDef>& elem2d) {
			// extract 1D free edge of this set
			ElemDef edgecur;
			vector<ElemDef> vedge;
			for (auto it=elem2d.begin(); it!=elem2d.end(); ++it) {
				ElemDef elemcur=*it;
				int nb=elemcur.size();
				if (nb==3) { // tri
					//edge1
					edgecur.clear();
					edgecur.push_back(elemcur[0]) ;
					edgecur.push_back(elemcur[1]) ;
					vedge.push_back(edgecur);
					//edge2
					edgecur.clear();
					edgecur.push_back(elemcur[1]) ;
					edgecur.push_back(elemcur[2]) ;
					vedge.push_back(edgecur);
					//edge3
					edgecur.clear();
					edgecur.push_back(elemcur[2]) ;
					edgecur.push_back(elemcur[0]) ;
					vedge.push_back(edgecur);
				}
				else if (nb==4) { //quad 
					//edge1
					edgecur.clear();
					edgecur.push_back(elemcur[0]) ;
					edgecur.push_back(elemcur[1]) ;
					vedge.push_back(edgecur);
					//edge2
					edgecur.clear();
					edgecur.push_back(elemcur[1]) ;
					edgecur.push_back(elemcur[2]) ;
					vedge.push_back(edgecur);
					//edge3
					edgecur.clear();
					edgecur.push_back(elemcur[2]) ;
					edgecur.push_back(elemcur[3]) ;
					vedge.push_back(edgecur);
					//edge4
					edgecur.clear();
					edgecur.push_back(elemcur[3]) ;
					edgecur.push_back(elemcur[0]) ;
					vedge.push_back(edgecur);
				}
			}
			vector<ElemDef> freeedge;
			size_t fullsize = vedge.size();
			CompElem MyCompElem;
			TestElem MyTestElem;
			std::sort(vedge.begin(), vedge.end(), MyCompElem);
			vector<ElemDef>::iterator itresize = std::unique(vedge.begin(), vedge.end(), MyTestElem);
			vedge.resize( std::distance(vedge.begin(),itresize) );
			size_t uniquesize = vedge.size();
			if (uniquesize*2==fullsize) 
				return false;
			else
				return true;
		}


		Element1D::Element1D(): Element<Element1D>( ) {};

		Element1D::Element1D( const std::string& key, bool registration): Element<Element1D>( key,registration) {};

		Element1D::Element1D( const std::string& key, const Id& id, const std::string& idstr, bool registration): 
			Element<Element1D>( key, id, idstr, registration) {};

		Element1D::Element1D( const std::string& key, const std::string& idstr, const Id& id, bool registration):
			Element<Element1D>( key, id, idstr,registration) {};

		Element1D::Element1D(const Id& nid): Element<Element1D>( nid) {};

		void Element1D::setElemDef(const ElemDef& elemdef) {
			m_type = Element1D::getTypeFromN( elemdef.size());
			Element<Element1D>::setElemDef( elemdef);
		}

		ElementType Element1D::getTypeFromN( const int& n){
			switch(n) {
			case 2: return ElementType::ELT_BAR;
			default: return ElementType::ELT_UNDEFINED;
			}
		}


		bool CompElem::operator() (ElemDef e1,ElemDef e2)
		{
			return compareElem( e1, e2);
		}

		bool CompElem::compareElem(ElemDef e1,ElemDef e2)
		{
			sort(e1.begin(), e1.end());
			sort(e2.begin(), e2.end());
			size_t l1=e1.size();
			size_t l2=e2.size();
			size_t maxl,minl;
			if (l1<=l2) {
				maxl=l2;
				minl=l1;
			}
			else if (l1>l2) {
				maxl=l1;
				minl=l2;
			}

			bool spy=false;
			for (size_t n=0; n<minl; ++n) {
				if (e1[n] != e2[n]) {
					spy=true;
					return e1[n] < e2[n];
				}
			}
			if (!spy)
				return l1<l2;
			return false;
		}


		bool TestElem::operator() (ElemDef e2)
		{
			return testElem( m_e, e2);
		}

		bool TestElem::operator() (ElemDef e1,ElemDef e2)
		{
			return testElem( m_e, e2);
		}

		bool TestElem::testElem(ElemDef e1,ElemDef e2)
		{
			size_t l1=e1.size();
			size_t l2=e2.size();
			if (l1!=l2)
				return false;
			sort(e1.begin(), e1.end());
			sort(e2.begin(), e2.end());
			for (size_t n=0; n<l1; ++n) {
				if (e1[n] != e2[n])
					return false;
			}
			return true;
		}

		//void removeDuplicateElement( std::vector<ElemDef>& elemdef)
		//{
		//	// sort element
		//	std::sort( elemdef.begin(), elemdef.end(), CompElem::testElem());

		//	std::unique (elemdef.begin(), elemdef.end(), CompElem::testElem)
		//	vector<ElemDef> freeface;
		//	for (vector<ElemDef>::iterator it=elemdef.begin(); it<elemdef.end()-1; ++it) {
		//		if  ( !CompElem::testElem(*it , *(it+1)) ) {
		//			freeface.push_back(*it);
		//		}
		//		else {
		//			it++;
		//		}
		//	}
		//}

	}
}
