#ifndef MESHCOMPONENTIDNAME__H
#define MESHCOMPONENTIDNAME__H


#include "MeshComponent.h"

#include <string>
#include <iostream>

namespace piper { 
	namespace hbm {


		template< typename Tdef, typename Tid>
		class MeshComponentIdName: public MeshComponent<Tdef, Tid> {
		public:
			// ------------- uitilities  --------------
            void setName( const std::string& name) {m_name=name;}
            const std::string& getName() const {return m_name;}
		protected:
			std::string m_name;
			// ------------- constructor --------------
            explicit MeshComponentIdName( ): MeshComponent< Tdef, Tid>( ), m_name("Undefined") {}
            explicit MeshComponentIdName(const Id id): MeshComponent< Tdef, Tid>( id), m_name("Undefined") {}
		};

	}
}

#endif
