#ifndef CONTOUR_H
#define CONTOUR_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif



#include "Node.h"
#include "Frame.h"
#include <vector>

namespace piper {
	namespace hbm {

		
	
	
/*		Contours : set of points
		can vbe made through :
		1) Polyline : contours made up of a set of points so here the points are already known and we don't have to compute them 
		2) Splinec : points on a spline , the u ratio and the no of desired points
		3) Circle : points on a circle , just need to know the radius1 , radius 2 and no of desired points and you can generate the contour points.

*/






/*
	class Plane_r {
		//private:
public:
	static int max_id;

	mutable int id;

	double a, b, c, d;		// coefficients of plane equation "ax + by + cz + d = 0"
	Node p1, p2, p3, p4;

	//coord_system_t cs_base;



public:

	Plane_r();

	Plane_r(double a, double b, double c, double d);		// construct plane_t with specified coefficients

	Plane_r(double x1, double y1, double z1,
			double x2, double y2, double z2,
			double x3, double y3, double z3);						// construct plane_t passing through specified 3 points

	Plane_r(const Node& p1, Node& p2, const Node& p3);		// construct plane_t passing through specified 3 points
	//plane_t(const point& p1, const point& p2, const point& p3, const point& p4);		// construct plane_t passing through specified 4 points

	Plane_r(double px, double py, double pz,				// construct plane_t passing through specified point p
			double nx, double ny, double nz);				// and with specified normal vector n

	static int get_next_id();

	void set_id(int) const;

	//void set_base_cs(const coord_system_t&);

	void translate(double, double, double);

//	void translate(double, double, double, const coord_system_t&);

	void rotateX(double);
	void rotateY(double);
	void rotateZ(double);

//	void rotateX(double, const coord_system_t&);
//	void rotateY(double, const coord_system_t&);
//	void rotateZ(double, const coord_system_t&);

	void transform(const double*);		// apply to this plane_t the 3D transformation
										// specified by 4x4 (homogenous) matrix in argument buffer (row-major)
	
//	double distance(const point&) const;
//	point projection(const point&) const;
	bool on_positive_side(double, double, double) const;

//	point_t ray_intersection(const point_t& P1, const point_t& P2) const;		// compute point of intersection of ray (P2 - P1)
																				// and plane and return
//	void generate_disp_quad();	// generate a 4-point quad for visual representation of plane from 3 plane points
//	void oglDraw(const COpenGLControl*) const;

//	operator CString() const;			// get a descriptive CString to be used e.g. populating corresponding entry in CToolboxDialog

	vector<Node> Plane_r::get_3points(); // Get the three points (p1, p2 and p3)
	};

	
	*/
	
	class Contour  {	

			public:

				//Constructor
				Contour(){};       // constructor
				Contour(int , int , int , int , int  , std::vector<Node*> *   );     // constructor1
				Contour(int , int , int , int , int  , std::vector<Node*> * , std::vector<double>* , int  );  //constructor2
				Contour(int , int , int , Node* , int  , double , double , int   );  //constructor3
				//Constructor

				//Basic member variables
				int contid;		// ID of contour

				int sequence_no;		// Index in a particular set of vector<Contour*>.

				int body_region;       // No to identify to which body region contour belongs
	
				int planeid;			// plane on which contour is defined
	
				int lcsid;		// Local Co-ordinate system
		
				std::vector<Node*> contour_points;   // vector of all contour points
				std::vector<Node> initial_contour_points;   // vector of all contour points
				std::vector<Node> final_contour_points;   // vector of all contour points

				std::vector<Node> contour_points_d;   // vector of all contour points
	
				std::vector<Node*> modified_contour_points;   // vector of modified contour points

				std::vector<Node*> spline_points;           // vectorn of contour points from spline

				std::vector<double> spline_u;                   // vector of four u points while reading the contour_input.txt

				int no_of_desired_points;                     // total desired points we want on the contours

				enum contour_type_t { CIRCLE_CONTOUR, POLYLINE_CONTOUR, CUBIC_INTERP_SPLINE_CONTOUR, PIECEWISE_CUBIC_SPLINE_CONTOUR };  // enum type to tell which type of contour is this

				enum contour_type_t contour_type;       

				double radius1;       // radius for circle contour

