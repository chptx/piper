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
			// ------------- constructor --------------
			MeshComponentIdName(): m_name("Undefined"), MeshComponent<Tdef>() {};
			MeshComponentIdName( const Id& id): m_name("Undefined"), MeshComponent<Tdef>( id) {};
			MeshComponentIdName( const Id& id, const std::string& name): MeshComponent<Tdef>( id), m_name(name) {};
			// ------------- uitilities  --------------
			void setName( const std::string& name) {m_name=name;};
			const std::string& getName() const {return m_name;};
		protected:
			std::string m_name;

		};

	}
}

#endif