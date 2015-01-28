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
			for (size_t n=0; n<getElement()->size(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}

		//void Element::read(IReader * reader, Mesh* mesh) {
		//	reader->read(this);
		//	this->set( mesh);
		//}


		//void Element::set(FEModel* mesh) {
		//	mesh->set( *this);
		//}

		ElemDef* Element::getElement() {
			return MeshComponent<ElemDef>::getDef();
		}

		const ElemDef* Element::getElement() const {
			return MeshComponent<ElemDef>::getDef();
		}

		void Element::setElement( const ElemDef def) {
			MeshComponent<ElemDef>::setDef( def);
		}



        void Element3D::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void Element3D::set(FEModel* mesh) {
			mesh->set( *this);
		}


        void Element2D::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void Element2D::set(FEModel* mesh) {
			mesh->set( *this);
		}

		void Element2DThick::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		ElementType getSolidTypeFromN( int n) {
			switch(n) {
			case 8: return ElementType::ELT_HEXA;
			case 4: return ElementType::ELT_TETRA;
			case 6: return ElementType::ELT_PENTA;
			case 5: return ElementType::ELT_PYRA;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		ElementType getShellTypeFromN( int n){
			switch(n) {
			case 4: return ElementType::ELT_QUAD;
			case 3: return ElementType::ELT_TRI;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		ElementType getShellThickTypeFromN( int n){
			switch(n) {
			case 4: return ElementType::ELT_QUAD_THICK;
			case 3: return ElementType::ELT_TRI_THICK;
			default: return ElementType::ELT_UNDEFINED;
			}
		}


		void Element::print() const {
			cout << "Element ";
			MeshComponent< ElemDef>::print( );
			std::ostream_iterator<FixedWidthVal<Id , 8> > osi_def(std::cout, " ");
			for (ElemDef::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
				osi_def = *it;
			}
			cout<<endl;
		}



		Thick* ThickPropertie::getThick() {
			return MeshComponent<Thick>::getDef();
		}

		const Thick* ThickPropertie::getThick() const {
			return MeshComponent<Thick>::getDef();
		}

		void ThickPropertie::setThick( const Thick def) {
			MeshComponent<Thick>::setDef( def);
		}


        void ThickPropertie::set(FEModel* mesh) {
			mesh->set( *this);
		}

        void ThickPropertie::read(IReader * reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void ThickPropertie::print() const {
			cout << "Elt Thickness ";
			MeshComponent< Thick>::print( );
			std::ostream_iterator<FixedWidthVal<double , 8> > osi_def(std::cout, " ");
			for (Thick::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
				osi_def = *it;
			}
			cout<<endl;
		}
	}
}
