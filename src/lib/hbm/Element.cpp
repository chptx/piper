#include "Element.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>
#include <iomanip>


using namespace std;
namespace piper { 
	namespace hbm {


		bool ElementTypeDef::isShellThick() const {
			return m_hasthickness;
		}

		void Element::convId( std::map<Id,Id>& map_id) {
			for (size_t n=0; n<size(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}


		//ElemDef& Element::getElement() {
		//	return MeshComponent<ElemDef>::get();
		//}

		//const ElemDef& Element::getElement() const {
		//	return MeshComponent<ElemDef>::get();
		//}

		//void Element::set( const ElemDef def) {
		//	MeshComponent<ElemDef>::set( def);
		//}



		void Element3D::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}

		void Element3D::add(FEModel* mesh) {
			mesh->set( this);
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

		void Element2D::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}

		void Element2D::add(FEModel* mesh) {
			mesh->set( this);
		}

		ElementType Element2D::getTypeFromN( const int& n){
			switch(n) {
			case 4: return ElementType::ELT_QUAD;
			case 3: return ElementType::ELT_TRI;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		void Element1D::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}

		void Element1D::add(FEModel* mesh) {
			mesh->set( this);
		}

		ElementType Element1D::getTypeFromN( const int& n){
			switch(n) {
			case 2: return ElementType::ELT_BAR;
			default: return ElementType::ELT_UNDEFINED;
			}
		}



		//ElementType getShellThickTypeFromN( const int& n){
		//	switch(n) {
		//	case 4: return ElementType::ELT_QUAD_THICK;
		//	case 3: return ElementType::ELT_TRI_THICK;
		//	default: return ElementType::ELT_UNDEFINED;
		//	}
		//}


		//void Element::print() const {
		//	cout << "Element ";
		//	MeshComponent< ElemDef>::print( );
		//	std::ostream_iterator<FixedWidthVal<Id , 8> > osi_def(std::cout, " ");
		//	for (ElemDef::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
		//		osi_def = *it;
		//	}
		//	cout<<endl;
		//}
	}
}
