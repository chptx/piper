#ifndef FACTORY_INL
#define FACTORY_INL

#include "Factory.h"

namespace piper { 
	namespace hbm {

		template <class Object,class Key>
		std::map<Key, std::function<Object*(void)>> Factory<Object,Key>::factoryFunctionRegistry=std::map<Key,std::function<Object*(void)>>();

		template <class Object,class Key>
		Object * Factory<Object, Key>::CreateInstance(Key key)
		{
			Object * instance = nullptr;
			typename std::map<Key, std::function<Object*(void)>>::iterator it=factoryFunctionRegistry.find(key);
			if(it!=factoryFunctionRegistry.end())
			{
				instance=it->second();
			}
			return instance;
		}

		template <class Object,class Key>
		Factory<Object, Key> * Factory<Object, Key>::Instance()
		{
			static Factory<Object, Key> factory;
			return &factory;
		}

		template <class Object,class Key>
		void Factory<Object, Key>::RegisterFactoryFunction(Key key, std::function<Object*(void)> classFactoryFunction)
		{
			// register the class factory function
			factoryFunctionRegistry[key] = classFactoryFunction;
			//std::cout << "Registering class '" << key << "'\n";

		}
	}
}

#endif
