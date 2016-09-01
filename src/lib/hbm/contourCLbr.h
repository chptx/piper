#ifndef PIPER_HBM_CONTOURCLBR
#define PIPER_HBM_CONTOURCLBR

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

		/**
		* @brief A class which defines the basic datastructure of Contour based Body Regions in HumanBody.
		* Each body region is associated with a vector of Children Joints.
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class ContourCLj;

		class HBM_EXPORT ContourCLbr {
		public:

			ContourCLbr();
			~ContourCLbr();
            
      
			std::string name;
			std::vector<std::string> cplandmarks;
			std::vector<Eigen::Vector3d> ctrlpts;
			std::vector<ContourCLj*> childrenjts;
			std::string circumf;
			std::vector<std::string> circumfvec;
			std::vector<Contour*> brcont;
            bool flexible;
            std::string skingenericmetadata;
            std::string fleshgenericmetadata;
			std::string description;
			std::vector<std::string> cplandmarks_info;
			std::vector<std::string> circumfvec_info;

        public:
			void setName(std::string name);
			void setBodyRegionLandmarks(std::vector<std::string>);
			void addChildJoint(ContourCLj*);
		};



	}
}
#endif

