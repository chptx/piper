#ifndef PIPER_HBM_APRIORKNOWLEDGE_H
#define PIPER_HBM_APRIORKNOWLEDGE_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif
namespace piper {
	namespace hbm {


        class HBM_EXPORT ApriorKnowledge {
            public:

                ApriorKnowledge();
                ~ApriorKnowledge();


		};



	}
}
#endif

