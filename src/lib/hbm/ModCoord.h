#ifndef MODCOORD_H
#define MODCOORD_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <iostream>
#include <unordered_map>
#include <vector>
#include "Node.h"




namespace piper {
	namespace hbm {


		//!  ModCoord Class. 
		/*!
		ModCoord : backup of points
		Use to store the backup coordinates so that user can switch to earlier state
		User can discard teh modified state and can go back to the original state
		depending upon the boolean modified the member variables of this class can store the coordinates of the modified state or original state
		*/

		class HBM_EXPORT ModCoord  {
		public:
			
			//! A constructor.
			ModCoord();

			//! A constructor.
			/*!
			A contour constructor for backup coordinates.
			*/
			ModCoord(double a, double b, double c, int id, bool mod = false);
			double modx;	/*!< x coordinate of the state */ 
			double mody;	/*!< y coordinate of the state */  
			double modz;	/*!< z coordinate of the stae */ 
			int mpiperid;	/*!< ID of the Node whose coordinates are stored to keep track of the Node */ 
			bool modified;	/*!< depending upon this boolean the object of this class can store original or modified state coordinates */
			void backupCoord(std::set<Id>);
			
			
	};
	



//		backup_cord();
//		swap_cord();
//		check_cord();
	}

}
#endif

