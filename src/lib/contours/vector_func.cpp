#include "vector_func.h"
#include <iostream>
using namespace std;
using namespace piper::hbm;

namespace piper {
	namespace contours {




		vectors::vectors(){

		}


		vectors::vectors(Node s, Node t){

			a[0] = s.getCoordX() - t.getCoordX();
			a[1] = s.getCoordY() - t.getCoordY();
			a[2] = s.getCoordZ() - t.getCoordZ();

		}


		vectors::vectors(NodePtr s, NodePtr t){
			a[0] = s->getCoordX() - t->getCoordX();
			a[1] = s->getCoordY() - t->getCoordY();
			a[2] = s->getCoordZ() - t->getCoordZ();
		}


		vectors::vectors(NodePtr p){

			a[0] = p->getCoordX();
			a[1] = p->getCoordY();
			a[2] = p->getCoordZ();

		}

		vectors::vectors(Node* p){

			a[0] = p->getCoordX();
			a[1] = p->getCoordY();
			a[2] = p->getCoordZ();

		}


		vectors::vectors(Node p){

			a[0] = p.getCoordX();
			a[1] = p.getCoordY();
			a[2] = p.getCoordZ();

		}


		vectors::vectors(double x, double y, double z){

			a[0] = x;
			a[1] = y;
			a[2] = z;

		}


		vectors vectors::operator *(vectors v)
		{

			return vectors(a[1] * v.a[2] - a[2] * v.a[1], a[2] * v.a[0] - a[0] * v.a[2], a[0] * v.a[1] - a[1] * v.a[0]);

		}


		vectors vectors::operator +(vectors v){
			return vectors(a[0] + v.a[0], a[1] + v.a[1], a[2] + v.a[2]);
		}

		vectors vectors::operator -(vectors v){
			return vectors(a[0] - v.a[0], a[1] - v.a[1], a[2] - v.a[2]);
		}


		vectors vectors::operator ~(){
			return vectors(-a[0], -a[1], -a[2]);
		}
		void vectors::print(){
			std::cout << a[0] << " " << a[1] << " " << a[2] << std::endl;
		}


		vectors vectors::unit(){
			double d = sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
			return vectors(a[0] / d, a[1] / d, a[2] / d);
		}

		double vectors::dot(vectors v){
			return a[0] * v.a[0] + a[1] * v.a[1] + a[2] * v.a[2];
		}


		double vectors::angle(vectors v){
			return rad_to_deg(acos(dot(v) / (mod()*v.mod())));
		}

		vectors vectors::cross(vectors v){
			vectors res;
			res.a[0] = (a[1] * v.a[2]) - (a[2] * v.a[1]);
			res.a[1] = (a[2] * v.a[0]) - (a[0] * v.a[2]);
			res.a[2] = (a[0] * v.a[1]) - (a[1] * v.a[0]);
			return res;
		}

		vectors vectors::mult(double k){
			return vectors(k*a[0], k*a[1], k*a[2]);
		}

		double vectors::mod(){
			return sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
		}

	}
}
	