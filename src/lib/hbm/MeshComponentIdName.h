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
			MeshComponentIdName( const std::string& key, const unsigned int& id): MeshComponent< Tdef, Tid>( key, id), m_name("Undefined") {};
			MeshComponentIdName( const std::string& key, const std::string& idstr): MeshComponent< Tdef, Tid>( key, idstr), m_name("Undefined") {};
			MeshComponentIdName( const std::string& key, const unsigned int& id, const std::string& idstr): MeshComponent< Tdef, Tid>( key, id, idstr), m_name("Undefined") {};
			MeshComponentIdName( const std::string& key, const IdVendor& idv): MeshComponent< Tdef, Tid>( key, idv), m_name("Undefined") {};
			MeshComponentIdName(): MeshComponent<Tdef, Tid>(), m_name("Undefined") {};
			//MeshComponentIdName( ): m_name("Undefined"), MeshComponent<Tdef, Tid>( id) {};
			//MeshComponentIdName( const Id& id, const std::string& name): MeshComponent<Tdef, Tid>( id), m_name(name) {};
			// ------------- uitilities  --------------
			void setName( const std::string& name) {m_name=name;};
			const std::string& getName() const {return m_name;};
		protected:
			std::string m_name;

		};

	}
}

#endif