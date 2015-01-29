#ifndef MESHCOMPONENT__H
#define MESHCOMPONENT__H


#include "IMeshComponent.h"


#include<iostream>

namespace piper { 
	namespace hbm {

		class FEModel;


		template< typename Tdef>
		class MeshComponent: public IBase, public IMeshComponent, public IMeshComponentIO {
		public:
			// ------------- constructor --------------
			MeshComponent() {};
			explicit MeshComponent(const Id id): m_id(id) {};
			// ------------- interface --------------
			virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id) {};
			//TOFIX: determine defaut behavior here but problem on cyclic inclusion with template implementation in inl file of h
			//virtual void set(Mesh* mesh) {
			//	mesh->set( *this);
			//}; 
			//virtual void read(IReader* reader, Mesh* mesh) {
			//	reader->read(this);
			//	this->set( mesh);
			//}; //TOFIX: determine defaut behavior here
			// ------------- uitilities Id --------------
			Id getId() const {return m_id;};
			void setId( const Id id) {m_id=id;};
			// ------------- utilities --------------
			size_t getSize() const {return m_def.size();}
		protected:
			Id m_id;
			Tdef m_def;
			// ------------- uitilities Def --------------
			Tdef* getDef() {return &m_def;};
			const Tdef* getDef() const {return &m_def;};
			void setDef( const Tdef& def) {m_def=def;};
		};



	}
}

#include "MeshComponent.inl"
#endif

