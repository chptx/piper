#ifndef IREADER_H
#define IREADER_H


#include "Helper.h"
//#include "Mesh.h"
#include "Factory.h"



namespace piper {
	namespace hbm {
		class FEModel;
		class Node;

		class Element3D;
		class Element2D;
		class Element1D;

		class GroupNode;
		class GroupElements3D;
		class GroupElements2D;
		class GroupElements1D;



		class IReader {
		public:



			IReader( ) {};
			virtual ~IReader() {};
			virtual void readMesh(FEModel* mesh, FileParts file, bool whole)=0;


			//TODO: how doing such thing..interface with template methode that can not be virtual!!!
			// may be should not make a vistor and and add a template related to the reader
			//template<class T>
			//void read(T* component) {};



			virtual void read( FEModel* mesh)=0;
			virtual void read( GroupNode* group)=0;
			virtual void read( Node* node)=0;
			virtual void read( Element3D* element)=0;
			virtual void read( Element2D* element)=0;
			virtual void read( Element1D* element)=0;
			virtual void read( GroupElements3D* gelem3D)=0;
			virtual void read( GroupElements2D* gelem2D)=0;
			virtual void read( GroupElements1D* gelem1D)=0;

		protected:
			FileParts m_file;

		};

	}
}



#endif