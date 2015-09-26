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
			void setName( const std::string& name) {m_name=name;};
			const std::string& getName() const {return m_name;};
		protected:
			std::string m_name;
			// ------------- constructor --------------
			explicit MeshComponentIdName( bool registration=false): MeshComponent< Tdef, Tid>( registration), m_name("Undefined") {};
			explicit MeshComponentIdName(const Id id): MeshComponent< Tdef, Tid>( id), m_name("Undefined") {};
			/// construct a mesh component associated with Key (can be a module, a FE keyword...)
			MeshComponentIdName( const std::string& key, bool registration=true): MeshComponent< Tdef, Tid>( key, registration), m_name("Undefined") {};
			/// construct a mesh component associated with Key (can be a module, a FE keyword...) and a integer Id
			MeshComponentIdName( const std::string& key, const unsigned int& id, const std::string& idstr="none", bool registration=true): MeshComponent< Tdef, Tid>( key, id, idstr, registration), m_name("Undefined") {};
			/// construct a mesh component associated with Key (can be a module, a FE keyword...) and a string name
			MeshComponentIdName( const std::string& key, const std::string& idstr, const int& id=-1, bool registration=true): MeshComponent< Tdef, Tid>( key, id, idstr, registration), m_name("Undefined") {};
			///// construct a mesh component associated with Key (can be a module, a FE keyword...) with an interger Id and a string name
			//MeshComponentIdName( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): MeshComponent< Tdef, Tid>( key, id, idstr, registration), m_name("Undefined") {};
			///// construct a mesh component associated with Key (can be a module, a FE keyword...) and IdVendor
			//MeshComponentIdName( const std::string& key, const IdVendor& idv, bool registration=true): MeshComponent< Tdef, Tid>( key, idv, registration), m_name("Undefined") {};

		};

	}
}

#endif