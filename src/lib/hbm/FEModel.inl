

namespace piper { 
	namespace hbm {

		template< typename T>
		T* FEModel::get(const std::string& key, const Id& id, const std::string& idstr) {
			if (idExist<T>( key, id, idstr)) {
				Id idcur = IdGenerator<T>::getIdfromIdFormat( key, id, idstr);
				return get<T>( idcur);
			}
			else return nullptr;
		}


		template< typename T>
		T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) {
			return get<T>( key, id, idstr);
		}

		template< typename T>
		const T* FEModel::get(const std::string& key, const Id& id, const std::string& idstr) const {
			if (idExist<T>( key, id, idstr)) {
				Id id = IdGenerator<T>::getIdfromIdFormat( key, id, str);
				return get<T>( id);
			}
			else return nullptr;
		}


		template< typename T>
		const T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) const {
			return get<T>( key, id, idstr);
		}

		template< typename T>
		bool FEModel::idExist(const std::string& key, const Id& id, const std::string& idstr) const {
			if (IdGenerator<T>::isRegisteredIdFormat( key, id, idstr)) {
				Id idcur=IdGenerator<T>::getIdfromIdFormat( key, id, idstr);
				return idExist<T>( idcur);
			}
			else return false;
		}

		template< typename T>
		bool FEModel::idExist(const std::string& key, const std::string& idstr, const Id& id) const {
			return idExist<T>( key, id, idstr);
		}

		template<class T>
		bool FEModel::isValidId( const MeshComponentContainer<T>& container, const Id& id) {
			return container.isValidId( id);
		}

		template<class contT, class T>
		void FEModel::setComponent( contT* container, T* component) {
			container->setEntity( component);
		}

	}
}




//#endif
