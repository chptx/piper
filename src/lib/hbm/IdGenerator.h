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

		template <typename T>
		class IdGenerator {

		public:
			IdGenerator() {
				++counter;
				++lastId;
			}
			~IdGenerator() {
				 --counter;
			 }
			static int getLastId() { 
				return lastId; 
			}
			static int getCounter() { 
				return counter; 
			}

		protected:
			static int lastId;
			static unsigned int counter;
		};
		template <typename T>
		int IdGenerator<T>::lastId = -1;
		template <typename T>
		unsigned int IdGenerator<T>::counter = 0;
	}
}
//#include "IdGenerator.inl"

#endif
