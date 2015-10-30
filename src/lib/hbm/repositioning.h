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


// Hip Repositioning 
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
	


// Knee Repositioning













double lagrangeInterpolatingPolynomial (double pos[], double val[], int degree, double desiredPos)  
{   
	double retVal = 0;
 
	for (int i = 0; i < degree; ++i) 
	{
      double weight = 1;
 
      for (int j = 0; j < degree; ++j) 
	  {
         // The i-th term has to be skipped
         if (j != i) 
		 {
            weight *= (desiredPos - pos[j]) / (pos[i] - pos[j]);
         }
      } 
      retVal += weight * val[i];
   }
 
   return retVal;
}





void rotate_points1(vector<Node*>* selectedPoints,double theta, vectors A, vectors B)
{
	vector<Node*>* initial;
	vector<Node*>* final;
	initial->clear();
	final->clear();
	initial=selectedPoints;
	for(unsigned int i=0;i<initial->size();i++)
		final->push_back(perform_rotation(initial->at(i),theta, A, B));
	initial->clear();
}



vector<Node*> rotate_points(vector<Node*> selectedPoints,double theta, vectors A, vectors B)
{
	vector<Node*> initial,final; initial.clear(); final.clear();
	initial=selectedPoints;
	for(unsigned int i=0;i<initial.size();i++)
		final.push_back(perform_rotation(initial[i],theta, A, B));
	initial.clear();
	return final;
}



vectors circumcentre(vectors A, vectors B)
{
	double k1=(B.mod())*(B.mod())*((A-B).dot(A))/2/(((A-B)*B).mod())/(((A-B)*B).mod());
	double k2=(A.mod())*(A.mod())*((B-A).dot(A))/2/(((A-B)*B).mod())/(((A-B)*B).mod());
	return A.mult(k1) + B.mult(k2);
}


vector<Node*> rotate_this_contour(vector<Node*> v, double theta, vectors A, vectors B)
{
	vector<Node*> res;res.clear();
	
	for(unsigned int i=0;i<v.size();i++)
	{
	res.push_back(perform_rotation(v[i],theta, A, B));
	}
	return res;
	
}

void rotate_contours(vector<vector<Node*>>::iterator FIRST,vector<vector<Node*>>::iterator LAST, double theta, vectors A, vectors B)
{
	for(vector<vector<Node*>>::iterator iter=FIRST;iter<=LAST;iter++)
	{
		*iter=rotate_this_contour(*iter,theta, A, B);
	}
}


vectors line_plane_intersect(vector<Node*> PLANE, vectors A, vectors B)
{
	vectors normal=vectors(PLANE[0],PLANE[1]).cross(vectors(PLANE[0],PLANE[1]));
	normal=normal.unit();
	Node* a = new Node();
	double lambda = (normal.dot(vectors(PLANE[0],a)-A)) / (normal.dot(B-A));

	return A+(B-A).unit().mult(lambda*(B-A).mod());
}
/*
void write_delaunay_input_file(string filename, vector<int> regions, bool k_file, bool modify)
{
	char fname[512];
	strcpy(fname, filename.c_str());
	char *pch;
	pch = strtok(fname,".");
	string delaunay_file = string(pch)+".node";
	string key_file = string(pch)+".k";

	
	int num=0;
	vector<Node*> c_point;
	for(int i=0; i<contour_vec.size(); i++)
	{
		if(std::find(regions.begin(), regions.end(), contour_vec[i]->body_region) != regions.end())
		{
			if(modify)
			{
				if(contour_vec[i]->modified_contour_points.size()==0)
				{
					if(contour_vec[i]->contour_type==1)
					{
						if(dynamic_pointer_cast<polyline_contour>(contour_vec[i])->p_modified.Pi.size()!=0)
							dynamic_pointer_cast<polyline_contour>(contour_vec[i])->modified_contour_points = dynamic_pointer_cast<polyline_contour>(contour_vec[i])->p_modified.Pi;
						else
							contour_vec[i]->modified_contour_points = contour_vec[i]->contour_points;
					}
					else if(contour_vec[i]->contour_type==2)
					{
						if(dynamic_pointer_cast<cubic_interp_spline_contour>(contour_vec[i])->s_modified.Si.size()!=0)
							dynamic_pointer_cast<cubic_interp_spline_contour>(contour_vec[i])->modified_contour_points = dynamic_pointer_cast<cubic_interp_spline_contour>(contour_vec[i])->s_modified.Si;
						else
							contour_vec[i]->modified_contour_points = contour_vec[i]->contour_points;
					}
					else
						contour_vec[i]->modified_contour_points = contour_vec[i]->contour_points;
				}
				for(int j=0; j<contour_vec[i]->contour_points.size(); j++)
				{
					c_point.push_back(contour_vec[i]->modified_contour_points[j]);
				}
			}
			else
			{
				for(int j=0; j<contour_vec[i]->contour_points.size(); j++)
				{
					c_point.push_back(contour_vec[i]->contour_points[j]);
				}
			}
		}
	}
	if(c_point.size()!=0)
	{
		ofstream output_file(delaunay_file);
		output_file.precision(12);
		ofstream keyword_file;
		int knum=1;;
		if(k_file)
		{
			keyword_file.open(key_file);
			keyword_file << "*NODE";
		}

		output_file << c_point.size();
		for(int j=0; j<c_point.size(); j++)
		{
			point a = c_point[j];
			output_file << endl << num++ << " " << a.x << " " << a.y << " " << a.z;
			keyword_file << endl << setw(8) << knum++ << setw(16) << a.x << setw(16) << a.y << setw(16) << a.z;
		}
		output_file.close();
		if(k_file)
		{
			keyword_file << endl << "*END";
			keyword_file.close();
		}

		c_point.clear();
		ifstream data(delaunay_file);
		const int MAXLEN = 512;
		char line[MAXLEN];
		data.getline(line, MAXLEN, '\n');
		int nid;
		double x,y,z;
		while(!data.eof())
		{
			data.getline(line, MAXLEN, '\n');
			istringstream iss_line(line);
			iss_line >> nid >> x >> y >> z;
			point a(x,y,z,nid);
			c_point.push_back(a);
		}
		data.close();

		for(int i=0; i<c_point.size(); i++)
		{
			for(int j=i+1; j<c_point.size(); j++)
			{
				if(c_point[i].x == c_point[j].x)
				{
					if(c_point[i].y == c_point[j].y)
					{
						if(c_point[i].z == c_point[j].z)
						{
							c_point.erase(c_point.begin()+i);
							i--;
							j--;
							break;
						}
					}
				}
			}
		}
		num=0;
		ofstream data1(delaunay_file);
		data1.precision(12);
		data1 << c_point.size();
		for(int i=0; i<c_point.size(); i++)
		{
			point a = c_point[i];
			data1 << endl << num++ << " " << a.x << " " << a.y << " " << a.z;
		}
		data1.close();

	}
	

}

*/
};

	
	}

}
#endif

