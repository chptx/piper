#include "Frame.h"

#include "xmlTools.h"
#include <sstream>
#include <string>
#include <algorithm>

namespace piper {
	namespace hbm {

		Frame::Frame(tinyxml2::XMLElement* element):MeshComponentIdName< VId, Frame>( true), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {parseXml( element);}

		Frame::Frame(): MeshComponentIdName< VId, Frame>( ), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {};

		Frame::Frame( const std::string& key, bool registration): MeshComponentIdName< VId, Frame>( key,registration), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {};

		Frame::Frame( const std::string& key, const unsigned int& id, bool registration): MeshComponentIdName< VId, Frame>( key, id,registration), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {};

		Frame::Frame( const std::string& key, const std::string& idstr, bool registration): MeshComponentIdName< VId, Frame>( key, idstr,registration), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {};

		Frame::Frame( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration): MeshComponentIdName< VId, Frame>( key, id, idstr,registration), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {};

		Frame::Frame( const std::string& key, const IdVendor& idv, bool registration): MeshComponentIdName< VId, Frame>( key, idv,registration), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false),
			m_normalizedFirstdirection(false), m_normalizedSeconddirection(false) {};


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

		void Frame::setFirstDirection( const std::string& dir) {
			m_hasfirstdirection=true;
			std::string dirlower( dir);
			std::transform(dirlower.begin(), dirlower.end(), dirlower.begin(), ::tolower);
			if(!dirlower.compare("x"))
				m_firstdirection=AxisName::X;
			else if(!dirlower.compare("y"))
				m_firstdirection=AxisName::Y;
			else if(!dirlower.compare("z"))
				m_firstdirection=AxisName::Z;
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

		void Frame::setSecondDirection( const std::string& dir) {
			m_hasplane=true;
			std::string dirlower( dir);
			std::transform(dirlower.begin(), dirlower.end(), dirlower.begin(), ::tolower);
			if(!dirlower.compare("x"))
				m_plane=AxisName::X;
			else if(!dirlower.compare("y"))
				m_plane=AxisName::Y;
			else if(!dirlower.compare("z"))
				m_plane=AxisName::Z;
		}

		bool Frame::isCompletelyDefined() const {
			return (m_hasorigin && m_hasfirstd && m_hasplanedef && m_hasfirstdirection && m_hasplane);
		}

		bool Frame::hasOnlyOrigin() const {
			return (m_hasorigin && (!m_hasfirstd | !m_hasplanedef | !m_hasfirstdirection | !m_hasplane));
		}


		void Frame::getMatOrientation(const Coord& org, const Coord& cfirst, const Coord& cplane,
			AxisName firstdirection,
			AxisName SecondDirection,
			Eigen::Matrix3d& orient) {

				Eigen::Vector3d v1= cfirst - org;
				v1.normalize();
				Eigen::Vector3d v2= cplane - org;
				v2.normalize();
				Eigen::Vector3d v3=v1.cross(v2);
				v3.normalize();
				v2 = v3.cross(v1);
				v2.normalize();
				if (firstdirection==AxisName::X) {
					orient(0,0)=v1[0]; orient(0,1)=v1[1]; orient(0,2)=v1[2];
					if (SecondDirection==AxisName::Y) {
						orient(1,0)=v2[0]; orient(1,1)=v2[1]; orient(1,2)=v2[2];
						orient(2,0)=v3[0]; orient(2,1)=v3[1]; orient(2,2)=v3[2];
					}
					else if (SecondDirection==AxisName::Z) {
						v3=-v3;
						//orient(1,0)=v2[0]; orient(1,1)=v2[1]; orient(1,2)=v2[2];
						//orient(2,0)=v3[0]; orient(2,1)=v3[1]; orient(2,2)=v3[2];
						orient(1,0)=v3[0]; orient(1,1)=v3[1]; orient(1,2)=v3[2];
						orient(2,0)=v2[0]; orient(2,1)=v2[1]; orient(2,2)=v2[2];
					}
				}
				else if (firstdirection==AxisName::Y) {
					orient(1,0)=v1[0]; orient(1,1)=v1[1]; orient(1,2)=v1[2];
					if (SecondDirection==AxisName::X) {
						v3=-v3;
						orient(0,0)=v2[0]; orient(0,1)=v2[1]; orient(0,2)=v2[2];
						orient(2,0)=v3[0]; orient(2,1)=v3[1]; orient(2,2)=v3[2];
					}
					else if (SecondDirection==AxisName::Z) {
						orient(0,0)=v3[0]; orient(0,1)=v3[1]; orient(0,2)=v3[2];
						orient(2,0)=v2[0]; orient(2,1)=v2[1]; orient(2,2)=v2[2];
					}
				}
				else if (firstdirection==AxisName::Z) {
					orient(2,0)=v1[0]; orient(2,1)=v1[1]; orient(2,2)=v1[2];
					if (SecondDirection==AxisName::X) {
						orient(0,0)=v2[0]; orient(0,1)=v2[1]; orient(0,2)=v2[2];
						orient(1,0)=v3[0]; orient(1,1)=v3[1]; orient(1,2)=v3[2];
					}
					else if (SecondDirection==AxisName::Y) {
						v3=-v3;
						orient(0,0)=v3[0]; orient(0,1)=v3[1]; orient(0,2)=v3[2];
						orient(1,0)=v2[0]; orient(1,1)=v2[1]; orient(1,2)=v2[2];
					}
				}
				orient.transposeInPlace();
		}


		void Frame::getQuatOrientation(const Coord& org, const Coord& cfirst, const Coord& cplane,
			AxisName firstdirection,
			AxisName SecondDirection,
			Eigen::Quaternion<double>& quat) {
				Eigen::Matrix3d orient;
				getMatOrientation( org, cfirst, cplane, firstdirection, SecondDirection, orient);
				Eigen::Quaternion<double> quatt( orient);
				quat=quatt;
				quat = quat.normalized();
		}


		void Frame::serializeXml(tinyxml2::XMLElement* element) const {
			tinyxml2::XMLElement* xmlId;
			xmlId = element->GetDocument()->NewElement("Id");
			xmlId->SetText( m_id);
			element->InsertEndChild(xmlId);
			if (m_hasorigin) {
				tinyxml2::XMLElement* xml;
				xml = element->GetDocument()->NewElement("OriginId");
				xml->SetText( m_origin);
				element->InsertEndChild(xml);
			}
			if (m_hasfirstd) {
				tinyxml2::XMLElement* xml;
				xml = element->GetDocument()->NewElement("FirstDirectionId");
				xml->SetText( m_firstd);
				element->InsertEndChild(xml);
				xml = element->GetDocument()->NewElement("FirstDirectionNorm");
				xml->SetAttribute("normalized",m_normalizedFirstdirection);
				if (m_normalizedFirstdirection)
					xml->SetText( m_normFirstdirection);				
				element->InsertEndChild(xml);
			}
			if (m_hasfirstdirection) {
				tinyxml2::XMLElement* xml;
				xml = element->GetDocument()->NewElement("FirstDirectionAxis");
				std::string axisstr  =  AxisName_str[(unsigned int) m_firstdirection] ;
				xml->SetText( axisstr.c_str());
				element->InsertEndChild(xml);
			}
			if (m_hasplanedef) {
				tinyxml2::XMLElement* xml;
				xml = element->GetDocument()->NewElement("PlaneId");
				xml->SetText( m_planedef);
				element->InsertEndChild(xml);
				xml = element->GetDocument()->NewElement("SecondDirectionNorm");
				xml->SetAttribute("normalized",m_normalizedSeconddirection);
				if (m_normalizedSeconddirection)
					xml->SetText( m_normSeconddirection);				
				element->InsertEndChild(xml);
			}
			if (m_hasplane) {
				tinyxml2::XMLElement* xml;
				xml = element->GetDocument()->NewElement("PlaneAxis");
				std::string axisstr  =  AxisName_str[(unsigned int) m_plane] ;
				xml->SetText( axisstr.c_str());
				element->InsertEndChild(xml);
			}
		}

		void Frame::parseXml(tinyxml2::XMLElement* element) {
			std::stringstream id(element->FirstChildElement("Id")->GetText());
			id >> m_id;
			if (element->FirstChildElement("OriginId")) {
				m_hasorigin=true;
				std::stringstream id(element->FirstChildElement("OriginId")->GetText());
				id >> m_origin;
			}
			if (element->FirstChildElement("FirstDirectionId")) {
				m_hasfirstd=true;
				std::stringstream id(element->FirstChildElement("FirstDirectionId")->GetText());
				id >> m_firstd;
				if (element->FirstChildElement("FirstDirectionNorm")->BoolAttribute("normalized")) {
					m_normalizedFirstdirection=true;
					std::vector<double> val;
					parseValue( val, element->FirstChildElement("FirstDirectionNorm"));
					m_normFirstdirection = val[0];
				}
				else
					m_normalizedFirstdirection=false;
			}

			//
			if (element->FirstChildElement("FirstDirectionAxis")) {
				m_hasfirstdirection=true;
				setFirstDirection( element->FirstChildElement("FirstDirectionAxis")->GetText());
			}
			if (element->FirstChildElement("PlaneId")) {
				m_hasplanedef=true;
				std::stringstream id(element->FirstChildElement("PlaneId")->GetText());
				id >> m_planedef;
				if (element->FirstChildElement("SecondDirectionNorm")->BoolAttribute("normalized")) {
					m_normalizedSeconddirection=true;
					std::vector<double> val;
					parseValue( val, element->FirstChildElement("SecondDirectionNorm"));
					m_normSeconddirection = val[0];
				}
				else
					m_normalizedFirstdirection=false;
			}

			if (element->FirstChildElement("PlaneAxis")) {
				m_hasplane=true;
				setSecondDirection( element->FirstChildElement("PlaneAxis")->GetText());
			}

		}

		Coord Frame::normFirstDirection( const Coord& org, const Coord& coord, const double& norm) {
			Eigen::Vector3d v1= coord - org;
			m_normFirstdirection = v1.norm();
			v1.normalize();
			Coord newcoord = org + v1*norm;
			m_normalizedFirstdirection = true;
			return newcoord;
		}

		Coord Frame::normSecondDirection( const Coord& org, const Coord& coord, const double& norm) {
			Eigen::Vector3d v1= coord - org;
			m_normSeconddirection = v1.norm();
			v1.normalize();
			Coord newcoord = org + v1*norm;
			m_normalizedSeconddirection = true;
			return newcoord;
		}

	}
}