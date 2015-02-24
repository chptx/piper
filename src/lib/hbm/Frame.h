#ifndef PIPER_HBM_FRAME_H
#define PIPER_HBM_FRAME_H

#include <string>
#include <set>


#include "MeshComponent.h"
#include "MeshComponentContainer.h"
#include "MathHelper.h"
#include "Node.h"

namespace piper {
	namespace hbm {

		/**
		* @brief A Frame.
		*
		* Container for a frame defined by three nodes and store information to be able to generate orientation quaternion 
		*
		* @author Erwan Jolivet @date 2015
		*/
		class Frame : public MeshComponent< VId>, public IdGenerator<Frame> {
		public :

			enum AxisName {
				X, /*!< First direction defines local x axis */
				Y, /*!< First direction defines local y axis */
				Z  /*!< First direction defines local z axis */
			};
			enum Plane {/*!< plane possibilities when first direction is defined along local x axis */
				XY, XZ, YZ 
			};
			/*!
			*  \brief Constructor
			*
			*  Constructor of Frame
			*
			*/
			Frame( ) {};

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
			/*!
			*  \brief set node id to defined plane
			*
			*  \param id: node id to defined plane with origin and first direction node
			*  \param plane: definition of local plan
			*/
			void setPlane( const Id& id, Plane plane);
			/*!
			*  \brief get node id of origin
			*
			*  \return id: node id for origin
			*/
			const Id& getOriginId() const {return m_origin;}


			static Plane setPlaneTypefromStr(const std::string& planestr);


			// ------------- interface --------------
			void convId( std::map<Id,Id>& map_id);
			/*!< \todo: remove when dedicated reader will be removed*/
			void read(IReader* reader, FEModel* mesh) {};
			virtual void add(FEModel* mesh) {};



		private :
			Id m_origin; /*!< node Id for origin*/
			Id m_firstd; /*!< node Id for first axis*/
			Id m_planedef;  /*!< node Id for plane*/
			AxisName m_firstdirection; /*!< first axis description*/
			Plane m_plane;  /*!< plane description*/


		};


		class Frames : public MeshComponentContainer< Frame> {

		public:
			Frames(): MeshComponentContainer< Frame>( "FRAMES")  {};
		};

	}
}

#endif