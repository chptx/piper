#ifndef PIPER_HBM_structures_del_H
#define PIPER_HBM_structures_del_H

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
//#include "vectors.h"
//#include "repositioning.h"
//#include "repoconst.h"
#include "Plane.h"
#include "PlanePoint.h"
#include "Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include "Plane.h"
#include "ModCoord.h"
#include "IdGenerator.h"
#include "../../application/module/iitd/repo_consts.h"
#include "../../application/module/iitd/vector_func.h"
using namespace std;


namespace piper {
	namespace hbm {


		class point{
		public:


			//The vector list of vertices
			int point_id;
			double p_x;
			double p_y;
			double p_z;


			//Constructor
			point()
			{
			}

			point(int id, double x, double y, double z){
				point_id = id;
				p_x = x;
				p_y = y;
				p_z = z;
			}
		};
		class tet_element{
				public:

					//Id of tet
					int id_label;

					//The vector list of vertices
					vector<int> v_label;
					double volume;
	
					//Constructor
					tet_element()
						{
						}
	
					tet_element(int l, vector<int> vertices){
							int size=vertices.size();
							if(size!=4) 
							{
								cout<<"Invalid Mesh";
								exit(0);
							}
							id_label=l;

							for(int i=0;i<4;i++)
							{
								v_label.push_back(vertices[i]);
							}

					}
			};

			class volume_cordinates{
				public:
					int node_label;
					int tet_id;
					vector<double> v_ratio;
					volume_cordinates(int l, int t_id, vector<double> ratios){
						{
						int size=ratios.size();
						if(size!=4) 
						{
							cout<<"Invalid Mesh";
							exit(0);
						}
						node_label=l;
						tet_id=t_id;
						for(int i=0;i<4;i++)
						{
							v_ratio.push_back(ratios[i]);
						}
					}

					}
				};






	
	}

}
#endif

