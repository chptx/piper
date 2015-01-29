#ifndef PART_H
#define PART_H

#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"
#include "Element.h"

#include <string>

namespace piper {
	namespace hbm {

        class FEModel;
		class PartNameType : public stringTypeDef {
		public:
			PartNameType() {};
			PartNameType(const std::string &strname) : stringTypeDef(strname) {};
		};


		class Part : public MeshComponentIdName< Elements>  {
		public:
			Part(): MeshComponentIdName< Elements>( ) {};
			Part( const Id pid):  MeshComponentIdName< Elements>( pid, "Undefined") {};
			// ------------- interface --------------
			virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id);
            virtual void read(IReader * reader, FEModel* mesh);
            virtual void set(FEModel* mesh);
			// ------------- utilities --------------
			//PartNameType getPartType() const {return m_type;};
			//void setPartType( const PartNameType& name) {m_type=name;};
			Elements* getElements() {return MeshComponent<Elements>::getDef();};
			const Elements* getElements() const {return MeshComponent<Elements>::getDef();};
			void setElements( const Elements def) {MeshComponent<Elements>::setDef( def);};

		private:
			//PartNameType m_type;
		};


		class Parts : public MeshComponentContainer< Part> {

		public:
			Parts(): MeshComponentContainer< Part>( "PART")  {};
		};


	}
}
#endif
