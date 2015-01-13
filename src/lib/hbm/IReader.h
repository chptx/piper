#ifndef IREADER_H
#define IREADER_H


#include "Helper.h"
//#include "Mesh.h"
#include "Factory.h"



namespace piper {
	namespace hbm {
		class FEmodel;
		class Node;
		class Part;
		class ElementSolid;
		class ElementShell;
		class ElementShellThick;
		class ThickPropertie;
		class Group;

		class IReader {
		public:



			IReader( ) {};
			virtual ~IReader() {};
			virtual void readMesh(FEmodel* mesh, FileParts file, bool whole)=0;


			//TODO: how doing such thing..interface with template methode that can not be virtual!!!
			// may be should not make a vistor and and add a template related to the reader
			//template<class T>
			//void read(T* component) {};



			virtual void read( FEmodel* mesh)=0;
			virtual void read( Group* group)=0;
			virtual void read( Node* node)=0;
			virtual void read( ElementSolid* element)=0;
			virtual void read( ElementShell* element)=0;
			virtual void read( ElementShellThick* element)=0;
			virtual void read( Part* part)=0;
			virtual void read( ThickPropertie* propthick)=0;


		protected:
			FileParts m_file;

		};

	}
}



#endif