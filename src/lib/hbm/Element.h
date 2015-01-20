#ifndef ELEMENT_H
#define ELEMENT_H

#include "MeshComponent.h"
#include "MeshComponentContainer.h"
//#include "Tmpl_Enum.h"

#include <string>
#include <assert.h>


namespace piper {
	namespace hbm {
		class FEmodel;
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


		enum ElementType{ELT_HEXA, ELT_TETRA, ELT_PENTA, ELT_PYRA, ELT_QUAD, ELT_QUAD_THICK, ELT_TRI, ELT_TRI_THICK, ELT_UNDEFINED};


		//class ElementType: public Tmpl_Enum<ElementTypeDef, ElementType>  {
		//private:
		//	explicit ElementType(const ElementTypeDef& elementtypedef): Tmpl_Enum<ElementTypeDef, ElementType> (elementtypedef) { }
		//public:
		//	static const ElementType ELT_HEXA;
		//	static const ElementType ELT_TETRA;
		//	static const ElementType ELT_PENTA;
		//	static const ElementType ELT_PYRA;
		//	static const ElementType ELT_QUAD;
		//	static const ElementType ELT_QUAD_THICK;
		//	static const ElementType ELT_TRI;
		//	static const ElementType ELT_TRI_THICK;
		//	static const ElementType ELT_UNDEFINED;
		//	//static const ElementType ELT_BAR;
		//};

		ElementType getSolidTypeFromN( int n);
		ElementType getShellTypeFromN( int n);
		ElementType getShellThickTypeFromN( int n);

		typedef std::vector< Id > ElemDef;
		class Element : public MeshComponent< ElemDef>  {
		public:
			Element(): m_type(ElementType::ELT_UNDEFINED), MeshComponent< ElemDef>() {};
			Element(const ElementType type, const Id eid): m_type(type), MeshComponent< ElemDef>( eid)  {};
			Element(const ElementType type, const Id eid, const ElemDef elemdef): m_type(type), MeshComponent< ElemDef>( eid)  {
				setElement( elemdef);
			}
			// ------------- interface --------------
			virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id);
			//virtual void read(IReader * reader, Mesh* mesh); 
			virtual void set(FEmodel* mesh);
			// ------------- utilities --------------
			ElemDef* getElement();
			const ElemDef* getElement() const;
			void setElement( const ElemDef def);


			Id getPid() const {return m_pid;};
			void setPid(const Id pid) {m_pid=pid;};
			ElementType getType() const {return m_type;};
			virtual void setType(const ElementType type) {m_type=type;};
		protected:
			ElementType m_type;
			Id m_pid;



		};


		class ElementSolid: public Element {
		public:
			ElementSolid(): Element() {};
			ElementSolid(const Id eid, const ElemDef elemdef): Element(getSolidTypeFromN( elemdef.size()), eid, elemdef) {};
			virtual void read(IReader * reader, FEmodel* mesh);
			//virtual void set(Mesh* mesh);
			virtual void setType(const ElementType type) {m_type=type;};
		};

		class ElementShell: public Element {
		public:
			ElementShell(): Element() {};
			ElementShell(const Id eid, const ElemDef elemdef): Element(getShellTypeFromN( elemdef.size()), eid, elemdef) {};
			virtual void read(IReader * reader, FEmodel* mesh);
			//virtual void set(Mesh* mesh);
		};

		class ElementShellThick: public ElementShell {
		public:
			ElementShellThick(): ElementShell() {};
			ElementShellThick(const Id eid, const ElemDef elemdef): ElementShell( eid, elemdef) {};
			virtual void read(IReader * reader, FEmodel* mesh);
			//virtual void set(Mesh* mesh);
		};




		typedef std::vector< double > Thick;
		class ThickPropertie : public MeshComponent< Thick>  {
		public:
			ThickPropertie(): MeshComponent< Thick>() {};
			ThickPropertie( const Id eid): MeshComponent< Thick>( eid)  {};
			// ------------- interface --------------
			virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id) {};
			virtual void read(IReader * reader, FEmodel* mesh);
			virtual void set(FEmodel* mesh);
			// ------------- utilities --------------
			Thick* getThick();
			const Thick* getThick() const;
			void setThick( const Thick thick);
		};




		class Elements : public MeshComponentContainer< Element> {

		public:
			Elements(): MeshComponentContainer< Element>( "ELEMENTS")  {};
		};


		class ThickProperties : public MeshComponentContainer< ThickPropertie> {

		public:
			ThickProperties(): MeshComponentContainer< ThickPropertie>( "THICK_ELTS")  {};
		};



	}
}

#endif
