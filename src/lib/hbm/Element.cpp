#include "Element.h"

#include "FEModel.h"

#include <iostream>
#include <iomanip>


using namespace std;
namespace piper { 
	namespace hbm {


		void Element3D::add(FEModel* mesh) {
			mesh->set( this);
		}

		ElementType Element3D::getTypeFromN( const int& n) {
			switch(n) {
			case 8: return ElementType::ELT_HEXA;
			case 4: return ElementType::ELT_TETRA;
			case 6: return ElementType::ELT_PENTA;
			case 5: return ElementType::ELT_PYRA;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		void Element2D::add(FEModel* mesh) {
			mesh->set( this);
		}

		ElementType Element2D::getTypeFromN( const int& n){
			switch(n) {
			case 4: return ElementType::ELT_QUAD;
			case 3: return ElementType::ELT_TRI;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

		void Element1D::add(FEModel* mesh) {
			mesh->set( this);
		}

		ElementType Element1D::getTypeFromN( const int& n){
			switch(n) {
			case 2: return ElementType::ELT_BAR;
			default: return ElementType::ELT_UNDEFINED;
			}
		}

	
	}
}
