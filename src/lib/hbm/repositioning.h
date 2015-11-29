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
#include "structures_del.h"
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
		




		cx = 3.0 * (spline_nodess.at(1)->getCoordX() - spline_nodess.at(0)->getCoordX());
		bx = 3.0 * (spline_nodess.at(2)->getCoordX() - spline_nodess.at(1)->getCoordX()) - cx;
		ax = spline_nodess.at(3)->getCoordX() - spline_nodess.at(0)->getCoordX() - cx - bx;
	
		cz = 3.0 * (spline_nodess.at(1)->getCoordZ() - spline_nodess.at(0)->getCoordZ());
		bz = 3.0 * (spline_nodess.at(2)->getCoordZ() - spline_nodess.at(1)->getCoordZ()) - cz;
		az = spline_nodess.at(3)->getCoordZ() - spline_nodess.at(0)->getCoordZ() - cz - bz;
	   /* calculate the curve point at parameter value t */

		tSquared = t * t;
		tCubed = tSquared * t;
		x1 = (ax * tCubed) + (bx * tSquared) + (cx * t) + spline_nodess.at(0)->getCoordX();
		z1 = (az * tCubed) + (bz * tSquared) + (cz * t) + spline_nodess.at(0)->getCoordZ();
		y1=0;



		Node* newnode = new Node();
		Id id = newnode->getId(); //piper id attributed to the new node
		newnode->setCoord(x1, y1, z1);
		Node* result = newnode;

//		Node legnode = *newnode;
//		pleft.push_back(legnode);
//		newnode = NULL;
//		delete newnode;


//		Id newid = Node::getIdfromIdFormat( IdFormat( "temp_Nodes",f));
//		Node* result = new Node(newid,x1,y1,z1);
		std::cout << result->getCoordX() << std::endl;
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


		cx = 3.0 * (spline_nodess.at(1)->getCoordX() - spline_nodess.at(0)->getCoordX());
		bx = 3.0 * (spline_nodess.at(2)->getCoordX() - spline_nodess.at(1)->getCoordX()) - cx;
		ax = spline_nodess.at(3)->getCoordX() - spline_nodess.at(0)->getCoordX() - cx - bx;
	
		cz = 3.0 * (spline_nodess.at(1)->getCoordZ() - spline_nodess.at(0)->getCoordZ());
		bz = 3.0 * (spline_nodess.at(2)->getCoordZ() - spline_nodess.at(1)->getCoordZ()) - cz;
		az = spline_nodess.at(3)->getCoordZ() - spline_nodess.at(0)->getCoordZ() - cz - bz;
	
    /* calculate the curve point at parameter value t */

    tSquared = t * t;
    tCubed = tSquared * t;
	
	x1 = (ax * tSquared)*3 + (bx * t)*2 + (cx );
	z1 = (az * tSquared)*3 + (bz * t)*2 + (cz);
	y1=0;
	



	Node* newnode = new Node();
	Id id = newnode->getId(); //piper id attributed to the new node
	newnode->setCoord(x1, y1, z1);
	Node* result = newnode;

	//		Node legnode = *newnode;
	//		pleft.push_back(legnode);
//	newnode = NULL;
//	delete newnode;


	//		Id newid = Node::getIdfromIdFormat( IdFormat( "temp_Nodes",f));
	//		Node* result = new Node(newid,x1,y1,z1);
	std::cout << result->getCoordX() << std::endl;
	return result;









//	Id newid = Node::getIdfromIdFormat( IdFormat( "temp_Nodess",k));
//	Node* result = new Node(newid,x1,y1,z1);

	
//    return result;	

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
	







// Personalization

double distance(Node a, Node b)
{
	double dist;
	dist = sqrt((a.getCoordX() - b.getCoordX())*(a.getCoordX() - b.getCoordX()) + (a.getCoordY() - b.getCoordY())*(a.getCoordY() - b.getCoordY()) + (a.getCoordZ() - b.getCoordZ())*(a.getCoordZ() - b.getCoordZ()));
	return dist;
}


Node translate(Node c, Node a, Node b, double translate_distance)
{
	double dist = distance(a, b), ratio;
	double x, y, z;

	ratio = translate_distance / dist;

	x = (b.getCoordX() - a.getCoordX()) * ratio + c.getCoordX();
	y = (b.getCoordY() - a.getCoordY()) * ratio + c.getCoordY();
	z = (b.getCoordZ() - a.getCoordZ()) * ratio + c.getCoordZ();

	Node d;
	d.setCoord(x, y, z);
	return d;
}

