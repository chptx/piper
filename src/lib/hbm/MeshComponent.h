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

			// ------------- copy-constructor --------------
			MeshComponent(const MeshComponent& other);
			// ------------- assignement-operator --------------
			MeshComponent<Tdef, Tid>& MeshComponent<Tdef, Tid>::operator=( const MeshComponent<Tdef, Tid>& other );
			// ------------- destructor --------------
			~MeshComponent();

			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id) {};
			// ------------- uitilities Id --------------
			const Id& getId() const {return m_id;};
			Id& getId() {return m_id;};
			void setId( const Id& id) {m_id=id;};
			std::string infoId( ) const;
			// ------------- utilities --------------
			// ------------- uitilities Def --------------
			Tdef& get() {return m_def;};
			const Tdef& get() const {return m_def;};
			size_t size() const {return m_def.size();}
			void set( const Tdef& def) {m_def=def;};

		protected:
			Id m_id;
			Tdef m_def;
			bool m_registration;

			// ------------- constructor --------------
			explicit MeshComponent( bool registration=false);
			explicit MeshComponent(const Id id);
			/// construct a mesh component associated with Key (can be a module, a FE keyword...)
			MeshComponent( const std::string& key, bool registration=true);
			/// construct a mesh component associated with Key (can be a module, a FE keyword...) and a integer Id
			MeshComponent( const std::string& key, const unsigned int& id, bool registration=true);
			/// construct a mesh component associated with Key (can be a module, a FE keyword...) and a string name
			MeshComponent( const std::string& key, const std::string& idstr, bool registration=true);
			/// construct a mesh component associated with Key (can be a module, a FE keyword...) with an interger Id and a string name
			MeshComponent( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true);
			/// construct a mesh component associated with Key (can be a module, a FE keyword...) and IdVendor
			MeshComponent( const std::string& key, const IdVendor& idv, bool registration=true);


		};


	}
}

#include "MeshComponent.inl"
#endif

