#ifndef MESHCOMPONENT__H
#define MESHCOMPONENT__H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "IMeshComponent.h"

#include<iostream>

namespace piper { 
	namespace hbm {

		template< typename Tdef>
		class MeshComponent: public IBase, public IMeshComponent, public IMeshComponentIO {
		public:
			// ------------- constructor --------------
			MeshComponent(): m_id(0) {};
			explicit MeshComponent(const Id id): m_id(id) {};
			// ------------- interface --------------
			//virtual void print() const;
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
			const Id& getId() const {return m_id;};
			Id& getId() {return m_id;};
			void setId( const Id& id) {m_id=id;};
			// ------------- utilities --------------
			// ------------- uitilities Def --------------
			Tdef& get() {return m_def;};
			const Tdef& get() const {return m_def;};
			void set( const Tdef& def) {m_def=def;};
			size_t size() const {return m_def.size();}
		protected:
			Id m_id;
			Tdef m_def;

		};



	}
}


#endif

