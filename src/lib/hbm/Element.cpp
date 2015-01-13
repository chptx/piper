#include "Element.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>
#include <iomanip>


using namespace std;
namespace piper { 
	namespace hbm {

		bool ElementTypeDef::isSolid() const {
			if (m_dim==ElementDim::SOLID) return true;
			else return false;
		}
		bool ElementTypeDef::isShell() const {
			if (m_dim==ElementDim::SHELL) return true;
			else return false;
		}


		bool ElementTypeDef::isShellThick() const {
			return m_hasthickness;
		}

		void Element::convId( std::map<Id,Id>& map_id) {
			for (int n=0; n<m_type.Get_Value().getNb(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}

		//void Element::read(IReader * reader, Mesh* mesh) {
		//	reader->read(this);
		//	this->set( mesh);
		//}


		void Element::set(FEmodel* mesh) {
			mesh->set( *this);
		}

		ElemDef* Element::getElement() {
			return MeshComponent<ElemDef>::getDef();
		}

		const ElemDef* Element::getElement() const {
			return MeshComponent<ElemDef>::getDef();
		}

		void Element::setElement( const ElemDef def) {
			assert(def.size() == m_type.Get_Value().getNb() && "number of nid in element def not corresponded to element type");
			MeshComponent<ElemDef>::setDef( def);
		}



		void ElementSolid::read(IReader * reader, FEmodel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void ElementShell::read(IReader * reader, FEmodel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void ElementShellThick::read(IReader * reader, FEmodel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

        template<>
        Tmpl_Enum<ElementTypeDef, ElementType>::instances_list
			Tmpl_Enum<ElementTypeDef, ElementType>::s_instances;

		const ElementType ElementType::ELT_HEXA(ElementTypeDef("HEXA", ElementDim::SOLID, false, 8, 1));
		const ElementType ElementType::ELT_TETRA(ElementTypeDef("TETRA", ElementDim::SOLID, false, 4, 2));
		const ElementType ElementType::ELT_PENTA(ElementTypeDef("PENTA", ElementDim::SOLID, false, 6, 3));
		const ElementType ElementType::ELT_PYRA(ElementTypeDef("PYRA", ElementDim::SOLID, false, 5, 4));
		const ElementType ElementType::ELT_QUAD(ElementTypeDef("QUAD", ElementDim::SHELL, false, 4, 5));
		const ElementType ElementType::ELT_QUAD_THICK(ElementTypeDef("QUAD_THICK", ElementDim::SHELL, true, 4, 6));
		const ElementType ElementType::ELT_TRI(ElementTypeDef("TRI", ElementDim::SHELL, false, 3, 7));
		const ElementType ElementType::ELT_TRI_THICK(ElementTypeDef("TRI_THICK", ElementDim::SHELL, true, 3, 8));
		const ElementType ElementType::ELT_UNDEFINED(ElementTypeDef("UNDEFINED", ElementDim::UNDEFINED, false, 0, 0));
		//const ElementType ElementType::ELT_BAR(ElementTypeDef("BAR", ElementDim::BAR, false, 2, 8));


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


		void ThickPropertie::set(FEmodel* mesh) {
			mesh->set( *this);
		}

		void ThickPropertie::read(IReader * reader, FEmodel* mesh) {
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
