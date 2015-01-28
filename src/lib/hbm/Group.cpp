#include "Group.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {


		void pGroup::addInGroup( Element* pelem) {
			m_def.push_back( pelem);
		}
		void pGroup::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void pGroup::set(FEModel* mesh) {
			mesh->set( *this);
		}



		void Group::addInGroup( const Id& id) {
			m_def.push_back( id);
		}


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

		void GroupElements3D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements3D::set(FEModel* mesh) {
			mesh->set( *this);
		}

		void GroupElements2D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements2D::set(FEModel* mesh) {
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
