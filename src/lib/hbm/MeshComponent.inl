#include <algorithm>

namespace piper {
	namespace hbm {

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( bool registration): m_registration(registration) {
			if (!registration) {
				m_id=IdGenerator<Tid>::getNextId();
			}
		}


		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const Id id): m_id(id), m_registration(false) {
			if (IdGenerator<Tid>::lastId < m_id)
				lastId = m_id;
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const std::string& key, bool registration): m_registration(registration) {
			if (m_registration) {
				VId vid=IdGenerator<Tid>::getIdfromIdFormat( key);
				if (vid.size()>0) {
					std::sort(vid.begin(), vid.end());			
					m_id=IdGenerator<Tid>::getIdfromIdFormat( key, vid.back()+1);
				}
				else
					m_id=IdGenerator<Tid>::getIdfromIdFormat( key, 0);
			}
			else MeshComponent<Tdef, Tid>::MeshComponent( );
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const unsigned int& id, bool registration): m_registration(registration) {
			if (m_registration) 
				m_id=IdGenerator<Tid>::getIdfromIdFormat( key, id);
			else MeshComponent<Tdef, Tid>( registration);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const std::string& idstr, bool registration): m_registration(registration) {
			if (m_registration) 
				m_id=IdGenerator<Tid>::getIdfromIdFormat( key, idstr);
			else MeshComponent<Tdef, Tid>( registration);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration): m_registration(registration) {
			if (m_registration) {
				IdVendor idv = IdVendor(id, idstr);
				m_id=IdGenerator<Tid>::getIdfromIdFormat( key, idv);
			}
			else MeshComponent<Tdef, Tid>( registration);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent( const std::string& key, const IdVendor& idv, bool registration): m_registration(registration) {
			if (m_registration) 
				m_id=IdGenerator<Tid>::getIdfromIdFormat( key, idv);
			else MeshComponent<Tdef, Tid>( registration);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const MeshComponent& other): m_id(other.m_id), m_def(other.m_def), m_registration(false)  {
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>& MeshComponent<Tdef, Tid>::operator=( const MeshComponent<Tdef, Tid>& other ) {
			m_id = other.m_id;
			m_def = other.m_def;
			m_registration = false;
			return *this;
		}

  template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::~MeshComponent() {
			if (m_registration)
				IdGenerator<Tid>::unregisteredId( m_id);
			if ((IdGenerator<Tid>::counter-1)==m_id) 
				--IdGenerator<Tid>::lastId;
			--IdGenerator<Tid>::counter;
			if (IdGenerator<Tid>::counter==0)
				IdGenerator<Tid>::lastId=-1;
		}

		template< typename Tdef, typename Tid>
		std::string MeshComponent<Tdef, Tid>::infoId( ) const {
			std::string str;
			str= IdGenerator<Tid>::infoId( m_id);
			return str;
		}

	}
}
