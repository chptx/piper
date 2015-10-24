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
//#include "MathHelper.h"
#include <vector>

namespace piper {
	namespace hbm {

		
		/**********************        Aditya         ******************/


		class Contour  {	

			

			
		public:
			int contid;		// ID of contour

//	static int max_id;
	
	int sequence_no;		// Index in a particular set of vector<Contour*>.

	int body_region;       // No to identify to which body region contour belongs
	
	int planeid;			// plane on which contour is defined
	
	int lcsid;		// Local Co-ordinate system
		
	std::vector<Node*> contour_points;   // vector of all contour points
	
	std::vector<Node*> modified_contour_points;

    std::vector<Node*> spline_points;

	std::vector<double> spline_u;

	int no_of_desired_points; 

	enum contour_type_t { CIRCLE_CONTOUR, POLYLINE_CONTOUR, CUBIC_INTERP_SPLINE_CONTOUR, PIECEWISE_CUBIC_SPLINE_CONTOUR };

	enum contour_type_t contour_type;

	double raduis1;

	double radius2;

	Node* centre;

	Contour(){};
	
	Contour(int , int , int , int , int  , std::vector<Node*> *   );
	Contour(int , int , int , int , int  , std::vector<Node*> * , std::vector<double>* , int  );
	Contour(int , int , int , Node* , int  , double , double , int   );

	
	void generate_contour(const std::vector<Node*>&);
	
	int get_id(){ return contid; };	

	//int get_max_id(){ return max_id; };

	int get_sequence_no(){ return sequence_no; };		

	int& get_body_region(){ return body_region; };       
	
	int get_planeid(){ return planeid; };			
	
	int get_lcsid(){ return lcsid; };		
		
	std::vector<Node*> get_contour_points(){ return contour_points; };  
	
	std::vector<Node*> get_modified_contour_points(){ return modified_contour_points; };

	
	int get_no_of_desired_points(){ return no_of_desired_points; }; 

	enum contour_type_t get_contour_type(){ return contour_type; };

	void set_body_region(int region){ body_region = region; };

	//void set_max_id(int id){ if(max_id<id){ max_id = id;}; };

	void set_planeid(const int pid){ planeid = pid; };

	void set_lcs(const int lid){ lcsid = lid;};

	void set_sequence_no(int num){ sequence_no = num; };



	void set_no_of_desired_points(int num){ no_of_desired_points = num; };
	



			

		};



class HBM_contours
{

public:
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
		
	std::vector<std::vector<Contour*>> full_body;

	static bool sequencing(Contour* a, Contour* b){
		return (a->get_sequence_no() < b->get_sequence_no());
	};
	
	void HBM_contours::sort_all()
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

		void HBM_contours::clear()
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

	}
	
	
}

#endif