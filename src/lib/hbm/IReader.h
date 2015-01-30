#ifndef IREADER_H
#define IREADER_H


#include "Helper.h"
//#include "Mesh.h"
#include "Factory.h"



namespace piper {
	namespace hbm {
		class FEModel;
		class Node;
		//class Part;
		class Element3D;
		class Element2D;
		class Element2DThick;
		class ThickPropertie;
		class Group;
		class pGroup;
		class GroupElements3D;
		class GroupElements2D;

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
			virtual void read( Group* group)=0;
			virtual void read( Node* node)=0;
			virtual void read( Element3D* element)=0;
			virtual void read( Element2D* element)=0;
			virtual void read( pGroup* pgelem)=0;
			virtual void read( GroupElements3D* gelem3D)=0;
			virtual void read( GroupElements2D* gelem2D)=0;
			virtual void read( Element2DThick* element)=0;
			//virtual void read( Part* part)=0;
			virtual void read( ThickPropertie* propthick)=0;


		protected:
			FileParts m_file;

		};

	}
}



#endif