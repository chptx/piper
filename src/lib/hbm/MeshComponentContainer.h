#ifndef MESHCOMPONENTCONTAINER__H
#define MESHCOMPONENTCONTAINER__H


#include "IMeshComponent.h"

#include <map>
#include <iostream>
#include <vector>

namespace piper { 
	namespace hbm {

		//typedef std::set<Id> SId;

		template< typename Tcomponent>
		class MeshComponentContainer: public IMeshComponentContainer, public IBase  {

			//typedef Tcomponent* Tcomponent_ptr;
			//typedef const Tcomponent* Tcomponent_ptr_const;
			typedef typename std::map   < Id        , Tcomponent*> Map_container;


		public:
			// ------------- constructor --------------
			MeshComponentContainer() {};
			MeshComponentContainer( const std::string& type): m_type(type) {};
			// ------------- copy-constructor --------------
			MeshComponentContainer( const MeshComponentContainer& other );
			// ------------- Assignment operator --------------
			MeshComponentContainer & operator=(const MeshComponentContainer& other);
			// ------------- destructor --------------
			virtual ~MeshComponentContainer() ;
			// ------------- interface --------------
			//virtual void print() const;
			//virtual void printInfo() const;
			virtual void convId( std::map<Id,Id>& map_id);
			//virtual void set(Mesh* mesh) {}; 		
			virtual void clear();
			// ------------- utilities --------------



			//void setEntity( const Tcomponent* entity);
			void setEntity( Tcomponent* entity);
			void concatenate(MeshComponentContainer<Tcomponent>& other);
            Tcomponent* getEntity(const Id& id);
            const Tcomponent* getEntity(const Id& id) const;
			void delEntity(const Id id);
			void delEmpty();
			void delEmpty( std::vector<Id>& vid);
			//Tcomponent_ptr getEntity( const Id& id) const;
			size_t size() const;
			Id getMinId() const;
			Id getMaxId() const;
			VId listId() const;

			bool isValidId( const Id id) const;

            Map_container const& getContainer() const {return container;}
            Map_container& getContainer() {return container;}

			typedef typename Map_container::iterator iterator;
			typedef typename Map_container::const_iterator const_iterator;

			iterator begin() { return container.begin(); }
			const_iterator begin() const { return container.begin(); }
			iterator end() { return container.end(); }
			const_iterator end() const { return container.end(); }
			Id curId(const_iterator it) const {return it->first;};
			Tcomponent* curDef(const_iterator it) const {return it->second;};
			Id curId(iterator it) {return it->first;};
			Tcomponent* curDef(iterator it) {return it->second;};



		protected:
			Map_container container;
			const std::string m_type;



			void update();

		};



	}
}
#include "MeshComponentContainer.inl"

#endif
