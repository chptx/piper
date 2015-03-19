#ifndef ELEMENT_H
#define ELEMENT_H

#include "MeshComponent.h"
#include "MeshComponentContainer.h"
//#include "Tmpl_Enum.h"

#include <string>
#include <assert.h>


namespace piper {
	namespace hbm {
        class FEModel;
		class Reader;

		// **********************************************************
		// Element
		// **********************************************************
		enum ElementDim {SOLID, SHELL, BAR, UNDEFINED};
		class ElementTypeDef {
		public:
			ElementTypeDef() {}
			ElementTypeDef(const std::string &strname, ElementDim dim, bool hasthickness, const int nb, const int code):
				m_type(strname), m_dim(dim), m_hasthickness(hasthickness), m_nb(nb), m_code(code){};
			std::string getType() const {return m_type;};
			int getNb() const {return m_nb;};
			int getTypeCode() const {return m_code;};
			//bool isBar() const;
			bool isShellThick() const;
			bool operator== (const std::string &other) const {
				return (m_type == other) ;
			}
			bool operator!= (const std::string &other) {
				return !(*this == other);
			}
			bool operator== (const ElementTypeDef &other) const {
				return (m_type == other.getType()) ;
			}
			bool operator!= (const ElementTypeDef &other) {
				return !(*this == other);
			}
			bool operator< (const ElementTypeDef &other) const {
				return (m_type < other.getType()) ;
			}
			bool operator> (const ElementTypeDef &other) const {
				return !(m_type < other.getType()) ;
			}
		protected:

		private:
			std::string m_type; // name of element type
			ElementDim m_dim;
			bool m_hasthickness;
			int m_nb; // number of node 
			int m_code; //integer to code element type
		};


        enum class ElementType {ELT_HEXA, ELT_TETRA, ELT_PENTA, ELT_PYRA, ELT_QUAD, ELT_QUAD_THICK, ELT_TRI, ELT_TRI_THICK, ELT_BAR, ELT_UNDEFINED};


		//ElementType getShellThickTypeFromN( const int& n);

		typedef std::vector< Id > ElemDef;
		class Element : public MeshComponent< ElemDef>  {
		public:
			Element(): m_type(ElementType::ELT_UNDEFINED), MeshComponent< ElemDef>() {};
			Element(const Id& eid): m_type(ElementType::ELT_UNDEFINED), MeshComponent< ElemDef>( eid) {};
			Element(const ElementType& type, const Id& eid): m_type(type), MeshComponent< ElemDef>( eid)  {};
			Element(const ElementType& type, const Id& eid, const ElemDef& elemdef): m_type(type), MeshComponent< ElemDef>( eid)  {
				set( elemdef);
			}
			// ------------- interface --------------
			//virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id);

			// ------------- utilities --------------
			//ElemDef& getElement();
			//const ElemDef& getElement() const;
			//void set( const ElemDef def);
			const ElementType& getType() const {return m_type;};
			virtual void setType(const ElementType& type) {m_type=type;};
			 
			
		protected:
			ElementType m_type;
			//Id m_pid;



		};


		class Element3D: public Element, public IdGenerator<Element3D> {
		public:
			Element3D(): Element() {};
			Element3D(const Id& eid): Element( eid) {};
			Element3D(const Id& eid, const ElemDef& elemdef): Element(Element3D::getTypeFromN( elemdef.size()), eid, elemdef) {};
            virtual void read(IReader * reader, FEModel* mesh);
			virtual void add(FEModel* mesh);
			virtual void setType(const ElementType& type) {m_type=type;};

			static ElementType getTypeFromN( const int& n);

		};

		class Element2D: public Element, public IdGenerator<Element2D> {
		public:
			Element2D(): Element() {};
			Element2D(const Id& eid): Element( eid) {};
			Element2D(const Id& eid, const ElemDef& elemdef): Element(Element2D::getTypeFromN( elemdef.size()), eid, elemdef) {};
            virtual void read(IReader * reader, FEModel* mesh);
			virtual void add(FEModel* mesh);

			static ElementType getTypeFromN( const int& n);
		};

		class Element1D: public Element, public IdGenerator<Element1D> {
		public:
			Element1D(): Element() {};
			Element1D(const Id& eid): Element( eid) {};
			Element1D(const Id& eid, const ElemDef& elemdef): Element(Element1D::getTypeFromN( elemdef.size()), eid, elemdef) {};
			virtual void read(IReader * reader, FEModel* mesh);
			virtual void add(FEModel* mesh);

			static ElementType getTypeFromN( const int& n);

		};






		class Elements3D : public MeshComponentContainer< Element3D> {

		public:
			Elements3D(): MeshComponentContainer< Element3D>( "ELEMENTS3D")  {};
		};

		class Elements2D : public MeshComponentContainer< Element2D> {

		public:
			Elements2D(): MeshComponentContainer< Element2D>( "ELEMENTS2D")  {};
		};

		class Elements1D : public MeshComponentContainer< Element1D> {

		public:
			Elements1D(): MeshComponentContainer< Element1D>( "ELEMENTS1D")  {};
		};



	}
}

#endif
