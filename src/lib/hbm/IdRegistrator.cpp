#include "IdRegistrator.inl"
#include "Node.h"
#include "Element.h"
#include "Group.h"
#include "Frame.h"
#include "FEModelParameter.h"

#include <sstream>

template class piper::hbm::IdRegistrator<piper::hbm::Node, piper::hbm::Node>;
template class piper::hbm::IdRegistrator<piper::hbm::Element1D, piper::hbm::Element1D>;
template class piper::hbm::IdRegistrator<piper::hbm::Element2D, piper::hbm::Element2D>;
template class piper::hbm::IdRegistrator<piper::hbm::Element3D, piper::hbm::Element3D>;
template class piper::hbm::IdRegistrator<piper::hbm::GroupId, piper::hbm::GroupNode>;
template class piper::hbm::IdRegistrator<piper::hbm::GroupId, piper::hbm::GroupElements1D>;
template class piper::hbm::IdRegistrator<piper::hbm::GroupId, piper::hbm::GroupElements2D>;
template class piper::hbm::IdRegistrator<piper::hbm::GroupId, piper::hbm::GroupElements3D>;
template class piper::hbm::IdRegistrator<piper::hbm::GroupId, piper::hbm::GroupGroups>;
template class piper::hbm::IdRegistrator<piper::hbm::Frame, piper::hbm::Frame>;
template class piper::hbm::IdRegistrator<piper::hbm::FEModelParameter, piper::hbm::FEModelParameter>;


namespace piper {
	namespace hbm {
		namespace detail {

			IdVendor::IdVendor() : idstr("none"), id(-1) {};
			IdVendor::IdVendor(const int& id) : idstr("none"), id(id) {}
			IdVendor::IdVendor(const std::string& idstr) : idstr(idstr), id(-1) {}
			IdVendor::IdVendor(const int& id, const std::string& idstr) : idstr(idstr), id(id) {}

			bool IdVendor::operator <(const IdVendor& other) const {
				if (idstr.compare(other.idstr) == 0)
					return id<other.id;
				return idstr.compare(other.idstr)<0;
			}

			bool IdVendor::operator ==(const IdVendor& other) const {
				return ((idstr == other.idstr) && (id == other.id));
			}

			bool IdVendor::operator !=(const IdVendor& other) const {
				return (!(*this == other));
			}

			std::string IdVendor::infoId() const {
				std::string str;
				if (id != -1) {
					std::ostringstream oss;
					oss << id;
					str = oss.str();
				}
				if (idstr != "none") {
					if (id != -1)
						str += "-";
					str += idstr;
				}
				return str;
			}


			IdFormat::IdFormat() {}
			IdFormat::IdFormat(const std::string& k, const int& idv, const std::string& idstr) :k(k), idv(IdVendor(idv, idstr)) {}
			IdFormat::IdFormat(const std::string& k, const std::string& idstr, const int& idv) : k(k), idv(IdVendor(idv, idstr)) {}
			IdFormat::IdFormat(const std::string& k, const IdVendor& idv) : k(k), idv(idv) {}

			bool IdFormat::operator <(const IdFormat& other) const {
				if (k.compare(other.k) == 0)
					return idv < other.idv;
				return k.compare(other.k)<0;
			}
			bool IdFormat::operator ==(const IdFormat& other) const {
				return ((k == other.k) && (idv == other.idv));
			}
			bool IdFormat::operator !=(const IdFormat& other) const {
				return (!(*this == other));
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