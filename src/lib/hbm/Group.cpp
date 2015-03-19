#include "Group.h"

#include "IReader.h"
#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {


		void GroupElements3D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}


		void GroupElements3D::add(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupElements3D::print() const {
		//	cout << "GroupElements2D ";
		//	MeshComponent< VId>::print( );
		//}

		void GroupElements2D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}


		void GroupElements2D::add(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupElements2D::print() const {
		//	cout << "GroupElements2D ";
		//	MeshComponent< VId>::print( );
		//}

		void GroupElements1D::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}


		void GroupElements1D::add(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupElements1D::print() const {
		//	cout << "GroupElements2D ";
		//	MeshComponent<VId>::print( );
		//}

		void GroupGroups::read(IReader* reader, FEModel* mesh) {

		}


		void GroupGroups::add(FEModel* mesh) {
			mesh->set( this);
		}

		//void GroupGroups::print() const {
		//	cout << "GroupGroups ";
		//	MeshComponent< VId>::print( );
		//}


		void GroupNode::add(FEModel* mesh) {
			mesh->set( this);
		}

		void GroupNode::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}

		//void GroupNode::print() const {
		//	cout << "GroupNode ";
		//	MeshComponent<VId>::print( );
		//}

	}
}
