#ifndef PIPER_HBM_JOINT_H
#define PIPER_HBM_JOINT_H



#include "IMeshComponent.h"
#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"


namespace piper {
	namespace hbm {

		/**
		* @brief A Joint.
		*
		* Container for a joint defined by a vector of nodes that defines its DOF 
		*
		* @author Erwan Jolivet @date 2015
		*/
		class Joint : public MeshComponentIdName< VId>, public IdGenerator<Joint> {
		public :
			enum JointType {JOINT_NOTYPE=-1, JOINT_SPHERICAL, JOINT_REVOLUTE };

			/*!
			*  \brief Constructor
			*
			*  Constructor of Joint
			*
			*/
			Joint( ) {};
			Joint( const Id id): MeshComponentIdName< VId>( id) {};
			/*!
			*  \brief set joint type
			*
			*  \param id:  node id for origin
			*
			*/
			void setType( const std::string& type);
			/*!
			*  \brief set joint type
			*
			*  \param id:  node id for origin
			*
			*/
			JointType getJointType( ) const;
			/*!
			*  \brief set a new node id for joint definition
			*
			*  \param nid:  node id 
			*
			*/
			void addNodeDef( const Id nid );

			void add(FEModel* mesh);


		private:
			JointType m_type;
		};

		class Joints : public MeshComponentContainer< Joint> {

		public:
			Joints(): MeshComponentContainer< Joint>( "JOINTS")  {};
		};
	}
}

#endif