				double radius2;         // radius for circle contour

				Node* centre;            // centre for circle contour 
								
				Node centroid;

				Node modified_centroid;
				// Basic member functions
				void generate_contour(const std::vector<Node*>&);

				Node centroid_calculation(){

					double x = 0;
					double y = 0;
					double z = 0;
					centroid.setCoord(x, y, z);

					for (int i = 0; i<contour_points.size(); i++)
					{
						x = centroid.getCoordX() + contour_points.at(i)->getCoordX();
						y = centroid.getCoordY() + contour_points.at(i)->getCoordY();
						z = centroid.getCoordZ() + contour_points.at(i)->getCoordZ();
						centroid.setCoord(x, y, z);
					}
					x = centroid.getCoordX() / contour_points.size();
					y = centroid.getCoordY() / contour_points.size();
					z = centroid.getCoordZ() / contour_points.size();
					centroid.setCoord(x, y, z);
					modified_centroid = centroid;
					return centroid;
				}

				
				std::vector<Node*> enlarge_contour(std::vector<Node*> con_pts, double del)
				{
					double x, y, z;
					for (int i = 0; i<con_pts.size(); i++)
					{
							x = (con_pts.at(i)->getCoordX() - centroid.getCoordX())*del + centroid.getCoordX();
							y = (con_pts.at(i)->getCoordY() - centroid.getCoordY())*del + centroid.getCoordY();
							z = (con_pts.at(i)->getCoordZ() - centroid.getCoordZ())*del + centroid.getCoordZ();
							con_pts.at(i)->setCoord(x, y, z);
					}
					return con_pts;
				}



				int get_id(){ return contid; };	  // get the unique contour id

				//int get_max_id(){ return max_id; };

				int get_sequence_no(){ return sequence_no; };		// get the sequence no of contour in the body region

				int& get_body_region(){ return body_region; };       // thye body region to which the contour belongs
	
				int get_planeid(){ return planeid; };			// get the plane id 
	
				int get_lcsid(){ return lcsid; };		// get the local coordinate system id
		
				std::vector<Node*> get_contour_points(){ return contour_points; };         // get the vector points
	
				std::vector<Node*> get_modified_contour_points(){ return modified_contour_points; };   // get the modified contour points

	
				int get_no_of_desired_points(){ return no_of_desired_points; };     // get the no of desired points for a given contour

				enum contour_type_t get_contour_type(){ return contour_type; };   // get the contour type

				void set_body_region(int region){ body_region = region; };    // set the body region

				void set_planeid(const int pid){ planeid = pid; };

				void set_lcs(const int lid){ lcsid = lid;};

				void set_sequence_no(int num){ sequence_no = num; };

				void set_no_of_desired_points(int num){ no_of_desired_points = num; };

				std::vector<Node> get_contour_points_d(){ return contour_points_d; };         // get the vector points

		};


// A Class which will help store contours in respective body region so that we can select the contours on the basis of body region
class HBM_contours
{

public:
	std::vector<Contour*> right_hand_palm, left_hand_palm, left_elbow_back, right_elbow_back;
	std::vector<Contour*> right_hand_arm, right_elbow_front, right_hand_forearm, right_thorax_lower, right_hand_arm_upper, right_thorax_upper;
	std::vector<Contour*> left_hand_arm, left_elbow_front, left_hand_forearm, left_thorax_lower, left_hand_arm_upper, left_thorax_upper;
	std::vector<Contour*> left_leg_femur, left_leg_knee, left_leg_tibia, right_leg_femur, right_leg_knee, right_leg_tibia;

