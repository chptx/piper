#ifndef PIPER_HBM_JOINT_H
#define PIPER_HBM_JOINT_H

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
#include <array>

#include "IMeshComponent.h"
#include "IdGenerator.h"
#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"


namespace piper {
namespace hbm {

HBM_EXPORT enum class JointType {NOTYPE=0, SPHERICAL, REVOLUTE, SIZE }; // SIZE must be the last element
static const std::array<std::string,3> JointType_str={{"NOTYPE","SPHERICAL", "REVOLUTE"}};

/**
* @brief A Joint defined in a FE model.
*
* Container for a joint defined by a vector of nodes that defines its DOF.
*
* - JOINT_SPHERICAL: one node to define its center
* - JOINT_REVOLUTE: two nodes to define its axis
*
* @author Erwan Jolivet @date 2015
*/
class FEJoint : public MeshComponentIdName< Id>, public IdGenerator<FEJoint> {
public :

    FEJoint( ) {};
	explicit FEJoint( JointType type): m_type( type) {};
    explicit FEJoint( const Id id): MeshComponentIdName< Id>( id) {};

    /// set joint type
    void setType( const std::string& type);

    HBM_EXPORT JointType getJointType( ) const;

    /// add a new node id for joint definition
    //void addNodeDef( const Id nid );
	void setJointFrameId( const Id& id);
	Id getJointrameId() const { return get();};

    void add(FEModel* mesh);

protected:
    JointType m_type;
};


class FEJoint_Revolute: public FEJoint {
public:
	FEJoint_Revolute( ): FEJoint(JointType::REVOLUTE) {};
};

class FEJoint_Spherical: public FEJoint {
public:
	FEJoint_Spherical( ): FEJoint(JointType::SPHERICAL) {};
};

class FEJoints : public MeshComponentContainer< FEJoint> {

public:
    FEJoints(): MeshComponentContainer< FEJoint>( "FEJOINTS")  {};
};
}
}

#endif

