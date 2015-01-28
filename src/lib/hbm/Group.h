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
		class Element;
		typedef std::vector<Element*> vpElem;



		class pGroup: public MeshComponentIdName<vpElem> {
		public:
			// ------------- interface --------------
			virtual void print() const {};
			virtual void read(IReader * reader, FEModel* mesh);
			virtual void set(FEModel* mesh);
			// ------------- Utilities -------------
			void addInGroup( Element* pelem);
		};

		class ContpGroup : public MeshComponentContainer< pGroup> {

		public:
			ContpGroup(): MeshComponentContainer< pGroup>( "pGroup")  {};
		};




		class Group: public MeshComponentIdName<VId> {
		public:
			// ------------- interface --------------
			virtual void print() const;
			virtual void read(IReader * reader, FEModel* mesh);
			virtual void set(FEModel* mesh);
			// ------------- Utilities -------------
			std::vector<Id>* getSet();
			const std::vector<Id>* getSet() const;
			void setSet( const std::vector<Id> def);
			void addInGroup( const Id& id);
		};


		class GroupElements2D: public Group {
		public:
			GroupElements2D() {}
			// ------------- interface --------------
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};

		class GroupElements3D: public Group {
		public:
			GroupElements3D() {}
			// ------------- interface --------------
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};

		class ContGroupElements3D : public MeshComponentContainer< GroupElements3D> {

		public:
			ContGroupElements3D(): MeshComponentContainer< GroupElements3D>( "GroupElements3D")  {};
		};

		class ContGroupElements2D : public MeshComponentContainer< GroupElements2D> {

		public:
			ContGroupElements2D(): MeshComponentContainer< GroupElements2D>( "GroupElements3D")  {};
		};


		class GroupNode: public Group {
		public:
			GroupNode() {}
			// ------------- interface --------------
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};

		class GroupPart: public Group {
		public:
			GroupPart() {}
			// ------------- interface --------------
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};

		class GroupSegment: public Group {
		public:
			GroupSegment() {}
			// ------------- interface --------------
			virtual void set(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		class GroupNodes: public MeshComponentContainer<GroupNode> {
		public:
			GroupNodes(): MeshComponentContainer< GroupNode>( "GroupesNodes")  {}
		};

		class GroupParts: public MeshComponentContainer<GroupPart> {
		public:
			GroupParts(): MeshComponentContainer< GroupPart>( "GroupesParts")  {}
		};

		class GroupSegments: public MeshComponentContainer<GroupSegment> {
		public:
			GroupSegments(): MeshComponentContainer< GroupSegment>( "GroupesSegments")  {}
		};
	}
}
#endif //GROUP_H
