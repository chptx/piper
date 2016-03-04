#ifndef PIPER_CONTOURS_CONTOURSHBMINTERFACE_H
#define PIPER_CONTOURS_CONTOURSHBMINTERFACE_H

#ifdef WIN32
#	ifdef contours_EXPORTS
#		define CONTOURS_EXPORT __declspec( dllexport )
#	else
#		define CONTOURS_EXPORT __declspec( dllimport )
#	endif
#else
#	define CONTOURS_EXPORT
#endif

#include "hbm/HumanBodyModel.h"

namespace piper {
	namespace contours {

		/**
		* @brief A class which involves functions which includes interactions between contours and hbm.
		* It is intended to work as an interface between contours and hbm,
		* it covers only the necessarry functionalities involving hbm contours interactions.
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT ContoursHbmInterface {
		public:

			ContoursHbmInterface();
			~ContoursHbmInterface();

			/// <summary>
			/// Get the set of nodeids from the corresponding Landmark.
			/// </summary>
			/// <param name="c_femodel">The femodel - an object of current FEModel instance</param>
			/// <param name="c_meta">an object of Metadata. To use the metadata of the current context instance.
			/// <param name="c_name">Name of the corresponding landmark</param>
			/// <returns>A set of nodeids from corresponding Landmark.</returns>
			hbm::SId getLandmarkNodeids(hbm::FEModel& c_femodel, hbm::Metadata& c_meta, std::string c_name);


			/// <summary>
			/// Get the set of nodeids from the corresponding GenericMetadata.
			/// </summary>
			/// <param name="c_femodel">The femodel - an object of current FEModel instance</param>
			/// <param name="c_meta">an object of Metadata. To use the metadata of the current context instance.
			/// <param name="c_name">Name of the corresponding landmark</param>
			/// <returns>A set of nodeids from corresponding GenericMetadata.</returns>
			hbm::SId getGenericMetadataNodeids(hbm::FEModel& c_femodel, hbm::Metadata& c_meta, std::string c_name);


			/// <summary>
			/// Get the set of nodeids from the corresponding Entity.
			/// </summary>
			/// <param name="c_femodel">The femodel - an object of current FEModel instance</param>
			/// <param name="c_meta">an object of Metadata. To use the metadata of the current context instance.
			/// <param name="c_name">Name of the corresponding Entity</param>
			/// <returns>A set of nodeids from corresponding Entity.</returns>
			hbm::SId getEntityNodeids(hbm::FEModel& c_femodel, hbm::Metadata& c_meta, std::string c_name);




		};
	}
}
#endif

