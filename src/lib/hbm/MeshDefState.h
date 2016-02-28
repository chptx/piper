#ifndef MESHDEFSTATE__H
#define MESHDEFSTATE__H
#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "Node.h"
#include "MeshComponent.h"

#include <vector>

namespace piper {
	namespace hbm {

	// **********************************************************
	// MESHDEF STATE
	// **********************************************************
	/*typedef unsigned int Id;*/
	//typedef std::set<Id> SId;
	HBM_EXPORT enum MeshDefType {INDEX, NID};

	class FEModel;

	class MeshDefState {
	public:
        MeshDefState(const MeshDefType meshdfetype): m_meshdeftype(meshdfetype) {}
        MeshDefType getMeshDefState() {return m_meshdeftype;}
		virtual ~MeshDefState() {};
		// ------------- Utilities: Nodes -------------
		//virtual void printNodes(const FEModel* mesh) const =0;
		virtual VId getListNid(const FEModel* mesh)=0;
		virtual void setNode(FEModel* mesh, std::vector<Node*>& vnode)=0;
		virtual void delNode(FEModel* mesh, const std::vector<Id>& vnid)=0;
		virtual void updateMeshDef(FEModel* mesh)=0;
        virtual bool resetActiveTo(FEModel* mesh, std::string const& stringID) = 0;
        virtual bool setActive(FEModel* mesh, std::string const& stringID) = 0;


	protected:
		MeshDefType m_meshdeftype;
	};

    /** Identification of nodes by id (piper id)
     */
	class MeshDefNID : public MeshDefState {
	public:
        MeshDefNID(): MeshDefState(MeshDefType::NID) {}

		//void printNodes(const FEModel* mesh) const;
		VId getListNid(const FEModel* mesh);
		void setNode(FEModel* mesh, std::vector<Node*>& vnode);
		void delNode(FEModel* mesh, const std::vector<Id>& vnid);
		void updateMeshDef(FEModel* mesh);
        bool resetActiveTo(FEModel* mesh, std::string const& stringID);
        bool setActive(FEModel* mesh, std::string const& stringID);

	};

    /** Identification of nodes by index (used to save in VTK format)
     */
	class MeshDefINDEX : public MeshDefState {
	public:
        MeshDefINDEX(): MeshDefState(MeshDefType::INDEX) {}

		//void printNodes(const FEModel* mesh) const;
		VId getListNid(const FEModel* mesh);
		void setNode(FEModel* mesh, std::vector<Node*>& vnode);
		void delNode(FEModel* mesh, const std::vector<Id>& vnid);
		void updateMeshDef(FEModel* mesh);
        bool resetActiveTo(FEModel* mesh, std::string const& stringID);
        bool setActive(FEModel* mesh, std::string const& stringID);
	};

	}
}
#endif
