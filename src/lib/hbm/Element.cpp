#include "Element.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>
#include <iomanip>


using namespace std;
namespace piper { 
	namespace hbm {

		Element::Element(const ElementType& type, const Id& eid, const ElemDef& elemdef): m_type(type), MeshComponent< ElemDef>( eid)  {
			if (m_order[type].hasOrder) {
				ElemDef elemdeforder;
				for (size_t n=0; n<elemdef.size(); n++)
					elemdeforder.push_back( elemdef[ m_order[type].order[n]-1]);
				set( elemdeforder);
			}
			else
				set( elemdef);
		}

		Element::ElmentOrderCont Element::createElmentOrder()
		{
			ElmentOrderCont ret;
			Order order;
			//
			ret[ElementType::ELT_HEXA] = order;
			ret[ElementType::ELT_TETRA] = order;
			ret[ElementType::ELT_PENTA] = order;
			ret[ElementType::ELT_PYRA] = order;
			ret[ElementType::ELT_QUAD] = order;
			ret[ElementType::ELT_QUAD_THICK] = order;
			ret[ElementType::ELT_TRI] = order;
			ret[ElementType::ELT_TRI_THICK] = order;
			ret[ElementType::ELT_BAR] = order;
			return ret;
		}

		Element::ElmentOrderCont Element::m_order = Element::createElmentOrder();

		void Element::convId( std::map<Id,Id>& map_id) {
			for (size_t n=0; n<size(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}

		void Element::setOrderForType( ElementType type, const VId& vorder) {
			m_order[type].hasOrder = true;
			m_order[type].order = vorder;
		}

		void Element::orderElement() {
			if (m_order[m_type].hasOrder) {
				ElemDef newdef;
				VId order= m_order[m_type].order;
				for (size_t n=0; n<get().size(); n++) {
					newdef.push_back( get().at(order.at(n)-1));
				}
				set( newdef);
			}
		}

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

	
	}
}
