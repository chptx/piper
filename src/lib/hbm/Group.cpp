#include "Group.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {


		void GroupElements3D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements3D::set(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupElements3D::print() const {
		//	cout << "GroupElements2D ";
		//	MeshComponent< VId>::print( );
		//}

		void GroupElements2D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements2D::set(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupElements2D::print() const {
		//	cout << "GroupElements2D ";
		//	MeshComponent< VId>::print( );
		//}

		void GroupElements1D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}


		void GroupElements1D::set(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupElements1D::print() const {
		//	cout << "GroupElements2D ";
		//	MeshComponent<VId>::print( );
		//}

		void GroupGroups::read(IReader* reader, FEModel* mesh) {

		}


		void GroupGroups::set(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupGroups::print() const {
		//	cout << "GroupGroups ";
		//	MeshComponent< VId>::print( );
		//}


		void GroupNode::set(FEModel* mesh) {
			mesh->set( this);
		}

		void GroupNode::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			this->set( mesh);
		}

		//void GroupNode::print() const {
		//	cout << "GroupNode ";
		//	MeshComponent<VId>::print( );
		//}

	}
}
