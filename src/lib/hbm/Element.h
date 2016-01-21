#ifndef ELEMENT_H
#define ELEMENT_H

#include "MeshComponentContainer.h"

#include <string>
#include <assert.h>
#include <vector>
#include <map>
#include <algorithm>

#include <iostream>


namespace piper {
	namespace hbm {
		class FEModel;
		//class Reader;

		// **********************************************************
		// Element
		// **********************************************************

		HBM_EXPORT enum  ElementType {ELT_HEXA, ELT_TETRA, ELT_PENTA, ELT_PYRA, ELT_QUAD, ELT_QUAD_THICK, ELT_TRI, ELT_TRI_THICK, ELT_BAR, ELT_UNDEFINED};


		typedef std::vector< Id > ElemDef;
		template <typename T>
		class Element : public MeshComponent< ElemDef, T>  {
		public:

			//Element(const ElementType& type, const Id& eid, const ElemDef& elemdef);
			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id);

			// ------------- utilities --------------
			const ElementType& getType() const {return m_type;};
			static void setOrderForType( ElementType type, const VId& vorder) ;
			void orderElement();



		protected:
			ElementType m_type;

			virtual void setElemDef( const ElemDef& elemdef);

            Element(): MeshComponent< ElemDef, T>( ) {}
            explicit Element(const Id& nid) : MeshComponent< ElemDef, T>(nid) {}
		
		private:
			//struct Order {
			//	Order(): hasOrder(false) {}
			//	bool hasOrder;
			//	std::vector< Id> order;
			//};

			typedef std::map<ElementType, std::vector< Id>> ElmentOrderCont;
			static ElmentOrderCont m_order;
			static ElmentOrderCont createElmentOrder();
		};


	}
}

#include "Element.inl" // [TL] TODO: do not include .inl in .h - this is the opposite

namespace piper {
	namespace hbm {

		class HBM_EXPORT Element3D: public Element<Element3D> {
			//friend class ModelReader;
            friend class vtkUnstructuredGridPIPER;
        public:
			Element3D();
            virtual ~Element3D() {}

			static std::vector<ElemDef> extractElement2DfromElement3Ddefinition( std::vector<ElemDef>& elem3d);

			void setElemDef( const ElemDef& elemdef);
            void set( const ElemDef& elemdef) {setElemDef( elemdef);}
		protected:
			static ElementType getTypeFromN( std::size_t n);
			explicit Element3D(const Id& nid);
		};

		class HBM_EXPORT Element2D: public Element<Element2D> {
			//friend class ModelReader;
            friend class vtkUnstructuredGridPIPER;
        public:
			Element2D();
            virtual ~Element2D() {}

			static bool checkFreeEdge( std::vector<ElemDef>& elem2d);
			void setElemDef( const ElemDef& elemdef);
            void set( const ElemDef& elemdef) {setElemDef( elemdef);}

		protected:
			static ElementType getTypeFromN( const int& n);
			explicit Element2D(const Id& nid);


		};

		class HBM_EXPORT Element1D: public Element<Element1D> {
			//friend class ModelReader;
            friend class vtkUnstructuredGridPIPER;
        public:
			Element1D();
            virtual ~Element1D() {}

			void setElemDef( const ElemDef& elemdef);
            void set( const ElemDef& elemdef) {setElemDef( elemdef);}

		protected:
			static ElementType getTypeFromN( const int& n);
			explicit Element1D(const Id& nid);

		};






		class Elements3D : public MeshComponentContainer< Element3D> {

		public:
            Elements3D(): MeshComponentContainer< Element3D>( "ELEMENTS3D")  {}
		};

		class Elements2D : public MeshComponentContainer< Element2D> {

		public:
            Elements2D(): MeshComponentContainer< Element2D>( "ELEMENTS2D")  {}
		};

		class Elements1D : public MeshComponentContainer< Element1D> {

		public:
            Elements1D(): MeshComponentContainer< Element1D>( "ELEMENTS1D")  {}
		};

		//struct CompElem
		//{
		//	bool operator() ( ElemDef e1,ElemDef e2) ;
		//	static bool compareElem( ElemDef e1,ElemDef e2);
		//};


		inline bool TestEqualElemDef(ElemDef& e1, ElemDef& e2) {
			if (e1.size() != e2.size())
				return false;
			else
				return std::is_permutation(e1.begin(), e1.end(), e2.begin());
		}

		struct OrderElemDef {
			inline bool operator () (const ElemDef& e1, const ElemDef& e2) {
				if (e1.size() == e2.size() &&
					std::is_permutation(e1.begin(), e1.end(), e2.begin()))
					return false;
				ElemDef e1sort(e1), e2sort(e2);
				sort(e1sort.begin(), e1sort.end());
				sort(e2sort.begin(), e2sort.end());

				size_t mini = std::min(e1.size(), e2.size());
				for (size_t n = 0; n < mini; ++n) {
					if (e1sort[n] != e2sort[n]) {
						return e1sort[n] < e2sort[n];
					}
				}
				return e1sort.size() < e2sort.size();
			}
		};

		//inline bool CompareElemDefIsoSize(const ElemDef& e1, const ElemDef& e2) {
		//	ElemDef e1sort, e2sort;
		//	std::unique_copy(e1.begin(), e1.end(), std::back_inserter(e1sort));
		//	std::unique_copy(e2.begin(), e2.end(), std::back_inserter(e2sort));
		//	bool spy = false;
		//	for (size_t n = 0; n<e1sort.size(); ++n) {
		//		if (e1[n] != e2[n]) {
		//			spy = true;
		//			return e1[n] < e2[n];
		//		}
		//	}
		//}

	}
}



#endif
