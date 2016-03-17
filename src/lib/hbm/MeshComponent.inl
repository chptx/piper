#include <algorithm>

namespace piper {
	namespace hbm {

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent() : m_id(IdGenerator<Tid>::getLastId()) {}


		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const Id id): m_id(id) {
            --IdGenerator<Tid>::lastId;
            this->setLastId(m_id);
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::MeshComponent(const MeshComponent& other): m_id(other.m_id), m_def(other.m_def) {
            --IdGenerator<Tid>::lastId;
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>& MeshComponent<Tdef, Tid>::operator=( const MeshComponent<Tdef, Tid>& other ) {
			m_id = other.m_id;
			m_def = other.m_def;
			return *this;
		}

		template< typename Tdef, typename Tid>
		MeshComponent<Tdef, Tid>::~MeshComponent() {
			if ((IdGenerator<Tid>::getCounter()-1) == m_id)
				--IdGenerator<Tid>::lastId;
			if (IdGenerator<Tid>::getCounter() == 1)
				IdGenerator<Tid>::lastId=-1;
		}

	}
}