void translate2(Node& c, Node a, Node b, double translate_distance)
{
	double dist = distance(a, b), ratio;
	double x, y, z;

	ratio = translate_distance / dist;

	x = (b.getCoordX() - a.getCoordX()) * ratio + c.getCoordX();
	y = (b.getCoordY() - a.getCoordY()) * ratio + c.getCoordY();
	z = (b.getCoordZ() - a.getCoordZ()) * ratio + c.getCoordZ();

	c.setCoord(x, y, z);
}


void translate1(Node* c, Node a, Node b, double translate_distance)
{
	double dist = distance(a, b), ratio;
	double x, y, z, cx,cy,cz;
	ratio = translate_distance / dist;
	cx = c->getCoordX();
	cy = c->getCoordY();
	cz = c->getCoordZ();

	x = (b.getCoordX() - a.getCoordX()) * ratio + cx;
	y = (b.getCoordY() - a.getCoordY()) * ratio + cy;
	z = (b.getCoordZ() - a.getCoordZ()) * ratio + cz;

	c->setCoord(x, y, z);
}




void translate_contour(std::map<int, Contour*> cont_map, int cont_id, double distance, Node a, Node b){
	
	std::map<int, Contour*> cmap = cont_map;
	int total_points = cmap[cont_id]->contour_points.size();

	if (cmap[cont_id]->body_region == 9){
		std::cout << "a  " << a.getCoordX() << "  "; 
	}


	for (int i = 0; i < total_points; i++){
		Node* t = cmap[cont_id]->contour_points.at(i);
		translate1(t, a, b, distance);
	}

	

}





// Personalization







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
	for (unsigned int i = 0; i < initial.size(); i++){
		final.push_back(perform_rotation(initial[i], theta, A, B));
	}


		initial.clear();
		return final;
}



vectors circumcentre(vectors A, vectors B)
{
	double k1=(B.mod())*(B.mod())*((A-B).dot(A))/2/(((A-B)*B).mod())/(((A-B)*B).mod());
	double k2=(A.mod())*(A.mod())*((B-A).dot(A))/2/(((A-B)*B).mod())/(((A-B)*B).mod());
	return A.mult(k1) + B.mult(k2);
}


std::vector<Node*> rotate_this_contour(std::vector<Node*>* v, double theta, vectors A, vectors B)
{
	std::vector<Node*> res;
	res.clear();
	
	for(unsigned int i=0;i<v->size();i++)
	{
	res.push_back(perform_rotation(v->at(i),theta, A, B));
	}
	return res;	
}

void rotate_contours(std::vector<std::vector<Node*>>::iterator FIRST,std::vector<std::vector<Node*>>::iterator LAST, double theta, vectors A, vectors B)
{

	for(std::vector<vector<Node*>>::iterator iter=FIRST;iter<=LAST;iter++)
	{
		std::vector<Node*> a;
		a = *iter;
		*iter=rotate_this_contour(&a,theta, A, B);
	}

}


vectors line_plane_intersect(vector<Node*> PLANE, vectors A, vectors B)
{
	vectors normal=vectors(PLANE.at(0),PLANE.at(1)).cross(vectors(PLANE.at(1),PLANE.at(2)));
	cout << "plane0 x " << PLANE.at(0)->getCoordX() << " normal x " << normal.a[0] << std::endl;
	normal=normal.unit();
	cout << "normal x " << normal.a[0] << "normal y " << normal.a[1] << "normal z " << normal.a[2] << std::endl;
	double x = 0;
	double y = 0;
	double z = 0;
	Id newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", 43));

	//contour_data << point_id << "  " << newid << std::endl;

	Node* a = new Node(newid, x, y, z);

	double lambda = (normal.dot(vectors(PLANE.at(0),a)-A)) / (normal.dot(B-A));

	return A+(B-A).unit().mult(lambda*(B-A).mod());
}

