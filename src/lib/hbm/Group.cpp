#include "Group.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {





		//void Group::addInGroup( const Id& id) {
		//	m_def.push_back( id);
		//}


		//std::vector<Id>* Group::getSet() {
		//	return MeshComponent<VId>::getDef();
		//};

		//const VId* Group::getSet() const {
		//	return MeshComponent<VId>::getDef();
		//};

		//void Group::setSet( const std::vector<Id> def) {
		//	MeshComponent<VId>::setDef( def);
		//};


		//void Group::print() const {
		//	cout << "GroupNode ";
		//	MeshComponent< vector<Id>>::print( );
		//}


		void GroupElements3D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements3D::set(FEModel* mesh) {
			mesh->set( this);
		}

		void GroupElements3D::print() const {
			cout << "GroupElements2D ";
			MeshComponent< vector<Id>>::print( );
		}

		void GroupElements2D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements2D::set(FEModel* mesh) {
			mesh->set( this);
		}

		void GroupElements2D::print() const {
			cout << "GroupElements2D ";
			MeshComponent< vector<Id>>::print( );
		}

		void GroupElements1D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements1D::set(FEModel* mesh) {
			mesh->set( this);
		}

		void GroupElements1D::print() const {
			cout << "GroupElements2D ";
			MeshComponent< vector<Id>>::print( );
		}


		void GroupNode::set(FEModel* mesh) {
			mesh->set( this);
		}

		void GroupNode::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		void GroupNode::print() const {
			cout << "GroupNode ";
			MeshComponent< vector<Id>>::print( );
		}

	}
}
