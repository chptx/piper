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

#include "hbm/FEModel.h"
#include "Plane.h"


using namespace std;


namespace piper {
	namespace hbm {

// -------------------------------- contour types --------------------------------
		static int max_contour_node_id = 1;
class circle
{
protected:

	Node* centre; // Centre point
	
	double R1, R2; // Two Radii
	
	Plane* circle_plane; // plane in which circle lies
	
	Frame* lcs; // Local Co-ordinate system  //Frame*

public:
	circle(); // Default constructor
	circle(Node* centre_point, Plane* plane, const Frame* lcs, const double& R1);	// construct a circle (represented as ellipse with R1 == R2)
	circle(Node* centre_point, Plane* plane, const Frame* lcs, const double& R1, const double& R2);	// construct an ellipse
	
	double get_R1(){ return R1;};
	double get_R2(){ return R2; };
	Node* get_centre(){ return centre; };
	void set_centre(Nodecoord xyz){ centre->setCoord(xyz); };
	Plane* get_circle_plane(){ return circle_plane; }; 
	Frame* get_lcs(){ return lcs; };
	void set_circle_plane(const Plane* plane){ circle_plane = const_cast<Plane*>(plane); };
	void set_lcs(const Frame* frame){ lcs = const_cast<Frame*>(frame); };
};

class polyline
{
protected:
	vector<Node*> Pi; // Set of points

public:
	polyline(); // Default constructor
	polyline(const vector<Node*>& pi);
	vector<Node*> get_Pi(){ return Pi; };
};

class spline_base
{
protected:
	
	vector<Node*> Pi;    // Interpolation / approximation Points
	
	vector<double> Ui; 
	
	vector<Node*> Ci;   // Control points

	vector<Node*> Si;  // Sampled points on the spline

	enum spline_type { CUBIC_INTERP, PIECEWISE_CUBIC };

	enum spline_type type;

public:

	spline_base(); // Default constructor;

	spline_base(enum spline_type spline_type, const vector<Node*>& pi, const vector<double>& ui);

	virtual ~spline_base();

	void generate_cubic_spline_SPs(int num);

	enum spline_type get_type() { return type; };
	
	vector<Node*> get_Pi(){ return Pi; };    // Interpolation / approximation Points
	
	vector<double> get_Ui(){ return Ui; }; 
	
	vector<Node*> get_Ci(){ return Ci; };   // Control points

	vector<Node*> get_Si(){ return Si; };

};

class cubic_interp_spline : public spline_base
{
public:
	cubic_interp_spline();
	cubic_interp_spline(const vector< Node* >& pi, const vector<double>& ui);

};

class piecewise_cubic_spline : public spline_base
{

protected:
	
	vector<Node*> section_points;

public:
	piecewise_cubic_spline();
	piecewise_cubic_spline(const vector<Node*>& pi, const vector<double>& ui);
	vector<Node*> get_section_points(){ return section_points;};

};

class contour_base : public MeshComponentIdName< VId>, public IdGenerator<contour_base>
{

protected:
	int id;					// ID of contour

	static int max_id;
	
	int sequence_no;		// Index in a particular set of vector<contour_base*>.

	int body_region;       // No to identify to which body region contour belongs
	
	Plane* plane;			// plane on which contour is defined
	
	Frame* lcs;		// Local Co-ordinate system
		
	vector<Node*> contour_points;   // vector of all contour points
	
	vector<Node*> modified_contour_points;

	Node* centroid, *modified_centroid; // Centroid of all contour points

	int no_of_desired_points; 

	enum contour_type_t { CIRCLE_CONTOUR, POLYLINE_CONTOUR, CUBIC_INTERP_SPLINE_CONTOUR, PIECEWISE_CUBIC_SPLINE_CONTOUR };

	enum contour_type_t contour_type;

	
public:
	
	contour_base(int id, int sequence_no, enum contour_type_t Type); // Constructor

	contour_base(int id, int sequence_no, enum contour_type_t Type, const vector<Node*>& contour_nodes); // Constructor
	contour_base();

	virtual void generate_contour(const vector<Node*>&) = 0;
	virtual void centroid_calculation();

	int get_id(){ return id; };	

	int get_max_id(){ return max_id; };

	int get_sequence_no(){ return sequence_no; };		

	int get_body_region(){ return body_region; };       
	
	Plane* get_plane(){ return plane; };			
	
	Frame* get_lcs(){ return lcs; };		
		
	vector<Node*> get_contour_points(){ return contour_points; };  
	
	vector<Node*> get_modified_contour_points(){ return modified_contour_points; };

	Node* get_centroid(){ return centroid; };
	Node * get_modified_centroid(){ return modified_centroid; }; 

	int get_no_of_desired_points(){ return no_of_desired_points; }; 

	enum contour_type_t get_contour_type(){ return contour_type; };

	void set_body_region(int region){ body_region = region; };

	void set_max_id(int id){ if(max_id<id){ max_id = id;}; };

	void set_plane(const Plane * plane1){ plane = const_cast<Plane*>(plane1); };

	void set_lcs(const Frame * frame){ lcs = const_cast<Frame*>(frame);};

	void set_sequence_no(int num){ sequence_no = num; };

	void set_centroid(const Node * cent){ centroid = const_cast<Node*>(cent); };

	void set_modified_centroid(const Node * cent){ modified_centroid = const_cast<Node*>(cent); };

	void set_no_of_desired_points(int num){ no_of_desired_points = num; };
	
	// -------------- Contour Transformation Functions --------------
	void enlarge_contour(double del);
	virtual void translate_contour(Node *a, Node *b, double translate_distance);
	
	static int get_next_id();

