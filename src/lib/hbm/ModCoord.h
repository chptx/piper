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

		class HBM_EXPORT ModCoord  {
		public:
			ModCoord();
			ModCoord(double a, double b, double c, int id, bool mod = false);
			void hello();
			double modx;
			double mody;
			double modz;
			int mpiperid;
			bool modified;
			std::set<Id> backupCoord(std::set<Id>);
	};
	



//		backup_cord();
//		swap_cord();
//		check_cord();
	}

}
#endif

