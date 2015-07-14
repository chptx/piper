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
#include "IdGenerator.h"

namespace piper { 
	namespace hbm {

		class IBase {
		public:
			virtual void convId( std::map<Id,Id>& map_id)=0;
		};

		template< typename Tdef, typename Tid>
		class MeshComponent: public IBase, public IdGenerator<Tid> {
		public:
			// ------------- constructor --------------
			MeshComponent();
			explicit MeshComponent(const Id id);
			///
			//explicit MeshComponent(const std::string& key) {};
			MeshComponent( const std::string& key, const unsigned int& id);
			MeshComponent( const std::string& key, const std::string& idstr);
			MeshComponent( const std::string& key, const unsigned int& id, const std::string& idstr);
			///
			~MeshComponent();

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

#include "MeshComponent.inl"
#endif