void write_delaunay_input_file(string filename,  bool k_file,  bool modify, HBM_contours* m_hbm_contours)
{
	char fname[512];
	strcpy(fname, filename.c_str());
	char *pch;
	pch = strtok(fname, ".");
	string delaunay_file = string(pch) + ".node";
	string key_file = string(pch) + ".k";


	int num = 0;
	vector<Node*> c_point;
	std::vector<Contour*> cont_vec;
	if (modify){
		for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
			for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
				if (m_hbm_contours->full_body.at(i).size() == 0){
					for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
						c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
					}
				}
				else{
					for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.size(); k++){
						c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.at(k));
					}
				}
			}
		}
	}
	else{
		for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
			for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
				for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
					c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
				}
			}
		}
	}


	if (c_point.size() != 0)
	{
		ofstream output_file(delaunay_file);
		output_file.precision(12);
		ofstream keyword_file;
		int knum = 1;;
		if (k_file)
		{
			keyword_file.open(key_file);
			keyword_file << "*NODE";
		}

		output_file << c_point.size();
		for (int j = 0; j<c_point.size(); j++)
		{
			output_file << std::endl << num++ << " " << c_point.at(j)->getCoordX() << " " << c_point.at(j)->getCoordY() << " " << c_point.at(j)->getCoordZ();
			keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j)->getCoordX() << setw(16) << c_point.at(j)->getCoordY() << setw(16) << c_point.at(j)->getCoordZ();
		}
		output_file.close();
		if (k_file)
		{
			keyword_file << std::endl << "*END";
			keyword_file.close();
		}

		c_point.clear();



	}


}


void write_delaunay_input_file_3(string filename, bool k_file, std::vector<Node> all_cont)
{
	char fname[512];
	strcpy(fname, filename.c_str());
	char *pch;
	pch = strtok(fname, ".");
	string delaunay_file = string(pch) + ".node";
	string key_file = string(pch) + ".k";


	int num = 0;
	vector<Node> c_point;
	std::vector<Contour*> cont_vec;
	for (int k = 0; k < all_cont.size(); k++){
		c_point.push_back(all_cont.at(k));
	}

	if (c_point.size() != 0)
	{
		ofstream output_file(delaunay_file);
		output_file.precision(12);
		ofstream keyword_file;
		int knum = 1;;
		if (k_file)
		{
			keyword_file.open(key_file);
			keyword_file << "*NODE";
		}

		output_file << c_point.size();
		for (int j = 0; j<c_point.size(); j++)
		{
			output_file << std::endl << num++ << " " << c_point.at(j).getCoordX() << " " << c_point.at(j).getCoordY() << " " << c_point.at(j).getCoordZ();
			keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j).getCoordX() << setw(16) << c_point.at(j).getCoordY() << setw(16) << c_point.at(j).getCoordZ();
		}
		output_file.close();
		if (k_file)
		{
			keyword_file << std::endl << "*END";
			keyword_file.close();
		}

		//		c_point.clear();

		ifstream data(delaunay_file);
		const int MAXLEN = 512;
		char line[MAXLEN];
		data.getline(line, MAXLEN, '\n');
		int nid;
		double x, y, z;
		/*		while (!data.eof())
		{
		data.getline(line, MAXLEN, '\n');
		istringstream iss_line(line);
		Id node_id;
		iss_line >> node_id >> x >> y >> z;
		Node* a = fem.get<Node>(nid);
		point a(x, y, z, nid);
		c_point.push_back(a);
		}
		data.close();
		*/
		for (int i = 0; i<c_point.size(); i++)
		{
			for (int j = i + 1; j<c_point.size(); j++)
			{
				if (c_point[i].getCoordX() == c_point[j].getCoordX())
				{
					if (c_point[i].getCoordY() == c_point[j].getCoordY())
					{
						if (c_point[i].getCoordZ() == c_point[j].getCoordZ())
						{
							c_point.erase(c_point.begin() + i);
							i--;
							j--;
							break;
						}
					}
				}
			}
		}
		num = 0;
		ofstream data1(delaunay_file);
		data1.precision(12);
		data1 << c_point.size();
		for (int i = 0; i<c_point.size(); i++)
		{
			Node a = c_point.at(i);
			data1 << std::endl << num++ << " " << a.getCoordX() << " " << a.getCoordY() << " " << a.getCoordZ();
		}
		data1.close();


	}


}



