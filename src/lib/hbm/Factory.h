#ifndef FACTORY__H
#define FACTORY__H

#include <map>
#include <string>
#include <functional>

// with auto registration to avoid dummy instance in registration with clone approach: http://www.codeproject.com/Articles/3734/Different-ways-of-implementing-factories
// http://stackoverflow.com/questions/10676498/factory-pattern-allocating-memory-at-compile-time-and-how-to-print-compile-time

namespace piper { 
	namespace hbm {

        template <class Object,class Key=std::string> class Factory
		{
			typedef Object* ObjectPtr;
		public:
			static Factory<Object, Key> * Instance();
			static ObjectPtr CreateInstance(Key key);
			void RegisterFactoryFunction(Key key, std::function<ObjectPtr(void)> classFactoryFunction);

		private:
			static std::map<Key, std::function<ObjectPtr(void)>> factoryFunctionRegistry;
		};




        template<class BaseObject, class Object, class Key=std::string>
		class Registrar {
		public:
			Registrar(Key key)
			{
				// register the class factory function 
				Factory<BaseObject, Key>::Instance()->RegisterFactoryFunction(key,
					[](void) -> BaseObject * { return new Object();});
			}
		};
	}
}
#include "Factory.inl"

#endif // FACTORY__H
