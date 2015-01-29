#include "Group.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {

		std::vector<Id>* Group::getSet() {
			return MeshComponent<VId>::getDef();
		};

		const VId* Group::getSet() const {
			return MeshComponent<VId>::getDef();
		};

		void Group::setSet( const std::vector<Id> def) {
			MeshComponent<VId>::setDef( def);
		};


		void Group::print() const {
			cout << "GroupNode ";
			MeshComponent< vector<Id>>::print( );
		}

		void Group::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
		}

		void Group::set(FEModel* mesh) {
			mesh->set( *this);
		}


		void GroupNode::set(FEModel* mesh) {
			mesh->set( *this);
		}

		void GroupNode::read(IReader* reader, FEModel* mesh) {
			Group::read( reader, mesh);
			this->set( mesh);
		}

		void GroupPart::set(FEModel* mesh) {
			mesh->set( *this);
		}

		void GroupPart::read(IReader* reader, FEModel* mesh) {
			Group::read( reader, mesh);
			this->set( mesh);
		}

		void GroupSegment::set(FEModel* mesh) {
			mesh->set( *this);
		}

		void GroupSegment::read(IReader* reader, FEModel* mesh) {
			Group::read( reader, mesh);
			this->set( mesh);
		}


	}
}
