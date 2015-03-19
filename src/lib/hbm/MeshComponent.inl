#include <iterator>

namespace piper {
	namespace hbm {

		template <typename T>
		std::vector<unsigned int> IdGenerator<T>::getIdfromIdFormat( const std::string& key) {
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			std::map<IdFormat, unsigned int, IdFormatCompare>::const_iterator it;
			for (it=m_map_idf_id.begin(); it!=m_map_idf_id.end(); ++it) {
				if ((it->first).m_k() == key) {
					if ((it->first).m_id()>-1)
						vid.push_back( IdGenerator<T>::getIdfromIdFormat( key, (it->first).m_id()));
					else
						vid.push_back( IdGenerator<T>::getIdfromIdFormat( key, (it->first).m_idstr()));
				}
			}
			return vid;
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
