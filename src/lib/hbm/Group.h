#ifndef GROUP_H
#define GROUP_H


#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"

#include <vector>
#include <string>

namespace piper {
	namespace hbm {

		typedef std::vector<Id> VId;
		class FEModel;
		class IReader;
		class Node;
		class Element1D;
		class Element2D;
		class Element3D;


		template<typename T>
		class Group: public MeshComponentIdName<VId> {
		public:

			// ------------- Utilities -------------
			std::vector<Id>* getContent() {
				return MeshComponent<VId>::getDef();
			}
			const std::vector<Id>* getContent() const {
				return MeshComponent<VId>::getDef();
			}
			void setContent( const std::vector<Id> def) {
				MeshComponent<VId>::setDef( def);
			}
			void addInGroup( const Id& id) {
				m_def.push_back( id);
			}
		};

		class GroupId {};

		class GroupNode: public Group<Node>, public IdGenerator<GroupId> {
		public:
			GroupNode() {}
			// ------------- interface --------------
			virtual void print() const;
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};

		class GroupElements1D: public Group<Element1D>, public IdGenerator<GroupId> {
		public:
			GroupElements1D() {}
			// ------------- interface --------------
			virtual void print() const;
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		class GroupElements2D: public Group<Element2D>, public IdGenerator<GroupId> {
		public:
			GroupElements2D() {}
			// ------------- interface --------------
			virtual void print() const;
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		
		class GroupElements3D: public Group<Element3D>, public IdGenerator<GroupId> {
		public:
			GroupElements3D() {}
			// ------------- interface --------------
			virtual void print() const;
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		class GroupGroups: public MeshComponentIdName<VId> , public IdGenerator<GroupId> {
		public:
			GroupGroups() {}
			// ------------- Utilities -------------
			std::vector<Id>* getContent() {
				return MeshComponent<VId>::getDef();
			}
			const std::vector<Id>* getContent() const {
				return MeshComponent<VId>::getDef();
			}
			void setContent( const std::vector<Id> def) {
				MeshComponent<VId>::setDef( def);
			}
			void addInGroup( const Id& id) {
				m_def.push_back( id);
			}
			// ------------- interface --------------
			virtual void print() const;
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh); //TO REMOVE when universal parser is available
		};



		class ContGroupNodes: public MeshComponentContainer<GroupNode> {
		public:
			ContGroupNodes(): MeshComponentContainer< GroupNode>( "GroupesNodes")  {}
		};


		class ContGroupElements1D : public MeshComponentContainer< GroupElements1D> {

		public:
			ContGroupElements1D(): MeshComponentContainer< GroupElements1D>( "GroupElements1D")  {};
		};

		class ContGroupElements2D : public MeshComponentContainer< GroupElements2D> {

		public:
			ContGroupElements2D(): MeshComponentContainer< GroupElements2D>( "GroupElements2D")  {};
		};

		class ContGroupElements3D : public MeshComponentContainer< GroupElements3D> {

		public:
			ContGroupElements3D(): MeshComponentContainer< GroupElements3D>( "GroupElements3D")  {};
		};


		class ContGroupGroups : public MeshComponentContainer< GroupGroups> {

		public:
			ContGroupGroups(): MeshComponentContainer< GroupGroups>( "GroupGroups")  {};
		};
	}
}
#endif //GROUP_H