	bool operator< (contour_base&);		// less-than comparison operator overload
											// to enable sorting of vector<contour_base_t> by sequence number
	virtual ~contour_base();
	
};

class Contours : public MeshComponentContainer< contour_base > {

public:
	Contours(): MeshComponentContainer< contour_base >( "Contours")  {};
	
};


class circle_contour : public contour_base
{

protected:
	circle c, c_modified;
	
public:
	circle_contour(int id, int sequence_no, const vector<Node*>& contour_points, const circle&); // Constructor
	circle_contour(int id, int sequence_no, const circle&);
	virtual void generate_contour(const vector<Node*>&);
	void generate_circle(bool modify=false);
	circle_contour();
	circle get_c(){ return c;};
	circle get_c_modified(){ return c_modified;};
	virtual void translate_contour(Node *a, Node *b, double translate_distance);
	
};

class polyline_contour : public contour_base
{

protected:	polyline p, p_modified;

public:
	polyline_contour(int id, int sequence_no, const vector<Node*>& contour_points, const polyline&); // Constructor
	polyline_contour(int id, int sequence_no, const polyline&);
	polyline_contour();
	void add_point(Node*);
	void add_point_vec(const vector<Node*>&);
	void set_p_modified(const polyline&);

	virtual void generate_contour(const vector<Node*>&);
	
	polyline get_p(){ return p;};
	polyline get_p_modified(){ return p_modified;};
	//virtual void translate_contour(Node *a, Node *b, double translate_distance);


};

class cubic_interp_spline_contour : public contour_base
{
protected:	cubic_interp_spline s, s_modified;

public:

	cubic_interp_spline_contour(int id, int sequence_no, const cubic_interp_spline&); // Constructor
	cubic_interp_spline_contour();
	cubic_interp_spline_contour(int id, int sequence_no, const vector<Node*>& contour_points, const cubic_interp_spline&); // Constructor
	cubic_interp_spline_contour(int id, int sequence_no, const cubic_interp_spline& cubic_spline, int num);

	virtual void generate_contour(const vector<Node*>&);

	cubic_interp_spline get_s(){ return s;};
	cubic_interp_spline get_s_modified(){ return s_modified;};
	//virtual void translate_contour(Node *a, Node *b, double translate_distance);
};

class piecewise_cubic_spline_contour : public contour_base
{
protected:
	piecewise_cubic_spline s, s_modified;

public:
	piecewise_cubic_spline_contour(int id, int sequence_no, const vector<Node*>& contour_points, const piecewise_cubic_spline&); // Constructor
	piecewise_cubic_spline_contour();
	virtual void generate_contour(const vector<Node*>&);

	piecewise_cubic_spline get_s(){ return s;};
	piecewise_cubic_spline get_s_modified(){ return s_modified;};
	//virtual void translate_contour(Node *a, Node *b, double translate_distance);
};

class HBM_contours
{

public:
	vector<contour_base*>	Right_Foot;                   // body_region = 1
	vector<contour_base*>	Left_Foot;					  // body_region = 2
	vector<contour_base*>	Right_Ankle_to_Calf;		  // body_region = 3
	vector<contour_base*>	Left_Ankle_to_Calf;			  // body_region = 4
	vector<contour_base*>	Right_Knee_lower;			  // body_region = 5
	vector<contour_base*>	Left_Knee_lower;			  // body_region = 6
	vector<contour_base*>	Right_Knee_upper;			  // body_region = 7
	vector<contour_base*>	Left_Knee_upper;			  // body_region = 8
	vector<contour_base*>	Right_Thigh;				  // body_region = 9
	vector<contour_base*>	Left_Thigh;					  // body_region = 10
	vector<contour_base*>	Hip;						  // body_region = 11
	vector<contour_base*>	Abdomen;					  // body_region = 12
	vector<contour_base*>	Thorax;						  // body_region = 13
	vector<contour_base*>	Neck;						  // body_region = 14
	vector<contour_base*>	Head;						  // body_region = 15
	vector<contour_base*>	Right_Palm;					  // body_region = 16
	vector<contour_base*>	Left_Palm;					  // body_region = 17
	vector<contour_base*>	Right_Forearm;				  // body_region = 18
	vector<contour_base*>	Left_Forearm;				  // body_region = 19
	vector<contour_base*>	Right_Elbow_lower;			  // body_region = 20
	vector<contour_base*>	Left_Elbow_lower;			  // body_region = 21
	vector<contour_base*>	Right_Elbow_upper;			  // body_region = 22
	vector<contour_base*>	Left_Elbow_upper;			  // body_region = 23
	vector<contour_base*>	Right_Biceps;				  // body_region = 24
	vector<contour_base*>	Left_Biceps;				  // body_region = 25
	vector<contour_base*>	Right_biceps_to_shoulder;	  // body_region = 26
	vector<contour_base*>	Left_biceps_to_shoulder;	  // body_region = 27
	vector<contour_base*>	Hip_right;   				  // body_region = 28
	vector<contour_base*>	Hip_left;   				  // body_region = 29
	vector<contour_base*>	Keypoints;   				  // body_region = 30
	vector<contour_base*>	Right_Abdomen;   		      // body_region = 31
	vector<contour_base*>	Left_Abdomen;   			  // body_region = 32
	vector<contour_base*>	Right_Thorax;   			  // body_region = 33
	vector<contour_base*>	Left_Thorax;   				  // body_region = 34
		
	vector<vector<contour_base*>> full_body;

	static bool sequencing(contour_base* a, contour_base* b){
		return (a->get_sequence_no() < b->get_sequence_no());
	};
	
	void sort_all();
	void clear();
	
};
	
	}

}
#endif

