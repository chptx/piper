#ifndef REPOSITIONING_H
#define REPOSITIONING_H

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
#include "vectors.h"
#include "Metadata.h"
#define PI 3.1415926535897932384626433832795



using namespace std;


namespace piper {
	namespace hbm {

// -------------------------------- contour types --------------------------------

class repositioning
{

public:


Node* tpointOnCubicBezier(std::vector<Node*> spline_nodess , float t , int f){
	    
	    float   ax, bx, cx;
		float   az, bz, cz;
		float   tSquared, tCubed;
		double x1,y1,z1;
		/* calculate the polynomial coefficients */
		Node* n0 = spline_nodess.at(0);
		Node* n1 = spline_nodess.at(1);
		Node* n2 = spline_nodess.at(2);
		Node* n3 = spline_nodess.at(3);

		cx = 3.0 * (n1->getCoordX() - n0->getCoordX());
		bx = 3.0 * (n2->getCoordX() - n1->getCoordX()) - cx;
		ax = n3->getCoordX() - n0->getCoordX() - cx - bx;
	
		cz = 3.0 * (n1->getCoordZ() - n0->getCoordZ());
		bz = 3.0 * (n2->getCoordZ() - n1->getCoordZ()) - cz;
		az = n3->getCoordZ() - n0->getCoordZ() - cz - bz;
	   /* calculate the curve point at parameter value t */
	
		tSquared = t * t;
		tCubed = tSquared * t;
		x1 = (ax * tCubed) + (bx * tSquared) + (cx * t) + n0->getCoordX();
		z1 = (az * tCubed) + (bz * tSquared) + (cz * t) + n0->getCoordZ();
		y1=0;

		Id newid = Node::getIdfromIdFormat( IdFormat( "temp_Nodes",f));
		Node* result = new Node(newid,x1,y1,z1);
		return result;

}


Node* diff_PointOnCubicBezier(std::vector<Node*> spline_nodess , float t,int k){

			float   ax, bx, cx;
			float   az, bz, cz;
			float   tSquared, tCubed;
			double  x1,y1,z1;
    /* calculate the polynomial coefficients */



		Node* n0 = spline_nodess.at(0);
		Node* n1 = spline_nodess.at(1);
		Node* n2 = spline_nodess.at(2);
		Node* n3 = spline_nodess.at(3);


	cx = 3.0 * (n1->getCoordX() - n0->getCoordX());
    bx = 3.0 * (n2->getCoordX() - n1->getCoordX()) - cx;
    ax = n3->getCoordX() - n0->getCoordX() - cx - bx;
	
    cz = 3.0 * (n1->getCoordZ() - n0->getCoordZ());
    bz = 3.0 * (n2->getCoordZ() - n1->getCoordZ()) - cz;
    az = n3->getCoordZ() - n0->getCoordZ() - cz - bz;
	
    /* calculate the curve point at parameter value t */
	
    tSquared = t * t;
    tCubed = tSquared * t;
	
	x1 = (ax * tSquared)*3 + (bx * t)*2 + (cx );
	z1 = (az * tSquared)*3 + (bz * t)*2 + (cz);
	y1=0;
	
	Id newid = Node::getIdfromIdFormat( IdFormat( "temp_Nodess",k));
	Node* result = new Node(newid,x1,y1,z1);

	
    return result;	

}

Node* perform_rotation(Node* p, double theta, vectors A,vectors B)
{
	double u1,u2,u3;
	double x,y,z;
	x = p->getCoordX();
	y = p->getCoordY();
	z = p->getCoordZ();

	double x1=A.a[0],	y1=A.a[1],	z1=A.a[2];
	double x2=B.a[0],	y2=B.a[1],	z2=B.a[2];

	double u=x2-x1,v=y2-y1,w=z2-z1;
	double t=double(theta)*PI/180;
	u1=(x1*(v*v+w*w)+u*(-y1*v-z1*w+u*x+v*y+w*z)+(-x1*(v*v+w*w)+u*(y1*v+z1*w-v*y-w*z)+(v*v+w*w)*x)*cos(t)+sqrt(u*u+v*v+w*w)*(-z1*v+y1*w-w*y+v*z)*sin(t))/(u*u+v*v+w*w);
	u2=(y1*(u*u+w*w)+v*(-x1*u-z1*w+u*x+v*y+w*z)+(-y1*(u*u+w*w)+v*(x1*u+z1*w-u*x-w*z)+(u*u+w*w)*y)*cos(t)+sqrt(u*u+v*v+w*w)*(z1*u-x1*w+w*x-u*z)*sin(t))/(u*u+v*v+w*w);
	u3=(z1*(u*u+v*v)+w*(-x1*u-y1*v+u*x+v*y+w*z)+(-z1*(u*u+v*v)+w*(x1*u+y1*v-u*x-v*y)+(u*u+v*v)*z)*cos(t)+sqrt(u*u+v*v+w*w)*(-y1*u+x1*v-v*x+u*y)*sin(t))/(u*u+v*v+w*w);
	p->setCoord(u1, u2, u3);
	return p;

}







set<Id> getnodesbypart(const Entity& entity , set<Id> sidnodes, FEModel const& fem) {
	
	for (auto it = entity.groupElement2D.begin(); it != entity.groupElement2D.end(); ++it) {
			SId sid = fem.getGroupElements2D(*it).get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				Element const& elem = fem.getElement2D(*it);
				std::vector<Id>node_elem = fem.getElement2D(*it).get();
				for(auto itt = node_elem.begin(); itt!=node_elem.end(); ++itt){
					sidnodes.insert(*itt);
				}
			}
				}




		for (auto it = entity.groupElement3D.begin(); it != entity.groupElement3D.end(); ++it) {
        SId sid = fem.getGroupElements3D(*it).get();
        for(auto it=sid.begin(); it!=sid.end(); ++it) {
            Element const& elem = fem.getElement3D(*it);
			std::vector<Id>node_elem = fem.getElement3D(*it).get();
            for(auto itt = node_elem.begin(); itt!=node_elem.end(); ++itt){
				sidnodes.insert(*itt);
			}
        }
		
    }
		return sidnodes;
}
	


};

	
	}

}
#endif

