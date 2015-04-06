#ifndef PIPER_HBM_JOINT_H
#define PIPER_HBM_JOINT_H



#include "IMeshComponent.h"
#include "IdGenerator.h"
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


			Joint( ) {};
			Joint( const Id id): MeshComponentIdName< VId>( id) {};

            /// set joint type
			void setType( const std::string& type);

			JointType getJointType( ) const;

            /// add a new node id for joint definition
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

