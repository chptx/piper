#ifndef MESHDEFSTATE__H
#define MESHDEFSTATE__H

#include "Node.h"

#include <vector>

namespace piper {
	namespace hbm {

	// **********************************************************
	// MESHDEF STATE
	// **********************************************************
	typedef unsigned int Id;
	enum MeshDefType {INDEX, NID};

	class FEmodel;

	class MeshDefState {
	public:
		MeshDefState(const MeshDefType meshdfetype): m_meshdeftype(meshdfetype) {};
		MeshDefType getMeshDefState() {return m_meshdeftype;};
		virtual ~MeshDefState() {};
		// ------------- Utilities: Nodes -------------
		virtual void printNodes(const FEmodel* mesh) const =0;
		virtual std::vector<Id> getListNid(const FEmodel* mesh)=0;
		virtual void setNode(FEmodel* mesh, const std::vector<Node>& vnode)=0;
		virtual void delNode(FEmodel* mesh, const std::vector<Id>& vnid)=0;
		virtual void updateMeshDef(FEmodel* mesh)=0;



	protected:
		MeshDefType m_meshdeftype;
	};

	class MeshDefNID : public MeshDefState {
	public:
		MeshDefNID(): MeshDefState(MeshDefType::NID) {};

		void printNodes(const FEmodel* mesh) const;
		std::vector<Id> getListNid(const FEmodel* mesh);
		void setNode(FEmodel* mesh, const std::vector<Node>& vnode);
		void delNode(FEmodel* mesh, const std::vector<Id>& vnid);
		void updateMeshDef(FEmodel* mesh);
	};

	class MeshDefINDEX : public MeshDefState {
	public:
		MeshDefINDEX(): MeshDefState(MeshDefType::INDEX) {};

		void printNodes(const FEmodel* mesh) const;
		std::vector<Id> getListNid(const FEmodel* mesh);
		void setNode(FEmodel* mesh, const std::vector<Node>& vnode);
		void delNode(FEmodel* mesh, const std::vector<Id>& vnid);
		void updateMeshDef(FEmodel* mesh);

	};

	}
}
#endif