#ifndef PIPER_HBM_write_delaunay_H
#define PIPER_HBM_write_delaunay_H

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
#include "repositioning.h"
#include "repoconst.h"
#include "Plane.h"
#include "PlanePoint.h"
#include "Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include "Plane.h"
#include "ModCoord.h"
#include "Contour.h"

using namespace std;


namespace piper {
	namespace hbm {
		class write_delaunay{
			public:
				void write_delaunay_input_file(string filename, vector<int> regions, bool k_file, bool modify)
				{
					std::ofstream aditya("aditya.txt");
					aditya << "hello" << std::endl;
					aditya << "hi";
					char fname[512];
					strcpy(fname, filename.c_str());
					char *pch;
					pch = strtok(fname,".");
					string delaunay_file = string(pch)+".node";
					string key_file = string(pch)+".k";

	
					int num=0;
					vector<Node*> c_point;
					HBM_contours hbm_cont;
					std::vector<Contour*> cont_vec;
					
					for (int i = 0; i < hbm_cont.full_body.size(); i++){
						for (int j = 0; j < hbm_cont.full_body.at(i).size(); j++){
							for (int k = 0; k < hbm_cont.full_body.at(i).at(j)->contour_points.size(); k++){
								c_point.push_back(hbm_cont.full_body.at(i).at(j)->contour_points.at(k));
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
							keyword_file << "*NODE" << std::endl;
						}

						output_file << c_point.size();
						for(int j=0; j<c_point.size(); j++)
						{
							output_file << num++ << " " << c_point.at(j)->getCoordX() << " " << c_point.at(j)->getCoordY() << " " << c_point.at(j)->getCoordZ() << std::endl;
							keyword_file << setw(8) << knum++ << setw(16) << c_point.at(j)->getCoordX() << setw(16) << c_point.at(j)->getCoordY() << setw(16) << c_point.at(j)->getCoordZ() << std::endl;
						}
						output_file.close();
						if(k_file)
						{
							keyword_file << "*END";
							keyword_file.close();
						}

						c_point.clear();



					}
	

				}
		};
	
	}

}
#endif

