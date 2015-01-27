#include "Part.h"

#include "IReader.h"
#include "FEModel.h"

using namespace std;


namespace piper { 
	namespace hbm {


		void Part::print() const {
			cout << "Part ";
			MeshComponentIdName< Elements>::print();
			cout << "(" << m_name << ")" << " composed of :" <<endl;
			m_def.printInfo();
		}

		void Part::convId( std::map<Id,Id>& map_id) {
			m_def.convId( map_id);
		}


		void Part::read(IReader * reader, FEModel* mesh) {
			//reader->read(this);
			//if (mesh->isValidPartId( m_id))
			//	mesh->set( *this);
			//else
			//	mesh->setPartName( m_id, m_name);
		}

		void Part::set(FEModel* mesh) {
			mesh->set( *this);
		}

	}
}
