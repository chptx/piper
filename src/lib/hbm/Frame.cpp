#include "Frame.h"
#include "xmlTools.h"
#include <sstream>
#include <string>
#include <algorithm>

namespace piper {
	namespace hbm {

		void Frame::convId( std::map<Id,Id>& map_id) {
			for (size_t n=0; n<size(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}

		void Frame::setOrigin( const Id& id) {
			m_origin = id;
		}

		void Frame::setFirstDirection( const Id& id, AxisName dir) {
			m_firstd = id;
			m_firstdirection=dir;
		}

		void Frame::setPlane( const Id& id, Plane plane) {
			m_planedef = id;
			m_plane=plane;
		}

		Frame::Plane Frame::setPlaneTypefromStr(const std::string& planestr) {
			std::string planestrlower=planestr;
			std::transform(planestrlower.begin(), planestrlower.end(), planestrlower.begin(), ::tolower);
			if(planestrlower=="xy")
				return Plane::XY;
			if(planestrlower=="xz")
				return Plane::XZ;
			if(planestrlower=="yx")
				return Plane::XY;
			if(planestrlower=="yz")
				return Plane::YZ;
			if(planestrlower=="zx")
				return Plane::XZ;
			if(planestrlower=="zy")
				return Plane::YZ;
		}
	}
}