#include "IdGenerator.inl"
#include "hbm/HumanBodyModel.h"

#include <sstream>

template class piper::hbm::IdGenerator<piper::hbm::Node>;
template class piper::hbm::IdGenerator<piper::hbm::Element1D>;
template class piper::hbm::IdGenerator<piper::hbm::Element2D>;
template class piper::hbm::IdGenerator<piper::hbm::Element3D>;
template class piper::hbm::IdGenerator<piper::hbm::GroupId>;
template class piper::hbm::IdGenerator<piper::hbm::Frame>;
template class piper::hbm::IdGenerator<piper::hbm::FEJoint>;
template class piper::hbm::IdGenerator<piper::hbm::FEModelParameter>;


namespace piper { 
	namespace hbm {
		std::string IdVendor::IdVendorstring() const {
			std::string str;
			if (id!=-1) {
				std::ostringstream oss;
				oss << id;
				str = oss.str();
			}
			if (idstr!= "none") {
				if (id!=-1) 
					str +="-";
				str += idstr;
			}
			return str;
		}


		std::string IdFormat::IdFormatstring() const {
			std::string str;
			str += k;
			str += "-";
			str += id.IdVendorstring();
			return str;
		}

	}
}