#include <algorithm>

namespace piper {
	namespace hbm {

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent() {
			m_id=count();
		}


		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const Id id): m_id(id) {
			// check if id is registered, if not register it
			if (!IdGenerator<Tid>::isValidId( id)) {
				std::string key = "autoregistration";
				VId vid=IdGenerator<Tid>::getIdfromIdFormat( key);
				if (vid.size()>0) {
					std::sort(vid.begin(), vid.end());
					IdGenerator<Tid>::registerIdf( IdFormat( key, vid.back()+1), id);
				}
				else
					IdGenerator<Tid>::registerIdf( IdFormat( key, 0), id);
			}
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const std::string& key) {
			VId vid=IdGenerator<Tid>::getIdfromIdFormat( key);
			if (vid.size()>0) {
				std::sort(vid.begin(), vid.end());			
				m_id=IdGenerator<Tid>::getIdfromIdFormat( key, vid.back()+1);
			}
			else
				m_id=IdGenerator<Tid>::getIdfromIdFormat( key, 0);
		}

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
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const IdVendor& idv) {
			m_id=IdGenerator<Tid>::getIdfromIdFormat( key, idv);
		}

			
			template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::~MeshComponent() {
			IdGenerator<Tid>::unregisteredId( m_id);
		}
	}
}
