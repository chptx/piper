
namespace piper { 
	namespace hbm {


		template< typename Tcomponent>
		VId MeshComponentContainer< Tcomponent>::listId() const {
			std::vector<Id> vid;
			for(const_iterator it=begin(); it!=end(); ++it) {
				vid.push_back( it->first);
			}
			return vid;
		}


		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::clear() {
			//VId vid = listId() ;
			//if (vid.size() > 0) {
				for(iterator it=begin(); it!=end(); ++it) {
					delete it->second;
				}
				container.clear();
			//	Tcomponent::unregisteredId( vid);
			//	//
			//	std::cout << "vidage contaire check id map size: " << Tcomponent::getMapSize() << " - " << this->m_type << std::endl ;
			//}
		}

		template< typename Tcomponent>
		MeshComponentContainer< Tcomponent>::MeshComponentContainer( const MeshComponentContainer< Tcomponent>& other ) {
			m_registration = false;
			for(MeshComponentContainer< Tcomponent>::const_iterator it=other.begin(); it!=other.end(); ++it) {
				setEntity( it->second);
			}
		}

		template< typename Tcomponent>
		MeshComponentContainer< Tcomponent>& MeshComponentContainer< Tcomponent>::operator=(const MeshComponentContainer< Tcomponent>& other) {
			if (this != &other) {
				clear();
				m_registration = false;
				for(MeshComponentContainer< Tcomponent>::const_iterator it=other.begin(); it!=other.end(); ++it) {
					setEntity( it->second);
				}
			}
			return *this;
		}


		template< typename Tcomponent>
		MeshComponentContainer< Tcomponent>::~MeshComponentContainer() {
			if (m_registration)
				clear();
			else
				std::cout << " killing container without registration" << std::endl;
		}

		//template< typename Tcomponent>
		//void MeshComponentContainer< Tcomponent>::print() const {
		//	for(const_iterator it=container.begin(); it!=container.end(); ++it) {
		//		it->second->print();
		//	}
		//}


		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::setEntity( Tcomponent* entity) {
			MeshComponentContainer< Tcomponent>::const_iterator it = container.find(entity->getId()) ;
			if (it != container.end() ) 
				delete container[entity->getId()];
			container[entity->getId()] = entity;
		}

		//template< typename Tcomponent>
		//void MeshComponentContainer< Tcomponent>::setEntity( const Tcomponent* entity) {
		//	MeshComponentContainer< Tcomponent>::const_iterator it = container.find(entity->getId()) ;
		//	if (it != container.end() ) 
		//		delete container[entity->getId()];
		//	std::pair<Id        , const Tcomponent*> pp(entity->getId(), entity);
		//	container.insert( pp );
		//	//container[entity->getId()] = entity;
		//}

		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::delEntity( const Id id) {
			MeshComponentContainer< Tcomponent>::iterator it = container.find(id) ;
			if (it != container.end()) {
				delete container[it->first];
				container.erase( it);
			}
		}

		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::delEmpty( std::vector<Id>& vid) {
			std::vector<Id> curvid;
			MeshComponentContainer< Tcomponent>::iterator it;
			for (it=begin(); it!=end(); ++it) {
				if (curDef( it)->size() == 0) {
					curvid.push_back( curId( it));
				}
			}
			for (std::vector<Id>::const_iterator itv=curvid.begin(); itv!=curvid.end(); ++itv) 
				delEntity( *itv);
			vid.insert(vid.end(), curvid.begin(), curvid.end());
		}

		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::delEmpty( ) {
			std::vector<Id> vid;
			delEmpty( vid);
		}

		template< typename Tcomponent>
        Tcomponent* MeshComponentContainer< Tcomponent>::getEntity( const Id& id) {
			MeshComponentContainer< Tcomponent>::iterator it = container.find(id) ;
			if (it != container.end()) {
                return it->second;
			}
			else return NULL;
		}

		template< typename Tcomponent>
		const Tcomponent* MeshComponentContainer< Tcomponent>::getEntity( const Id& id) const {
			MeshComponentContainer< Tcomponent>::const_iterator it = container.find(id) ;
			if (it != container.end()) 
				return it->second;
			else
				return NULL;
		}

		//template< typename Tcomponent>
		//void MeshComponentContainer< Tcomponent>::printInfo() const {
		//	std::cout << m_type << " -  " << size() << std::endl;
		//	if (!container.empty()) {
		//		std::cout << "min id             : " << getMinId() << std::endl;
		//		std::cout << "max id             : " << getMaxId() << std::endl;
		//	}
		//}

		template< typename Tcomponent>
		size_t MeshComponentContainer< Tcomponent>::size() const {
			return container.size();
		}



		template< typename Tcomponent>
		Id MeshComponentContainer< Tcomponent>::getMinId() const {
            if (container.empty())
                return 0;
            else
                return container.cbegin()->first;
		}

		template< typename Tcomponent>
		Id MeshComponentContainer< Tcomponent>::getMaxId() const {
            if (container.empty())
                return 0;
            else
                return container.crbegin()->first;
		}

		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::convId( std::map<Id,Id>& map_id) {
			for (iterator it=begin(); it!=end(); ++it) {
				it->second->convId( map_id);
			}	
			update();
		}


		template< typename Tcomponent>
		bool MeshComponentContainer< Tcomponent>::isValidId( const Id id) const {
			const_iterator it;
			it=container.find( id);
			if (it==container.end())
				return true;
			else 
				return false;	
		}

		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::update() {
			Map_container new_container;
			for(iterator it=begin(); it!=end(); ++it)  {
				Id newid=it->second->getId();
				new_container[newid] = it->second;
			}
			container=new_container;
		}

		template< typename Tcomponent>
		void MeshComponentContainer< Tcomponent>::concatenate(MeshComponentContainer<Tcomponent>& other) {
			for(MeshComponentContainer<Tcomponent>::const_iterator it=other.begin(); it!=other.end(); ++it) {
				this->setEntity( it->second);
			}
		}
	}

}
