#ifndef _BACKUPCOORD_H
#define _BACKUPCOORD_H


#include <iostream>
#include <unordered_map>
#include <vector>
#include "hbm/Node.h"
//#include "FEModel.h"



using namespace std;


namespace piper {
	namespace hbm {

	class BackupCoord  {
		public:
			BackupCoord(){
			}
			BackupCoord(double a, double b, double c, int id, bool mod = false){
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

