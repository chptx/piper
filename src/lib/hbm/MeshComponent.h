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

#include<map>
#include<iostream>

#include "types.h"

namespace piper { 
	namespace hbm {

		class IBase {
		public:
			virtual void convId( std::map<Id,Id>& map_id)=0;
		};

		template< typename Tdef>
		class MeshComponent: public IBase {
		public:
			// ------------- constructor --------------
			MeshComponent(): m_id(0) {};
			explicit MeshComponent(const Id id): m_id(id) {};
			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id) {};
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

