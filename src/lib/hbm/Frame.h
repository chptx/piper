#ifndef PIPER_HBM_FRAME_H
#define PIPER_HBM_FRAME_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <string>
#include <set>
#include <array>

#include <Eigen/Dense>
#include <Eigen/Geometry>

#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"
#include "Node.h"

namespace piper {
	namespace hbm {
			HBM_EXPORT enum class AxisName {X=0, Y, Z, SIZE }; // SIZE must be the last element
			static const std::array<std::string,4> AxisName_str={{"X","Y", "Z"}};

		/**
		* @brief A Frame.
		*
		* Container for a frame defined by three nodes and store information to be able to generate orientation quaternion 
		*
		* @author Erwan Jolivet @date 2015
		*/
		class HBM_EXPORT Frame : public MeshComponentIdName< VId, Frame> {
		public :


			//enum AxisName {
			//	X, /*!<  defines local x axis */
			//	Y, /*!<  defines local y axis */
			//	Z  /*!<  defines local z axis */
			//};

			/*!
			*  \brief Constructor
			*
			*  Constructor of Frame
			*
			*/
			Frame(): MeshComponentIdName< VId, Frame>( ), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {};
			explicit Frame(tinyxml2::XMLElement* element): m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {parseXml( element);}
			Frame( const std::string& key, const unsigned int& id): MeshComponentIdName< VId, Frame>( key, id), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {};
			Frame( const std::string& key, const std::string& idstr): MeshComponentIdName< VId, Frame>( key, idstr), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {};
			Frame( const std::string& key, const unsigned int& id, const std::string& idstr): MeshComponentIdName< VId, Frame>( key, id, idstr), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {};
			Frame( const std::string& key, const IdVendor& idv): MeshComponentIdName< VId, Frame>( key, idv), m_hasorigin(false), m_hasfirstd(false), m_hasplanedef(false), m_hasfirstdirection(false), m_hasplane(false) {};
			//Frame( const Id id);



			/*!
			*  \brief set origin of the frame
			*
			*  \param id:  node id for origin
			*
			*/
			void setOrigin( const Id& id);
			/*!
			*  \brief set first direction of the frame
			*
			*  \param id: node id along the first direction
			*  \param dir: axis name of the first direction
			*/
			void setFirstDirection( const Id& id, AxisName dir);
			void setFirstDirection( const Id& id);
			void setFirstDirection( AxisName dir);
			void setFirstDirection( const std::string& dir);
			/*!
			*  \brief set node id to defined plane
			*
			*  \param id: node id to defined plane with origin and first direction node
			*  \param dir: definition of axis to define local plan with first axis
			*/
			void setSecondDirection( const Id& id, AxisName dir);
			void setSecondDirection( const Id& id);
			void setSecondDirection( AxisName dir);
			void setSecondDirection( const std::string& dir);
			/*!
			*  \brief normalized second direction, defined new node coord
			*
			*/
			Coord normSecondDirection( const Coord& org, const Coord& coord, const double& norm);
			/*!
			*  \brief normalized first direction, defined new node coord
			*
			*/
			Coord normFirstDirection( const Coord& org, const Coord& coord, const double& norm);
			/*!
			*  \brief get node id of origin
			*
			*  \return id: node id for origin
			*/
			const Id& getOriginId() const {return m_origin;}
			bool hasOrigin() const {return m_hasorigin;};
			/*!
			*  \brief get node id of first direction
			*
			*  \return id: node id of first direction
			*/
			const Id& getFirstDirectionId() const {return m_firstd;}
			/*!
			*  \brief get axis of the first direction
			*
			*  \return id: axis of the first direction
			*/
			AxisName getFirstDirection() const {return m_firstdirection;}
			/*!
			*  \brief get node id for plane definition
			*
			*  \return id: node id for plane definition
			*/
			const Id& getPlaneId() const {return m_planedef;}
			/*!
			*  \brief get plane description
			*
			*  \return id: plane description
			*/
			AxisName getSecondDirection() const {return m_plane;}
			/*!
			*  \brief get matrix of orientation of the frame
			*
			*  \param org: coord of origin
			*  \param cfirst: coord of point along first direction
			*  \param cplane: coord of point on plane
			*  \param firstdirection: description of the first direction
			*  \param SecondDirection: description of the plane
			*  \param orient: array of 9 double, define vectors of orientation in row-major format
			*/
		static void getMatOrientation( const Coord& org, const Coord& cfirst, const Coord& cplane,
				AxisName firstdirection,
				AxisName SecondDirection,
				Eigen::Matrix3d& orient);
			/*!
			*  \brief get quaternion of orientation of the frame
			*
			*  \param org: coord of origin
			*  \param first: coord of point along first direction
			*  \param plane: coord of point on plane
			*  \param firstdirection: description of the first direction
			*  \param SecondDirection: description of the plane
			*  \param quat: quaternion to represent frame orientation
			*/
			static void getQuatOrientation( const Coord& org, const Coord& cfirst, const Coord& cplane,
				AxisName firstdirection,
				AxisName SecondDirection,
				Eigen::Quaternion<double>& quat);

			bool isCompletelyDefined() const;
			bool hasOnlyOrigin() const;
			bool isNormalizedFirstDirection() const {return m_normalizedFirstdirection;};
			bool isNormalizedSecondDirection() const {return m_normalizedSeconddirection;};
			double getNormFirstDirection() const {return m_normFirstdirection;};
			double getNormSecondDirection() const {return m_normSeconddirection;};

			void serializeXml(tinyxml2::XMLElement* element) const; 


			// ------------- interface --------------
			HBM_EXPORT void convId( std::map<Id,Id>& map_id);



		private :
			Id m_origin; /*!< node Id for origin*/
			bool m_hasorigin;
			Id m_firstd; /*!< node Id for first axis*/
			bool m_hasfirstd;
			Id m_planedef;  /*!< node Id for plane*/
			bool m_hasplanedef;
			AxisName m_firstdirection; /*!< first axis description*/
			bool m_hasfirstdirection;
			AxisName m_plane;  /*!< second axis to constitue plane*/
			bool m_hasplane;

			bool m_normalizedFirstdirection, m_normalizedSeconddirection;
			double m_normFirstdirection, m_normSeconddirection;

			void parseXml(tinyxml2::XMLElement* element);

			//Frame();

		};


		class Frames : public MeshComponentContainer< Frame> {

		public:
			Frames(): MeshComponentContainer< Frame>( "FRAMES")  {};
		};

	}
}

#endif