

namespace piper { 
	namespace hbm {

		template< typename T>
		bool FEModel::idExist(const std::string& key, const std::string& idstr, const Id& id) const {
			return idExist<T>(key, id, idstr);
		}

		template< typename T>
		bool FEModel::idExist(const std::set<std::string>& key, const Id& id, const std::string& idstr) const{
			for (std::set<std::string>::const_iterator it = key.begin(); it != key.end(); ++it) {
				if (idExist<T>(*it, id, idstr))
					return true;
			}
			return false;
		}

		template< typename T>
		bool FEModel::getCorrespondingId(Id& idcomp, const std::set<std::string>& key, const Id& id, const std::string& idstr) const{
			for (std::set<std::string>::const_iterator it = key.begin(); it != key.end(); ++it) {
				if (getCorrespondingId<T>(idcomp, *it, id, idstr))
					return true;
			}
			return false;
		}

		template< typename T>
		bool FEModel::getCorrespondingId(Id& idcomp, const std::string& key, const std::string& idstr, const Id& id) const {
			return getCorrespondingId<T>(idcomp, key, id, idstr);
		}

		template< typename T>
		T* FEModel::get(const std::string& key, const Id& id, const std::string& idstr) {
			Id idcomp;
			if (getCorrespondingId<T>(idcomp, key, id, idstr)) {
				return get<T>(idcomp);
			}
			else return nullptr;
		}


		template< typename T>
		T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) {
			return get<T>( key, id, idstr);
		}

		template< typename T>
		const T* FEModel::get(const std::string& key, const Id& id, const std::string& idstr) const {
			Id idcomp;
			if (getCorrespondingId<T>(idcomp, key, id, idstr)) {
				return get<T>(idcomp);
			}
			else return nullptr;
		}

		template< typename T>
		const T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id)const {
			return get<T>(key, id, idstr);
		}

		//template< typename T>
		//const T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) const {
		//	return get<T>( key, id, idstr);
		//}

		//template< typename T>
		//bool FEModel::idExist(const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (IdGenerator<T>::isRegisteredIdFormat( key, id, idstr)) {
		//		Id idcur=IdGenerator<T>::getIdfromIdFormat( key, id, idstr);
		//		return idExist<T>( idcur);
		//	}
		//	else return false;
		//}





		//template<class T>
		//bool FEModel::isValidId( const MeshComponentContainer<T>& container, const Id& id) {
		//	return container.isValidId( id);
		//}

		template<class contT, class T>
		void FEModel::setComponent( contT* container, T* component) {
			container->setEntity( component);
		}


		template<class T>
		void FEModel::registerComponent(T* component, const std::string& key, const std::string& idstr, const Id& id) {
			registerComponent(component, key, id, idstr);
		}

		template<class T>
		void FEModel::deleteComponent(const VId& vid) {
			for (VId::const_iterator it = vid.begin(); it != vid.end(); ++it) {
				deleteComponent<T>(*it);
			}
		}

	}
}




//#endif
