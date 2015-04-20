#ifndef IOMESHCOMPONENT__H
#define IOMESHCOMPONENT__H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif
#include<set>

#include "Helper.h"
#include "types.h"

namespace piper {
	namespace hbm {
		class IReader;
		class FEModel;

		class IMeshComponentIO {
		public:		
			template< class Reader, class component>
			void read(IReader* reader, FEModel* mesh); // for mesh reader
			// for mesh writer
			// for mesh updater		
			virtual ~IMeshComponentIO() {}
		};

		class IBase {
		public:
			//virtual void print() const=0;
			virtual void convId( std::map<Id,Id>& map_id)=0;
		};

		class IMeshComponent {
		public:
			virtual void add(FEModel* mesh)=0;
			//virtual void del(Mesh* mesh, const Id id)=0; //TODO
			virtual ~IMeshComponent() {}
		};



		class IMeshComponentContainer {
		public:				
			//virtual void printInfo() const=0;
			virtual ~IMeshComponentContainer() {};
		};
	}
}

#endif
