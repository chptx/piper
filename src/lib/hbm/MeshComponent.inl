#include <iterator>

namespace piper {
	namespace hbm {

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
