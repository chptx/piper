

namespace piper {
	namespace hbm {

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
		void FEModel::set(T* component, const std::string& key, const std::string& idstr, const Id& id) {
			set(component, key, id, idstr);
		}

	}
}

