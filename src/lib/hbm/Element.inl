
namespace piper {
	namespace hbm {

		template< typename T>
		void Element<T>::setElemDef( const ElemDef& elemdef)  {
				this->set(elemdef);
		}

		template< typename T>
		typename Element<T>::ElmentOrderCont Element<T>::m_order;

		template< typename T>
		void Element<T>::convId( std::map<Id,Id>& map_id) {
			for (size_t n=0; n<this->size(); n++) {
				this->m_def[n] = map_id[this->m_def[n]];
			}
		}

		template< typename T>
		void Element<T>::setOrderForType( ElementType type, const VId& vorder) {
			m_order[type] = vorder;
		}

		template< typename T>
		void Element<T>::orderElement() {
			ElmentOrderCont::const_iterator it = m_order.find(m_type);
			if (it != m_order.end()) {
				ElemDef newdef;
				VId order= m_order[m_type];
				for (size_t n = 0; n<this->get().size(); n++) {
					newdef.push_back(this->get().at(order.at(n) - 1));
				}
				this->set(newdef);
			}
		}

	}
}