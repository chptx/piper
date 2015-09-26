

namespace piper { 
	namespace hbm {

		template< typename T>
		T* FEModel::get(const std::string& key, const Id& id, const std::string& idstr) const {
			if (FEModel::idExist<T>( key, id, idstr)) {
				Id id = IdGenerator<T>::getIdfromIdFormat( key, id, str);
				return FEModel::get<T>( id);
			}
			else return nullptr;
		}


		template< typename T>
		T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) const {
			return FEModel::get<T>( key, id, idstr);
		}

		template< typename T>
		const T* FEModel::get(const std::string& key, const Id& id, const std::string& idstr) const {
			if (FEModel::idExist<T>( key, id, idstr)) {
				Id id = IdGenerator<T>::getIdfromIdFormat( key, id, str);
				return FEModel::get<T>( id);
			}
			else return nullptr;
		}


		template< typename T>
		const T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) const {
			return FEModel::get<T>( key, id, idstr);
		}

		template< typename T>
		bool FEModel::idExist(const std::string& key, const Id& id, const std::string& idstr) const {
			if (IdGenerator<T>::isRegisteredIdFormat( key, id, str)) {
				Id id=IdGenerator<T>::getIdfromIdFormat( key, id, str);
				return idExist<T>( id);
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
