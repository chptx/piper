

namespace piper {
	namespace hbm {

		template< typename T>
		bool FEModel::getCorrespondingId(Id& idcomp, const std::string& key, const std::string& idstr, const Id& id) const {
			return getCorrespondingId<T>(idcomp, key, id, idstr);
		}


		template< typename T>
		T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id) {
			return get<T>(key, id, idstr);
		}

		template< typename T>
		const T* FEModel::get(const std::string& key, const std::string& idstr, const Id& id)const {
			return get<T>(key, id, idstr);
		}

		template<class contT, class T>
		void FEModel::setComponent(contT* container, T* component) {
			container->setEntity(component);
		}


		template<class T>
		void FEModel::registerComponent(T* component, const std::string& key, const std::string& idstr, const Id& id) {
			registerComponent(component, key, id, idstr);
		}

	}
}

