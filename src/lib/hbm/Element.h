#ifndef ELEMENT_H
#define ELEMENT_H

#include "MeshComponentContainer.h"

#include <string>
#include <assert.h>


namespace piper {
	namespace hbm {
        class FEModel;
		class Reader;

		// **********************************************************
		// Element
		// **********************************************************

        HBM_EXPORT enum class ElementType {ELT_HEXA, ELT_TETRA, ELT_PENTA, ELT_PYRA, ELT_QUAD, ELT_QUAD_THICK, ELT_TRI, ELT_TRI_THICK, ELT_BAR, ELT_UNDEFINED};


		typedef std::vector< Id > ElemDef;
		template <typename T>
		class Element : public MeshComponent< ElemDef, T>  {
		public:
			Element(): m_type(ElementType::ELT_UNDEFINED), MeshComponent< ElemDef, T>() {};
			Element(const Id& eid): m_type(ElementType::ELT_UNDEFINED), MeshComponent< ElemDef, T>( eid) {};
			Element(const ElementType& type, const Id& eid): m_type(type), MeshComponent< ElemDef, T>( eid)  {};
			Element(const ElementType& type, const Id& eid, const ElemDef& elemdef);
			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id);

			// ------------- utilities --------------
			const ElementType& getType() const {return m_type;};
			virtual void setType(const ElementType& type) {m_type=type;};
			static void setOrderForType( ElementType type, const VId& vorder) ;
			void orderElement();

		protected:
			ElementType m_type;

		private:
			struct Order {
				Order(): hasOrder(false) {}
				bool hasOrder;
				std::vector< Id> order;
			};

			typedef std::map<ElementType, Order> ElmentOrderCont;
			static ElmentOrderCont m_order;
			static ElmentOrderCont createElmentOrder();
		};


<<<<<<< HEAD
		class HBM_EXPORT Element3D: public Element, public IdGenerator<Element3D> {
=======
		class Element3D: public Element<Element3D> {
>>>>>>> first shoot
		public:
			Element3D(): Element() {};
			Element3D(const Id& eid): Element( eid) {};
			Element3D(const Id& eid, const ElemDef& elemdef): Element(Element3D::getTypeFromN( elemdef.size()), eid, elemdef) {};
			virtual void add(FEModel* mesh);

			static ElementType getTypeFromN( const int& n);

			static std::vector<ElemDef> extractElement2DfromElement3Ddefinition( std::vector<ElemDef>& elem3d);
		};

		class HBM_EXPORT Element2D: public Element<Element2D> {
		public:
			Element2D(): Element() {};
			Element2D(const Id& eid): Element( eid) {};
			Element2D(const Id& eid, const ElemDef& elemdef): Element(Element2D::getTypeFromN( elemdef.size()), eid, elemdef) {};
			virtual void add(FEModel* mesh);

			static ElementType getTypeFromN( const int& n);
			static bool checkFreeEdge( std::vector<ElemDef>& elem2d);

		};

		class Element1D: public Element<Element1D> {
		public:
			Element1D(): Element() {};
			Element1D(const Id& eid): Element( eid) {};
			Element1D(const Id& eid, const ElemDef& elemdef): Element(Element1D::getTypeFromN( elemdef.size()), eid, elemdef) {};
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

		struct CompElem
		{
			bool operator() ( ElemDef e1,ElemDef e2) ;
			static bool compareElem( ElemDef e1,ElemDef e2);
		};

		struct TestElem
		{
			TestElem() {}
			explicit TestElem( ElemDef e): m_e(e) {}
			bool operator() ( ElemDef e2) ;
			bool operator() ( ElemDef e1, ElemDef e2) ;
			inline static bool testElem( ElemDef e1,ElemDef e2);
		private:
			ElemDef m_e;
		};

		//void removeDuplicateElement( std::vector<ElemDef>& elemdef);

	}
}

#include "Element.inl"

#endif
