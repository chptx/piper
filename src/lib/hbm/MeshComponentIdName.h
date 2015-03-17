#ifndef MESHCOMPONENTIDNAME__H
#define MESHCOMPONENTIDNAME__H


#include "MeshComponent.h"

#include <string>
#include <iostream>

namespace piper { 
	namespace hbm {


		template< typename Tdef>
		class MeshComponentIdName: public MeshComponent<Tdef> {
		public:
			// ------------- constructor --------------
			MeshComponentIdName(): m_name("Undefined"), MeshComponent<Tdef>() {};
			MeshComponentIdName( const Id& id): m_name("Undefined"), MeshComponent<Tdef>( id) {};
			MeshComponentIdName( const Id& id, const std::string& name): MeshComponent<Tdef>( id), m_name(name) {};
			// ------------- interface --------------
			//virtual void print() const {
			//	MeshComponent< Tdef>::print() ; 
			//	std::cout << "( " << m_name << " )" << std::endl;
			//}
			// ------------- uitilities  --------------
			void setName( const std::string& name) {m_name=name;};
			const std::string& getName() const {return m_name;};
		protected:
			std::string m_name;

		};

	}
}

#endif