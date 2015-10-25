#ifndef PIPER_HBM_Plane_H
#define PIPER_HBM_Plane_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif



#include "MeshComponentContainer.h"
#include "Node.h"
#include "Frame.h"
#include <vector>

namespace piper {
	namespace hbm {

		
		/**********************        Aditya         ******************/



		class Plane  {		
		public:

			Plane() {};
			Plane( int pid) {};
	            
		    Plane(const int pid, Node* n1, Node* n2, Node* n3);
			Plane(std::string const& name);
			

			// ------------- utlities --------------
            HBM_EXPORT void setPlanePoints(Node* n1 , Node* n2, Node* n3);
			HBM_EXPORT double& getPontA();






						/**********************        Aditya         ******************/



			int plane_id;
			void read_plane(std::string file );
			static int max_id;

			mutable int id;


			double a, b, c, d;		// coefficients of Plane equation "ax + by + cz + d = 0"
			Node* p1, *p2, *p3, *p4;
			Node* disp_p1, *disp_p2, *disp_p3, *disp_p4;

		

		
			static int get_next_id();

			void set_id(int) const;

			void set_max_id(int id){ if(max_id<id){ max_id = id;}; };

			//void set_base_cs(const coord_system_t&);

			std::vector<Node*> get_3points(){
					std::vector<Node*> points;
					points.push_back(p1);
					points.push_back(p2);
					points.push_back(p3);

					return points;
				}
				
			
		};


	}
}
#endif
