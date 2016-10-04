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

#include "Contour.h"
namespace piper {
	namespace hbm {


        class HBM_EXPORT ApriorKnowledge {
            public:

                ApriorKnowledge();
                ~ApriorKnowledge();

				/// Relative Motion of vertebrae for movement in all three reference plane
				
				std::vector<double> neckLateralAngle;    /// Reference Plane : Frontal Plane

				std::vector<double> neckRotationAngle;    /// Rotation : Transverse Plane

				std::vector<double> neckFlexionAngle;     /// Reference Plance :  Sagittal Plane

		};



	}
}
#endif

