#ifndef MESHCOMPONENT__H
#define MESHCOMPONENT__H

#pragma warning(disable:4251) // this should eventually be removed and dealt with properly through pImpl or other means

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include<map>
#include<iostream>

#include "types.h"
#include "IdGenerator.h"

#include <map>

namespace piper { 
	namespace hbm {

		class IBase {
		public:
			virtual void convId( std::map<Id,Id>& map_id)=0;
		};

		template< typename Tdef, typename Tid>
		class MeshComponent: public IBase, public IdGenerator<Tid> {
		public:

			// ------------- copy-constructor --------------
            MeshComponent(const MeshComponent& other);
            explicit MeshComponent(const Id id);
			// ------------- assignement-operator --------------
			MeshComponent<Tdef, Tid>& operator=( const MeshComponent<Tdef, Tid>& other );
			// ------------- destructor --------------
			~MeshComponent();

			// ------------- interface --------------
            virtual void convId( std::map<Id,Id>& map_id) {}
			// ------------- uitilities Id --------------
            const Id& getId() const {return m_id;}
			Id& getId() {return m_id;};
            void setId( const Id& id) {m_id=id;}
			// ------------- utilities --------------
			// ------------- uitilities Def --------------
            Tdef& get() {return m_def;}
            const Tdef& get() const {return m_def;}
			size_t size() const {return m_def.size();}
            void set( const Tdef& def) {m_def=def;}

		protected:
			Id m_id;
			Tdef m_def;

			// ------------- constructor --------------
			MeshComponent( );

		};


	}
}

#include "MeshComponent.inl"
#endif

