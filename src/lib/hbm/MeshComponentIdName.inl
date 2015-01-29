//#include "Helper.h" 

namespace piper {
	namespace hbm {

		template< typename Tdef>
		void MeshComponentIdName< Tdef>::print( ) const {
			//MeshComponent< Tdef>::print( ) 
			std::cout << "Id :";
			std::ostream_iterator<FixedWidthVal<Id , 8> > osi_id(std::cout, ":");
			osi_id = m_id;
			std::cout << "( " << m_name << " )" << std::endl;
		}
	}
}