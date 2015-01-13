

namespace piper { 
	namespace hbm {

		template<class T>
		bool FEmodel::isValidId( const MeshComponentContainer<T>& container, const Id& id) {
			return container.isValidId( id);
		}

		template<class contT, class T>
		void FEmodel::setComponent( contT* container, const T* component) {
			container->setEntity( component);
		}

	}
}




//#endif