	std::vector<Contour*>	Right_Foot;                   // body_region = 1
	std::vector<Contour*>	Left_Foot;					  // body_region = 2
	std::vector<Contour*>	Right_Ankle_to_Calf;		  // body_region = 3
	std::vector<Contour*>	Left_Ankle_to_Calf;			  // body_region = 4
	std::vector<Contour*>	Right_Knee_lower;			  // body_region = 5
	std::vector<Contour*>	Left_Knee_lower;			  // body_region = 6
	std::vector<Contour*>	Right_Knee_upper;			  // body_region = 7
	std::vector<Contour*>	Left_Knee_upper;			  // body_region = 8
	std::vector<Contour*>	Right_Thigh;				  // body_region = 9
	std::vector<Contour*>	Left_Thigh;					  // body_region = 10
	std::vector<Contour*>	Hip;						  // body_region = 11
	std::vector<Contour*>	Abdomen;					  // body_region = 12
	std::vector<Contour*>	Thorax;						  // body_region = 13
	std::vector<Contour*>	Neck;						  // body_region = 14
	std::vector<Contour*>	Head;						  // body_region = 15
	std::vector<Contour*>	Right_Palm;					  // body_region = 16
	std::vector<Contour*>	Left_Palm;					  // body_region = 17
	std::vector<Contour*>	Right_Forearm;				  // body_region = 18
	std::vector<Contour*>	Left_Forearm;				  // body_region = 19
	std::vector<Contour*>	Right_Elbow_lower;			  // body_region = 20
	std::vector<Contour*>	Left_Elbow_lower;			  // body_region = 21
	std::vector<Contour*>	Right_Elbow_upper;			  // body_region = 22
	std::vector<Contour*>	Left_Elbow_upper;			  // body_region = 23
	std::vector<Contour*>	Right_Biceps;				  // body_region = 24
	std::vector<Contour*>	Left_Biceps;				  // body_region = 25
	std::vector<Contour*>	Right_biceps_to_shoulder;	  // body_region = 26
	std::vector<Contour*>	Left_biceps_to_shoulder;	  // body_region = 27
	std::vector<Contour*>	Hip_right;   				  // body_region = 28
	std::vector<Contour*>	Hip_left;   				  // body_region = 29
	std::vector<Contour*>	Keypoints;   				  // body_region = 30
	std::vector<Contour*>	Right_Abdomen;   		      // body_region = 31
	std::vector<Contour*>	Left_Abdomen;   			  // body_region = 32
	std::vector<Contour*>	Right_Thorax;   			  // body_region = 33
	std::vector<Contour*>	Left_Thorax;   				  // body_region = 34
		
	std::vector<std::vector<Contour*>> full_body;         // Vector of all contour points in the Full Body 

	// For doing the sequencing of the contours in a body region
	static bool sequencing(Contour* a, Contour* b){
		return (a->get_sequence_no() < b->get_sequence_no());
	};
	
