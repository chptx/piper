#include "Frame.h"
#include "xmlTools.h"
#include <sstream>
#include <string>
#include <algorithm>

namespace piper {
	namespace hbm {

		Frame::Frame(): m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {}

		Frame::Frame( const Id id): m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false), MeshComponentIdName< VId>( id) {};

		void Frame::convId( std::map<Id,Id>& map_id) {
			for (size_t n=0; n<size(); n++) {
				m_def[n] = map_id[m_def[n]];
			}
		}


		void Frame::setOrigin( const Id& id) {
			m_origin = id;
			m_hasorigin = true;
		}

		void Frame::setFirstDirection( const Id& id, AxisName dir) {
			m_firstd = id;
			m_firstdirection=dir;
			m_hasfirstd=true;
			m_hasfirstdirection=true;
		}

		void Frame::setFirstDirection( const Id& id) {
			m_hasfirstd=true;
			m_firstd = id;
		}

		void Frame::setFirstDirection(AxisName dir) {
			m_hasfirstdirection=true;
			m_firstdirection=dir;
		}

		void Frame::setSecondDirection( const Id& id, AxisName dir) {
			m_planedef = id;
			m_plane=dir;
			m_hasplanedef=true;
			m_hasplane=true;
		}

		void Frame::setSecondDirection( const Id& id) {
			m_hasplanedef=true;
			m_planedef = id;
		}

		void Frame::setSecondDirection( AxisName dir) {
			m_plane=dir;
			m_hasplane=true;
		}


		bool Frame::isCompletelyDefined() const {
			return (m_hasorigin && m_hasfirstd && m_hasplanedef && m_hasfirstdirection && m_hasplane);
		}

		bool Frame::hasOnlyOrigin() const {
			return (m_hasorigin && (!m_hasfirstd | !m_hasplanedef | !m_hasfirstdirection | !m_hasplane));
		}


		void Frame::getMatOrientation(const Nodecoord& org, const Nodecoord& cfirst, const Nodecoord& cplane,
			AxisName firstdirection,
			AxisName SecondDirection,
			Orient& orient) {
				Vector v1=Vector( org, cfirst);
			v1.normalize();
			Vector v2=Vector( org, cplane);
			v2.normalize();
			Vector v3=v1.cross(v2);
			v3.normalize();
			v2 = v3.cross(v1);
			v2.normalize();
			if (firstdirection==Frame::AxisName::X) {
				orient[0*3+0]=v1.vx; orient[0*3+1]=v1.vy; orient[0*3+2]=v1.vz;
				if (SecondDirection==Frame::AxisName::Y) {
					orient[1*3+0]=v2.vx; orient[1*3+1]=v2.vy; orient[1*3+2]=v2.vz;
					orient[2*3+0]=v3.vx; orient[2*3+1]=v3.vy; orient[2*3+2]=v3.vz;
				}
				else if (SecondDirection==Frame::AxisName::Z) {
					v3=-v3;
					//orient[1*3+0]=v2.vx; orient[1*3+1]=v2.vy; orient[1*3+2]=v2.vz;
					//orient[2*3+0]=v3.vx; orient[2*3+1]=v3.vy; orient[2*3+2]=v3.vz;
					orient[1*3+0]=v3.vx; orient[1*3+1]=v3.vy; orient[1*3+2]=v3.vz;
					orient[2*3+0]=v2.vx; orient[2*3+1]=v2.vy; orient[2*3+2]=v2.vz;
				}
			}
			else if (firstdirection==Frame::AxisName::Y) {
				orient[1*3+0]=v1.vx; orient[1*3+1]=v1.vy; orient[1*3+2]=v1.vz;
				if (SecondDirection==Frame::AxisName::X) {
					v3=-v3;
					orient[0*3+0]=v2.vx; orient[0*3+1]=v2.vy; orient[0*3+2]=v2.vz;
					orient[2*3+0]=v3.vx; orient[2*3+1]=v3.vy; orient[2*3+2]=v3.vz;
				}
				else if (SecondDirection==Frame::AxisName::Z) {
					orient[0*3+0]=v3.vx; orient[0*3+1]=v3.vy; orient[0*3+2]=v3.vz;
					orient[2*3+0]=v2.vx; orient[2*3+1]=v2.vy; orient[2*3+2]=v2.vz;
				}
			}
			else if (firstdirection==Frame::AxisName::Z) {
				orient[2*3+0]=v1.vx; orient[2*3+1]=v1.vy; orient[2*3+2]=v1.vz;
				if (SecondDirection==Frame::AxisName::X) {
					orient[0*3+0]=v2.vx; orient[0*3+1]=v2.vy; orient[0*3+2]=v2.vz;
					orient[1*3+0]=v3.vx; orient[1*3+1]=v3.vy; orient[1*3+2]=v3.vz;
				}
				else if (SecondDirection==Frame::AxisName::Y) {
					v3=-v3;
					orient[0*3+0]=v3.vx; orient[0*3+1]=v3.vy; orient[0*3+2]=v3.vz;
					orient[1*3+0]=v2.vx; orient[1*3+1]=v2.vy; orient[1*3+2]=v2.vz;
				}
			}
		}


		void Frame::getQuatOrientation(const Nodecoord& org, const Nodecoord& cfirst, const Nodecoord& cplane,
				AxisName firstdirection,
				AxisName SecondDirection,
				Quaternion& quat) {
			Orient orient;
			getMatOrientation( org, cfirst, cplane, firstdirection, SecondDirection, orient);
			Quaternion_from_matrotation( quat, orient);
			quat = quat.unitQuaternion();
		}
	}
}