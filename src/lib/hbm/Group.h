#ifndef GROUP_H
#define GROUP_H


#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"

#include <vector>
#include <string>

namespace piper {
	namespace hbm {
		typedef std::vector<Id> VId;
		class FEmodel;
		class IReader;

		class Group: public MeshComponentIdName<VId> {
		public:
			// ------------- interface --------------
			virtual void print() const;
			virtual void read(IReader * reader, FEmodel* mesh);
			virtual void set(FEmodel* mesh);
			// ------------- Utilities -------------
			std::vector<Id>* getSet();
			const std::vector<Id>* getSet() const;
			void setSet( const std::vector<Id> def);
		};

		class GroupNode: public Group {
		public:
			GroupNode() {}
			// ------------- interface --------------
			virtual void set(FEmodel* mesh);
			virtual void read(IReader * reader, FEmodel* mesh);
		};

		class GroupPart: public Group {
		public:
			GroupPart() {}
			// ------------- interface --------------
			virtual void set(FEmodel* mesh);
			virtual void read(IReader * reader, FEmodel* mesh);
		};

		class GroupSegment: public Group {
		public:
			GroupSegment() {}
			// ------------- interface --------------
			virtual void set(FEmodel* mesh);
			virtual void read(IReader * reader, FEmodel* mesh);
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
