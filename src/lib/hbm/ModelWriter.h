#ifndef MODELWRITER__H
#define MODELWRITER__H

#include "FEModel.h"

#include <tinyxml/tinyxml2.h>

namespace piper {
	namespace hbm {
		class ModelWriter {
		public:
			void write(const std::string& filename, const FEModel *femodel, bool verbose=true);

		private:
			bool writeVTK(const FileParts filename, const FEModel *femodel);

			template<typename T>
			void writeDataArray(tinyxml2::XMLElement * elt, const std::string name, const std::string type, int nbcomponent, const std::vector<T> & data);


	};
	}
}

#endif