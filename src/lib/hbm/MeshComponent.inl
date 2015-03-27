#include <iterator>

namespace piper {
	namespace hbm {

		template <typename T>
		VId IdGenerator<T>::getIdfromIdFormat( const std::string& key) {
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			std::map<IdFormat, unsigned int, IdFormatCompare>::const_iterator it;
			for (it=m_map_idf_id.begin(); it!=m_map_idf_id.end(); ++it) {
				if ((it->first).m_k() == key)
					vid.push_back( it->second);
			}
			return vid;
		}

		template <typename T>
		void IdGenerator<T>::unregisteredId( const std::vector<Id>& vid) {			
			for (std::vector<Id>::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
				IdFormat idf;
				idf =  m_map_id_idf[ *it];
				m_map_id_idf.erase( *it);
				m_map_idf_id.erase ( idf);
			}
			if (m_map_id_idf.size()>0)
				cs_count_= m_map_id_idf.rbegin()->first;
			else
				cs_count_ = -1;

		}

		//template< typename Tdef>
		//void MeshComponent< Tdef>::print( ) const {
		//	std::cout << "Id :";
		//	std::ostream_iterator<FixedWidthVal<Id , 8> > osi_id(std::cout, ":");
		//	osi_id = m_id;
		//	std::cout << std::endl;
		//}

		//// TODO: understand i can't do that=> cannot include reader.h and Mesh.h without cyclic inclusion
		//template< typename Tdef>
		//void MeshComponent< Tdef>::set( Mesh* mesh)  {
		//	mesh->set< MeshComponent< Tdef>>( *this);
		//}

		//template< typename Tdef>
		//void MeshComponent< Tdef>::read( Reader* reader, Mesh* mesh)  {
		//	reader->read(this);
		//	this->set( mesh);
		//}

	}
}
