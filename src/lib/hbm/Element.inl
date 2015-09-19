
namespace piper {
	namespace hbm {

		template< typename T>
		Element<T>::Element(const ElementType& type, const Id& eid, const ElemDef& elemdef): m_type(type), MeshComponent< ElemDef, T>( eid)  {
			if (m_order[type].hasOrder) {
				ElemDef elemdeforder;
				for (size_t n=0; n<elemdef.size(); n++)
					elemdeforder.push_back( elemdef[ m_order[type].order[n]-1]);
				set( elemdeforder);
			}
			else
				set( elemdef);
		}

		template< typename T>
		typename Element<T>::ElmentOrderCont Element<T>::m_order = Element<T>::createElmentOrder();

		template< typename T>
		typename Element<T>::ElmentOrderCont Element<T>::createElmentOrder()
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


		template< typename T>
		void Element<T>::convId( std::map<Id,Id>& map_id) {
			for (size_t n=0; n<size(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}

		template< typename T>
		void Element<T>::setOrderForType( ElementType type, const VId& vorder) {
			m_order[type].hasOrder = true;
			m_order[type].order = vorder;
		}

		template< typename T>
		void Element<T>::orderElement() {
			if (m_order[m_type].hasOrder) {
				ElemDef newdef;
				VId order= m_order[m_type].order;
				for (size_t n=0; n<get().size(); n++) {
					newdef.push_back( get().at(order.at(n)-1));
				}
				set( newdef);
			}
		}

	}
}