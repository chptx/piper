#ifndef PIPER_HBM_CONTOURCLdof_H
#define PIPER_HBM_CONTOURCLdof_H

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

		
        class HBM_EXPORT ContourCLdof {
		public:
			ContourCLdof();
			~ContourCLdof();

			private:


				std::vector<std::string> motion_axes;
				std::vector<std::string> reference_axes;
				std::vector<std::string> target_axes;
				std::string dofname;

			public:

				std::vector<std::string> getMotionaxes();
				std::vector<std::string> getReferenceaxes();
				std::vector<std::string> getTargetaxes();
				std::string getdofname();
				void setMotionaxes(std::string axes1, std::string axes2);
				void setReferenceaxes(std::string axes1, std::string axes2);
				void setTargetaxes(std::string axes1, std::string axes2);
				void setName(std::string dofname);
           
				
		};



	}
}
#endif

