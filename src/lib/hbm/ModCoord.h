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
//#include "FEModel.h"



using namespace std;


namespace piper {
	namespace hbm {

	class ModCoord  {
		public:
			ModCoord(){
			}
			ModCoord(double a,double b,double c,int id, bool mod = false){
				modx = a;
				mody = b;
				modz = c;
				mpiperid = id;
				modified = mod;
			}

			double modx;
			double mody;
			double modz;
			int mpiperid;
			bool modified;
	};
	
	}

}
#endif