	// by sort_all all the contours in each body region we be sorted according to their body region
    void sort_all()
		{
			
			sort (Right_Foot.begin(), Right_Foot.end(), sequencing);           
			sort (Left_Foot.begin(), Left_Foot.end(), sequencing);
			sort (Right_Ankle_to_Calf.begin(), Right_Ankle_to_Calf.end(), sequencing);
			sort (Left_Ankle_to_Calf.begin(), Left_Ankle_to_Calf.end(), sequencing);
			sort (Right_Knee_lower.begin(), Right_Knee_lower.end(), sequencing);
			sort (Left_Knee_lower.begin(), Left_Knee_lower.end(), sequencing);
			sort (Right_Knee_upper.begin(), Right_Knee_upper.end(), sequencing);
			sort (Left_Knee_upper.begin(), Left_Knee_upper.end(), sequencing);
			sort (Right_Thigh.begin(), Right_Thigh.end(), sequencing);
			sort (Left_Thigh.begin(), Left_Thigh.end(), sequencing);
			sort (Hip.begin(), Hip.end(), sequencing);
			sort (Abdomen.begin(), Abdomen.end(), sequencing);
			sort (Thorax.begin(), Thorax.end(), sequencing);
			sort (Neck.begin(), Neck.end(), sequencing);
			sort (Head.begin(), Head.end(), sequencing);
			sort (Right_Palm.begin(), Right_Palm.end(), sequencing);
			sort (Left_Palm.begin(), Left_Palm.end(), sequencing);
			sort (Right_Forearm.begin(), Right_Forearm.end(), sequencing);
			sort (Left_Forearm.begin(), Left_Forearm.end(), sequencing);
			sort (Right_Elbow_lower.begin(), Right_Elbow_lower.end(), sequencing);
			sort (Left_Elbow_lower.begin(), Left_Elbow_lower.end(), sequencing);
			sort (Right_Elbow_upper.begin(), Right_Elbow_upper.end(), sequencing);
			sort (Left_Elbow_upper.begin(), Left_Elbow_upper.end(), sequencing);
			sort (Right_Biceps.begin(), Right_Biceps.end(), sequencing);
			sort (Left_Biceps.begin(), Left_Biceps.end(), sequencing);
			sort (Right_biceps_to_shoulder.begin(), Right_biceps_to_shoulder.end(), sequencing);
			sort (Left_biceps_to_shoulder.begin(), Left_biceps_to_shoulder.end(), sequencing);
			sort (Hip_right.begin(), Hip_right.end(), sequencing);
			sort (Hip_left.begin(), Hip_left.end(), sequencing);
			sort (Keypoints.begin(), Keypoints.end(), sequencing);
			sort (Right_Abdomen.begin(), Right_Abdomen.end(), sequencing);
			sort (Left_Abdomen.begin(), Left_Abdomen.end(), sequencing);
			sort (Right_Thorax.begin(), Right_Thorax.end(), sequencing);
			sort (Left_Thorax.begin(), Left_Thorax.end(), sequencing);
		
			full_body.push_back(Right_Foot);          
			full_body.push_back(Left_Foot);				
			full_body.push_back(Right_Ankle_to_Calf);		
			full_body.push_back(Left_Ankle_to_Calf);			
			full_body.push_back(Right_Knee_lower);			
			full_body.push_back(Left_Knee_lower);			
			full_body.push_back(Right_Knee_upper);			
			full_body.push_back(Left_Knee_upper);			
			full_body.push_back(Right_Thigh);				
			full_body.push_back(Left_Thigh);					
			full_body.push_back(Hip);						
			full_body.push_back(Abdomen);					
			full_body.push_back(Thorax);						
			full_body.push_back(Neck);						
			full_body.push_back(Head);						
			full_body.push_back(Right_Palm);					
			full_body.push_back(Left_Palm);					
			full_body.push_back(Right_Forearm);				
			full_body.push_back(Left_Forearm);				
			full_body.push_back(Right_Elbow_lower);			
			full_body.push_back(Left_Elbow_lower);			
			full_body.push_back(Right_Elbow_upper);			
			full_body.push_back(Left_Elbow_upper);			
			full_body.push_back(Right_Biceps);				
			full_body.push_back(Left_Biceps);				
			full_body.push_back(Right_biceps_to_shoulder);	
			full_body.push_back(Left_biceps_to_shoulder);	
			full_body.push_back(Hip_right);   				
			full_body.push_back(Hip_left);
			full_body.push_back(Keypoints);
			full_body.push_back(Right_Abdomen);
			full_body.push_back(Left_Abdomen);
			full_body.push_back(Right_Thorax);
			full_body.push_back(Left_Thorax);
				
		}

		// It will clear all the body region vectors which contain the contours  
        void clear()
		{
			full_body.clear();
			Right_Foot.clear();                 
			Left_Foot.clear();					
			Right_Ankle_to_Calf.clear();		
			Left_Ankle_to_Calf.clear();			
			Right_Knee_lower.clear();			
			Left_Knee_lower.clear();			
			Right_Knee_upper.clear();			
			Left_Knee_upper.clear();			
			Right_Thigh.clear();				
			Left_Thigh.clear();					
			Hip.clear();						
			Abdomen.clear();					
			Thorax.clear();						
			Neck.clear();						
			Head.clear();						
			Right_Palm.clear();					
			Left_Palm.clear();					
			Right_Forearm.clear();				
			Left_Forearm.clear();				
			Right_Elbow_lower.clear();			
			Left_Elbow_lower.clear();			
			Right_Elbow_upper.clear();			
			Left_Elbow_upper.clear();			
			Right_Biceps.clear();				
			Left_Biceps.clear();				
			Right_biceps_to_shoulder.clear();	
			Left_biceps_to_shoulder.clear();	
			Hip_right.clear();   				
			Hip_left.clear();   				
			Keypoints.clear();   				
			Right_Abdomen.clear();   		    
			Left_Abdomen.clear();   			
			Right_Thorax.clear();   			
			Left_Thorax.clear();   				
		}
	
};


class contour_detail
{

public:
	std::map<int, Contour*> contour_map;

};

	}
	
	
}

#endif
