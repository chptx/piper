#ifndef MODELREADER__H
#define MODELREADER__H

#include "FEModel.h"
//#include "Helper.h"

#include <tinyxml/tinyxml2.h>

#include <sstream>

namespace piper {
	namespace hbm {
		class ModelReader {

		public:
			void read(const std::string& filename, FEModel *femodel, bool verbose=false);

		private:
			bool readVTK(const std::string& filename, FEModel *femodel, std::stringstream& ss);
			template<typename T>
			bool loadVTKDataArray(tinyxml2::XMLElement* dataArrayElt, std::vector<T>& data, int size=0);
		};

	}
}

#endif