void write_delaunay_input_file_2(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours, std::vector<Node> all_bones)
{
	char fname[512];
	strcpy(fname, filename.c_str());
	char *pch;
	pch = strtok(fname, ".");
	string delaunay_file = string(pch) + ".node";
	string key_file = string(pch) + ".k";


	int num = 0;
	std::vector<Node> c_point;
	std::vector<Contour*> cont_vec;
	if (modify){
		for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
			for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
				for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->final_contour_points.size(); k++){
					c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->final_contour_points.at(k));
				}
			}
		}
	}
	else{
		for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
			for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
				for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->initial_contour_points.size(); k++){
					c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->initial_contour_points.at(k));
				}
			}
		}
	}

	for (std::vector<Node>::iterator it = all_bones.begin(); it != all_bones.end(); ++it) {
		c_point.push_back(*it);
	}

	if (c_point.size() != 0)
	{
		
		std::ofstream output_file(delaunay_file);
		output_file.precision(12);
		std::ofstream keyword_file;
		int knum = 1;;
		if (k_file)
		{
			keyword_file.open(key_file);
			keyword_file << "*NODE";
		}

		output_file << c_point.size();
		for (int j = 0; j<c_point.size(); j++)
		{
			output_file << std::endl << num++ << " " << c_point.at(j).getCoordX() << " " << c_point.at(j).getCoordY() << " " << c_point.at(j).getCoordZ();
			keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j).getCoordX() << setw(16) << c_point.at(j).getCoordY() << setw(16) << c_point.at(j).getCoordZ();
		}
		output_file.close();
		if (k_file)
		{
			keyword_file << std::endl << "*END";
			keyword_file.close();
		}

		//		c_point.clear();

		ifstream data(delaunay_file);
		const int MAXLEN = 512;
		char line[MAXLEN];
		data.getline(line, MAXLEN, '\n');
		int nid;
		double x, y, z;
		/*		while (!data.eof())
		{
		data.getline(line, MAXLEN, '\n');
		istringstream iss_line(line);
		Id node_id;
		iss_line >> node_id >> x >> y >> z;
		Node* a = fem.get<Node>(nid);
		point a(x, y, z, nid);
		c_point.push_back(a);
		}
		data.close();
		*/
		for (int i = 0; i<c_point.size(); i++)
		{
			for (int j = i + 1; j<c_point.size(); j++)
			{
				if (c_point[i].getCoordX() == c_point[j].getCoordX())
				{
					if (c_point[i].getCoordY() == c_point[j].getCoordY())
					{
						if (c_point[i].getCoordZ() == c_point[j].getCoordZ())
						{
							c_point.erase(c_point.begin() + i);
							i--;
							j--;
							break;
						}
					}
				}
			}
		}
		num = 0;
		std::ofstream data1(delaunay_file);
		data1.precision(12);
		data1 << c_point.size();
		for (int i = 0; i<c_point.size(); i++)
		{
			Node a = c_point.at(i);
			data1 << std::endl << num++ << " " << a.getCoordX() << " " << a.getCoordY() << " " << a.getCoordZ();
		}
		data1.close();
		output_file.close();
		keyword_file.close();


	}


	cont_vec.clear();
	c_point.clear();
}

void write_delaunay_input_file_1(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours, std::vector<Node*> all_bones)
{
	char fname[512];
	strcpy(fname, filename.c_str());
	char *pch;
	pch = strtok(fname, ".");
	string delaunay_file = string(pch) + ".node";
	string key_file = string(pch) + ".k";


	int num = 0;
	vector<Node*> c_point;
	std::vector<Contour*> cont_vec;
	if (modify){
		for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
			for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
				if (m_hbm_contours->full_body.at(i).size() == 0){
					for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
						c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
					}
				}
				else{
					for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.size(); k++){
						c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.at(k));
					}
				}
			}
		}
	}
	else{
		for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
			for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
				for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
					c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
				}
			}
		}
	}

	for (std::vector<Node*>::iterator it = all_bones.begin(); it != all_bones.end(); ++it) {
		c_point.push_back(*it);
	}

	if (c_point.size() != 0)
	{
		ofstream output_file(delaunay_file);
		output_file.precision(12);
		ofstream keyword_file;
		int knum = 1;;
		if (k_file)
		{
			keyword_file.open(key_file);
			keyword_file << "*NODE";
		}

		output_file << c_point.size();
		for (int j = 0; j<c_point.size(); j++)
		{
			output_file << std::endl << num++ << " " << c_point.at(j)->getCoordX() << " " << c_point.at(j)->getCoordY() << " " << c_point.at(j)->getCoordZ();
			keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j)->getCoordX() << setw(16) << c_point.at(j)->getCoordY() << setw(16) << c_point.at(j)->getCoordZ();
		}
		output_file.close();
		if (k_file)
		{
			keyword_file << std::endl << "*END";
			keyword_file.close();
		}

//		c_point.clear();

		ifstream data(delaunay_file);
		const int MAXLEN = 512;
		char line[MAXLEN];
		data.getline(line, MAXLEN, '\n');
		int nid;
		double x, y, z;
