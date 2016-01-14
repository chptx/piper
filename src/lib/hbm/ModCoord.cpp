#include <sstream>
#include <fstream>
#include <string>
#include "ModCoord.h"

namespace piper {
	namespace hbm {

		

		ModCoord::ModCoord(){}


		ModCoord::ModCoord(double a, double b, double c, int id, bool mod){
			modx = a;
			mody = b;
			modz = c;
			mpiperid = id;
			modified = mod;
		}

		void ModCoord::hello(){
			std::cout << "yey";
		}

		void backupCoord(std::set<Id> sidnodes){

		}




}

}