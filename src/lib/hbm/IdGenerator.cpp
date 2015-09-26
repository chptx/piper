#include "IdGenerator.inl"
#include "hbm/HumanBodyModel.h"

#include <sstream>

template class piper::hbm::IdGenerator<piper::hbm::Node>;
template class piper::hbm::IdGenerator<piper::hbm::Element1D>;
template class piper::hbm::IdGenerator<piper::hbm::Element2D>;
template class piper::hbm::IdGenerator<piper::hbm::Element3D>;
template class piper::hbm::IdGenerator<piper::hbm::GroupId>;
template class piper::hbm::IdGenerator<piper::hbm::Frame>;
template class piper::hbm::IdGenerator<piper::hbm::FEModelParameter>;


namespace piper { 
	namespace hbm {
		namespace detail {

			IdVendor::IdVendor(): idstr("none"), id(-1) {};
			IdVendor::IdVendor ( const int& id): idstr("none"), id(id) {}
			IdVendor::IdVendor ( const std::string& idstr): idstr(idstr), id(-1) {}
			IdVendor::IdVendor ( const int& id, const std::string& idstr): idstr(idstr), id(id) {}

			bool IdVendor::operator <(const IdVendor& other) const {
				if (idstr.compare(other.idstr)==0)
					return id<other.id;
				return idstr.compare(other.idstr)<0;
			}

			bool IdVendor::operator ==(const IdVendor& other) const {
				return ((idstr==other.idstr) && (id==other.id));
			}

			bool IdVendor::operator !=(const IdVendor& other) const {
				return (!(*this==other));
			}

			int IdVendor::m_id() const {
				return id;
			}

			std::string IdVendor::m_idstr() const {
				return idstr;
			}


			std::string IdVendor::infoId() const {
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


			std::string IdFormat::infoId() const {
				std::string str;
				str += k;
				str += "-";
				str += idv.infoId();
				return str;
			}

		}
	}
}