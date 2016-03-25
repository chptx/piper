#ifndef IDGENERATOR__H
#define IDGENERATOR__H

//#ifdef WIN32
//#	ifdef hbm_EXPORTS
//#		define HBM_EXPORT __declspec( dllexport )
//#	else
//#		define HBM_EXPORT __declspec( dllimport )
//#	endif
//#else
//#	define HBM_EXPORT
//#endif

#include "types.h"

namespace piper { 
	namespace hbm {

		/**
		* @brief The IdGenerator class count mesh components of type T and provides an unique id
		*
		* @author Erwan Jolivet @date 2015
		* \ingroup libhbm
		*/
		template <typename T>
        class IdGenerator {

		public:
			IdGenerator() {
				++counter;
				++lastId;
			}
			~IdGenerator() {
				 --counter;
                 if (counter == 0)
                     lastId = -1;
			 }
			static int getLastId() { 
				return lastId; 
			}
			static int getCounter() { 
				return counter; 
			}

		protected:
			/// last id generate to contrust a mesh component of type T
			static int lastId;
			// counter of mesh component of type T
			static unsigned int counter;

			void setLastId(int const& value) {
                if (lastId<value)
                    lastId = value;
            }
		};
		template <typename T>
		int IdGenerator<T>::lastId = -1;
		template <typename T>
		unsigned int IdGenerator<T>::counter = 0;
	}
}
//#include "IdGenerator.inl"

#endif
