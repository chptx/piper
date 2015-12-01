#ifndef MODELWRITER__H
#define MODELWRITER__H

#include "FEModel.h"

#include <tinyxml/tinyxml2.h>

namespace piper {
	namespace hbm {
		enum VTK_Cell_Type	{
			VTK_VERTEX=1, VTK_POLY_VERTEX=2, VTK_LINE=3, VTK_TRIANGLE=5, VTK_QUAD=9, VTK_TETRA=10, VTK_HEXAHEDRON=12, VTK_WEDGE=13, VTK_PYRAMID=14
		};

		class ModelWriter {
		public:
			void write(const std::string& filename, const FEModel *femodel, bool verbose=false);

		private:
			bool writeVTK(const std::string& filename, const FEModel *femodel);
			void writeGroupInPiece( tinyxml2::XMLDocument& vtudoc, tinyxml2::XMLElement* VTKFileElt, const std::string& name, SId& sid);
		};
	}
}

#endif