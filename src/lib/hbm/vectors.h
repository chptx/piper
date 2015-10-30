#ifndef PIPER_HBM_Contour_H
#define PIPER_HBM_Contour_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <iostream>
#include <unordered_map>
#include <vector>
#include "Node.h"
#include "FEModel.h"



using namespace std;


namespace piper {
	namespace hbm {

// -------------------------------- contour types --------------------------------

class vectors
{

public:
		double a[3];
		vectors(){
		}
		vectors(Node s,	Node t){
			a[0]=s.getCoordX()-t.getCoordX();
			a[1]=s.getCoordY()-t.getCoordY();
			a[2]=s.getCoordZ()-t.getCoordZ();
		}
		vectors(Node* s,	Node* t){
			a[0]=s->getCoordX()-t->getCoordX();
			a[1]=s->getCoordY()-t->getCoordY();
			a[2]=s->getCoordZ()-t->getCoordZ();
		}
		vectors(Node* p){
			a[0]=p->getCoordX();
			a[1]=p->getCoordY();
			a[2]=p->getCoordZ();
		}
		
		vectors(Node p){
			a[0]=p.getCoordX();
			a[1]=p.getCoordY();
			a[2]=p.getCoordZ();
		}

		vectors(double x, double y, double z){
			a[0]=x;
			a[1]=y;
			a[2]=z;
		}

		vectors operator *(vectors v){
			return vectors(a[1]*v.a[2]-a[2]*v.a[1],a[2]*v.a[0]-a[0]*v.a[2],a[0]*v.a[1]-a[1]*v.a[0]);
		}		
		vectors operator +(vectors v){
			return vectors(a[0]+v.a[0],a[1]+v.a[1],a[2]+v.a[2]);
		}

		vectors operator -(vectors v){
			return vectors(a[0]-v.a[0],a[1]-v.a[1],a[2]-v.a[2]);
		}
		vectors operator ~(){
				return vectors(-a[0],-a[1],-a[2]);
		}

		void print(){
			 std::cout<<a[0]<<" "<<a[1]<<" "<<a[2]<<std::endl;
		}

		vectors unit(){
			double d=sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]);
			return vectors(a[0]/d,a[1]/d,a[2]/d);
		}


		double dot(vectors v){
			return a[0]*v.a[0]+a[1]*v.a[1]+a[2]*v.a[2];
		}

		double angle(vectors v){
			return rad_to_deg(acos(dot(v)/(mod()*v.mod())));
		}

		double rad_to_deg(double x){return x*57.29578;}

		double deg_to_rad(double x){return x/57.29578;}
		vectors cross(vectors v){
			vectors res;
			res.a[0] = (a[1] * v.a[2]) - (a[2] * v.a[1]);
			res.a[1] = (a[2] * v.a[0]) - (a[0] * v.a[2]);
			res.a[2] = (a[0] * v.a[1]) - (a[1] * v.a[0]);
			return res;
		}

		vectors mult(double k){
			return vectors(k*a[0],k*a[1],k*a[2]);
		}

		double mod(){
			return sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]);
		}




};

	
	}

}
#endif

