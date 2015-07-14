

namespace piper {
	namespace hbm {

		//template< typename Tdef, typename Tid>
		//MeshComponent<Tdef, Tid>::MeshComponent(): m_id(0) {};


		//template< typename Tdef, typename Tid>
		//MeshComponent<Tdef, Tid>::MeshComponent(const Id id): m_id(id) {};

		//template <typename T>
		//MeshComponent<T>::MeshComponent(const std::string& key) {

		//}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const unsigned int& id) {
			m_id=IdGenerator<Tid>::getIdfromIdFormat( key, id);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const std::string& idstr) {
			m_id=IdGenerator<Tid>::getIdfromIdFormat( key, idstr);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const unsigned int& id, const std::string& idstr) {
			IdVendor idv = IdVendor(id, idstr);
			m_id=IdGenerator<Tid>::getIdfromIdFormat( key, idv);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::~MeshComponent() {
			IdGenerator<Tid>::unregisteredId( m_id);
		}
	}
}