/*		while (!data.eof())
		{
			data.getline(line, MAXLEN, '\n');
			istringstream iss_line(line);
			Id node_id;
			iss_line >> node_id >> x >> y >> z;
			Node* a = fem.get<Node>(nid);
			point a(x, y, z, nid);
			c_point.push_back(a);
		}
		data.close();
*/
		for (int i = 0; i<c_point.size(); i++)
		{
			for (int j = i + 1; j<c_point.size(); j++)
			{
				if (c_point[i]->getCoordX() == c_point[j]->getCoordX())
				{
					if (c_point[i]->getCoordY() == c_point[j]->getCoordY())
					{
						if (c_point[i]->getCoordZ() == c_point[j]->getCoordZ())
						{
							c_point.erase(c_point.begin() + i);
							i--;
							j--;
							break;
						}
					}
				}
			}
		}
		num = 0;
		ofstream data1(delaunay_file);
		data1.precision(12);
		data1 << c_point.size();
		for (int i = 0; i<c_point.size(); i++)
		{
			Node* a = c_point.at(i);
			data1 << std::endl << num++ << " " << a->getCoordX() << " " << a->getCoordY() << " " << a->getCoordZ();
		}
		data1.close();


	}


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
void delaunayTetGen(string fileName)
{
	string command("TetGen.exe ");
	command += fileName;
	ofstream data("Command.txt");
	data << command << endl;
	data.close();
	system(command.c_str());
}

void readTetNodeListFile(string node_fileName, std::map<Id, int>* hash_tet_node, std::vector<Node*>* tet_node_list){
	const int MAXLEN = 512;
	char line[MAXLEN];
	ifstream node_file(node_fileName);
	//ofstream data("tet_nodes.txt");
	node_file.getline(line, MAXLEN, '\n');
	int number_of_nodes;
	istringstream iss_line(line);
	iss_line >> number_of_nodes;

	int nodeid;
	Id newid;
	double x, y, z;
	std::vector<Node*> tnl;
	std::map<Id, int> htn;
	for (int i = 0; i<number_of_nodes; i++)
	{
		node_file.getline(line, MAXLEN, '\n');
		istringstream iss_line(line);

		iss_line >> nodeid >> x >> y >> z;
		//data << node_id << "\t" << x << "\t" << y << "\t" << z << endl;
		newid = Node::getIdfromIdFormat(IdFormat("delaunay_mapping", nodeid));
		Node* newnode = new Node(newid, x, y, z);
		tnl.push_back(newnode);
		htn.insert((pair<Id, int>(newid, i)));
	}
	std::cout << "tet_node_list" << tet_node_list->size() << std::endl;
	std::cout << "hash_tet_node" << hash_tet_node->size() << std::endl;
	std::cout << "tnl" << tnl.size() << std::endl;
	std::cout << "htn" << htn.size() << std::endl;

	*tet_node_list = tnl;
	*hash_tet_node = htn;

	node_file.close();
	//data.close();
}


void readTetListFile(string fileName, std::vector<tet_element>* tet_list, std::map<Id, int>* hash_tet, std::vector<Node*>* tet_node_list, std::map<Id, int>* hash_tet_node , int calc_volume = 0){
	const int MAXLEN = 512;
	char line[MAXLEN];
	cout << "1";
	std::ifstream input_file(fileName);
	//ofstream data("volume.txt");
	cout << "2";
	input_file.getline(line, MAXLEN, '\n');
	cout << "3";
	int number_of_tets;
	cout << "4";
	istringstream iss_line(line);
	cout << "5";
	iss_line >> number_of_tets;
//	std::map<int, int> ht;
	cout << "6";
	int tet_id, a, b, c, d;
	std::vector<int> vertices;
	cout << "7";
//	std::vector<tet_element> tl;
	for (int i = 0; i<number_of_tets; i++)
	{
		cout << "8";
		input_file.getline(line, MAXLEN, '\n');
		std::istringstream iss_line(line);
		cout << "9";
		iss_line >> tet_id >> a >> b >> c >> d;
		cout << "1";
		vertices.push_back(a);
		vertices.push_back(b);
		vertices.push_back(c);
		vertices.push_back(d);
		cout << "12";
		tet_element new_tet(tet_id, vertices);
		vertices.clear();
		cout << "13";
		tet_list->push_back(new_tet);
		//data << new_tet.volume << endl;
		cout << "15";
		hash_tet->insert(pair<int, int>(tet_list->at(i).id_label, i));
		cout << "16";
	}
//	*hash_tet = ht;
	cout << "17";
	input_file.close();
	//data.close();
}




};

	
	}

}
#endif

