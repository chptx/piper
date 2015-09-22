#ifndef ELEMENT_H
#define ELEMENT_H

#include "MeshComponentContainer.h"
#include "MeshComponent.h"
#include "types.h"

#include <string>
#include <assert.h>
#include <vector>
#include <map>

#include <iostream>


namespace piper {
	namespace hbm {
		class FEModel;
		class Reader;

		// **********************************************************
		// Element
		// **********************************************************

		HBM_EXPORT enum  ElementType {ELT_HEXA, ELT_TETRA, ELT_PENTA, ELT_PYRA, ELT_QUAD, ELT_QUAD_THICK, ELT_TRI, ELT_TRI_THICK, ELT_BAR, ELT_UNDEFINED};


		typedef std::vector< Id > ElemDef;
		template <typename T>
		class Element : public MeshComponent< ElemDef, T>  {
		public:


			Element(const ElementType& type, const Id& eid, const ElemDef& elemdef);
			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id);

			// ------------- utilities --------------
			const ElementType& getType() const {return m_type;};
			static void setOrderForType( ElementType type, const VId& vorder) ;
			void orderElement();



		protected:
			ElementType m_type;

			virtual void setElemDef( const ElemDef& elemdef);

			Element(): MeshComponent< ElemDef, T>( ) {};
			explicit Element(const Id& nid): MeshComponent< ElemDef, T>( nid) {};
			Element( const std::string& key, bool registration=true): MeshComponent< ElemDef, T>( key,registration), m_type(ElementType::ELT_UNDEFINED) {};
			Element( const std::string& key, const unsigned int& id, bool registration=true): MeshComponent< ElemDef, T>( key, id,registration), m_type(ElementType::ELT_UNDEFINED) {};
			Element( const std::string& key, const std::string& idstr, bool registration=true): MeshComponent< ElemDef, T>( key, idstr,registration), m_type(ElementType::ELT_UNDEFINED) {};
			Element( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): MeshComponent< ElemDef, T>( key, id, idstr,registration), m_type(ElementType::ELT_UNDEFINED) {};
			Element( const std::string& key, const IdVendor& idv, bool registration=true): MeshComponent< ElemDef, T>( key, idv,registration), m_type(ElementType::ELT_UNDEFINED) {};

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


	}
}
#include "Element.inl" // [TL] TODO: do not include .inl in .h - this is the opposite

namespace piper {
	namespace hbm {

		class HBM_EXPORT Element3D: public Element<Element3D> {
			friend class ModelReader;
		public:
			Element3D(): Element<Element3D>( ) {};
			Element3D( const std::string& key, bool registration=true): Element<Element3D>( key,registration) {};
			Element3D( const std::string& key, const unsigned int& id, bool registration=true): Element<Element3D>( key, id,registration) {};
			Element3D( const std::string& key, const std::string& idstr, bool registration=true): Element<Element3D>( key, idstr,registration) {};
			Element3D( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): Element<Element3D>( key, id, idstr,registration) {};
			Element3D( const std::string& key, const IdVendor& idv, bool registration=true): Element<Element3D>( key, idv,registration) {};


			//Element3D(const Id& eid, const ElemDef& elemdef): Element<Element3D>(Element3D::getTypeFromN( elemdef.size()), eid, elemdef) {};

			static std::vector<ElemDef> extractElement2DfromElement3Ddefinition( std::vector<ElemDef>& elem3d);

			void setElemDef( const ElemDef& elemdef);
			void set( const ElemDef& elemdef) {setElemDef( elemdef);};
		protected:
			static ElementType getTypeFromN( const int& n);
			explicit Element3D(const Id& nid): Element<Element3D>( nid) {};
		};

		class HBM_EXPORT Element2D: public Element<Element2D> {
			friend class ModelReader;
		public:
			Element2D(): Element<Element2D>( ) {};
			Element2D( const std::string& key, bool registration=true): Element<Element2D>( key,registration) {};
			Element2D( const std::string& key, const unsigned int& id, bool registration=true): Element<Element2D>( key, id,registration) {};
			Element2D( const std::string& key, const std::string& idstr, bool registration=true): Element<Element2D>( key, idstr,registration) {};
			Element2D( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): Element<Element2D>( key, id, idstr,registration) {};
			Element2D( const std::string& key, const IdVendor& idv, bool registration=true): Element<Element2D>( key, idv,registration) {};


			static bool checkFreeEdge( std::vector<ElemDef>& elem2d);
			void setElemDef( const ElemDef& elemdef);
			void set( const ElemDef& elemdef) {setElemDef( elemdef);};

		protected:
			static ElementType getTypeFromN( const int& n);
			explicit Element2D(const Id& nid): Element<Element2D>( nid) {};


		};

		class HBM_EXPORT Element1D: public Element<Element1D> {
			friend class ModelReader;
		public:
			Element1D(): Element<Element1D>( ) {};
			Element1D( const std::string& key, bool registration=true): Element<Element1D>( key,registration) {};
			Element1D( const std::string& key, const unsigned int& id, bool registration=true): Element<Element1D>( key, id,registration) {};
			Element1D( const std::string& key, const std::string& idstr, bool registration=true): Element<Element1D>( key, idstr,registration) {};
			Element1D( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): Element<Element1D>( key, id, idstr,registration) {};
			Element1D( const std::string& key, const IdVendor& idv, bool registration=true): Element<Element1D>( key, idv,registration) {};

			void setElemDef( const ElemDef& elemdef);
			void set( const ElemDef& elemdef) {setElemDef( elemdef);};

		protected:
			static ElementType getTypeFromN( const int& n);
			explicit Element1D(const Id& nid): Element<Element1D>( nid) {};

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



#endif
