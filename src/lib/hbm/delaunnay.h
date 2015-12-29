#ifndef PIPER_HBM_delaunay_H
#define PIPER_HBM_delaunay_H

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
#include "FEModel.h"
//#include "vectors.h"
//#include "repositioning.h"
//#include "repoconst.h"
#include "Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include "structures_del.h"
#include <math.h>
#include <algorithm>
#include <iomanip>
#include <time.h>
#include <list>
#include "../../application/module/iitd/repo_consts.h"
#include "../../application/module/iitd/processing_func.h"
#include "../../application/module/iitd/vector_func.h"
#define PI 3.1415926535897932384626433832795



using namespace std;


namespace piper {
	namespace hbm {
		using namespace std;

		class delaunay_mapping
		{

		public:
			string delaunayInputFileName = "tetGen_input.node";

			string tetNodeListInputFileName = "keypoints.1.node";
			string tetListInputFileName = "keypoints.1.ele";
			string mapNode2TetOutputFileName = "map_node_file.txt";
			string nodeListForMappingFileName = "transform_node.txt";

			string txTetNodeListInputFileName = "GHBMC_Hip_Joint_DelaunayInputTx.1.node";
			string txNodeListOutputFileName = "keypointstx.node";
			string new_node_FileName = "new_nodes.txt";
			string skippedNodesOutputFileName = "skipped_nodes_file.txt";
			string keywordFileName = "model.k";
			string tranformedKeywordFileName = "model_transformed.k";

			ProcessingFunc repo;
		private:

			std::vector<Node*> node_list;
			std::vector<point> tet_node_list;
			vector<tet_element> tet_list;
			vector<volume_cordinates> mapped_node_list;
			//Mapping of node id's to the indices in node_list
			map<Id, int> hash_node;
			map<int, int> hash_tet_node;
			std::vector<point> vec_pt;
			//Mapping of tet element id's to the indices in tet_list
			map<int, int> hash_tet;
			map<int, int> hash_map_node;
			point pt;
			//			double tet_volume(tet_element tet);
			//			double mtet_volume(tet_element tet, int j);
			// private functions for contour generation

			//double volume_tet(point p1, point p2, point p3, point p4);
			//			double volume_tet(const Node& p1, const Node& p2, const Node& p3, const Node& p4)


			inline double volume_tet(const point& p1, const point& p2, const point& p3, const point& p4)
			{
				//double volume = abs((a[0]-a[3])*((b[1]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[1]-c[3]))-(a[1]-a[3])*((b[0]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[0]-c[3]))+(a[2]-a[3])*((b[0]-b[3])*(c[1]-c[3])-(b[1]-b[3])*(c[0]-c[3])))/6;

				double volume = ((p1.p_x - p4.p_x)*((p2.p_y - p4.p_y)*(p3.p_z - p4.p_z) - (p3.p_y - p4.p_y)*(p2.p_z - p4.p_z)) - (p2.p_x - p4.p_x)*((p1.p_y - p4.p_y)*(p3.p_z - p4.p_z) - (p3.p_y - p4.p_y)*(p1.p_z - p4.p_z)) + (p3.p_x - p4.p_x)*((p1.p_y - p4.p_y)*(p2.p_z - p4.p_z) - (p2.p_y - p4.p_y)*(p1.p_z - p4.p_z))) / 6;

				return volume;
			}


			class point_z_comparator
			{
			public:
                bool operator() (point const& a, point const& b)
				{
					return (a.p_z < b.p_z);
				}
			};

			class zmin_comparator
			{
			public:

                bool operator() (pair<vector<int>::size_type, double> const& a, pair<vector<int>::size_type, double> const& b)
				{
					return (a.second < b.second);
				}
			};

			//			bool tet_contains_point(const Node* p, const Node* p0, const Node* p1, const Node* p2, const Node* p3, vector<double>& vol_coord);


			inline bool tet_contains_point(const point& p, const point& p0, const point& p1, const point& p2, const point& p3, vector<double>& vol_coord)
			{
				bool result = false;

				// tolerances
				double d_sum = 0.0;

				double vol_tet = volume_tet(p0, p1, p2, p3);

				vol_coord[0] = volume_tet(p, p1, p2, p3) / vol_tet;
				vol_coord[1] = volume_tet(p0, p, p2, p3) / vol_tet;
				vol_coord[2] = volume_tet(p0, p1, p, p3) / vol_tet;
				vol_coord[3] = volume_tet(p0, p1, p2, p) / vol_tet;
				/*
				if ( (vol_coord[0] >= 0.0 - d_sum && vol_coord[0] <= 1.0 + d_sum) &&
				(vol_coord[1] >= 0.0 - d_sum && vol_coord[1] <= 1.0 + d_sum) &&
				(vol_coord[2] >= 0.0 - d_sum && vol_coord[2] <= 1.0 + d_sum) &&
				(vol_coord[3] >= 0.0 - d_sum && vol_coord[3] <= 1.0 + d_sum) )*/

				if ((vol_coord[0] >= -d_sum) &&
					(vol_coord[1] >= -d_sum) &&
					(vol_coord[2] >= -d_sum) &&
					(vol_coord[3] >= -d_sum))

					/*
					if ( (vol_coord[0] <= 1.0 + d_sum) &&
					(vol_coord[1] <= 1.0 + d_sum) &&
					(vol_coord[2] <= 1.0 + d_sum) &&
					(vol_coord[3] <= 1.0 + d_sum) &&
					*/

					//( (vol_coord[0] + vol_coord[1] + vol_coord[2] + vol_coord[3]) > (1.0 - d_sum) ) && 
					//( (vol_coord[0] + vol_coord[1] + vol_coord[2] + vol_coord[3]) < (1.0 + d_sum) ) )
				{
					result = true;
				}

				return result;
			}

			//			HANDLE out;

		public:
			delaunay_mapping()
			{

			}


			double tet_volume(tet_element tet){

				std::vector<double> a, b, c;

				double volume;
				for (int i = 0; i < 4; i++)
				{
					a.push_back(tet_node_list[hash_tet_node[tet.v_label[i]]].p_x);
					b.push_back(tet_node_list[hash_tet_node[tet.v_label[i]]].p_y);
					c.push_back(tet_node_list[hash_tet_node[tet.v_label[i]]].p_z);
				}
				volume = abs((a[0] - a[3])*((b[1] - b[3])*(c[2] - c[3]) - (b[2] - b[3])*(c[1] - c[3])) - (a[1] - a[3])*((b[0] - b[3])*(c[2] - c[3]) - (b[2] - b[3])*(c[0] - c[3])) + (a[2] - a[3])*((b[0] - b[3])*(c[1] - c[3]) - (b[1] - b[3])*(c[0] - c[3]))) / 6;
				return volume;
			}

			string subDirPrefix;

			void delaunayTetGen(string fileName){
				string command("TetGen.exe ");
				command += fileName;
				ofstream data("Command.txt");
				data << command << std::endl;
				data.close();
				system(command.c_str());

			}




			void readTetNodeListFile(string node_fileName){
				const int MAXLEN = 512;
				char line[MAXLEN];
				ifstream node_file(node_fileName);
				node_file.getline(line, MAXLEN, '\n');
				int number_of_nodes;
				istringstream iss_line(line);
				iss_line >> number_of_nodes;
				int nodeid;
				double x, y, z;


				std::ofstream tet_node_list_file("tet_node_list_file.txt");
				std::ofstream hash_tet_node_file("hash_tet_node_file.txt");

				for (int i = 0; i < number_of_nodes; i++)
				{
					node_file.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);

					iss_line >> nodeid >> x >> y >> z;
					//data << node_id << "\t" << x << "\t" << y << "\t" << z << std::endl;
					//					newid = Node::getIdfromIdFormat(IdFormat("delaunay_mapping", nodeid));
					//					Node* newnode = new Node(newid, x, y, z);
					point newpoint(nodeid, x, y, z);

					tet_node_list.push_back(newpoint);
					hash_tet_node.insert((pair<int, int>(nodeid, i)));
				}
				double cordx, cordy, cordz;

				for (int i = 0; i < number_of_nodes; i++){
					tet_node_list_file << tet_node_list.at(i).point_id << "    " << tet_node_list.at(i).p_x << "     " << tet_node_list.at(i).p_y << "     " << tet_node_list.at(i).p_z << std::endl;
				}

				std::map<int, int>::iterator it;
				for (it = hash_tet_node.begin(); it != hash_tet_node.end(); it++){
					hash_tet_node_file << "id : " << it->first << "    int: " << it->second << std::endl;
				}
				/***comments removed***/
//				std::cout << "tet_node_list" << tet_node_list.size() << std::endl;
//				std::cout << "hash_tet_node" << hash_tet_node.size() << std::endl;
				/***comments removed***/


				node_file.close();
				//data.close();
			}


			void readTetListFile(string fileName, int calc_volume = 0){

				const int MAXLEN = 512;
				char line[MAXLEN];
				std::ifstream input_file(fileName);
				input_file.getline(line, MAXLEN, '\n');
				int number_of_tets;
				istringstream iss_line(line);
				iss_line >> number_of_tets;
				int tet_id, a, b, c, d;
				std::vector<int> vertices;
				//				std::ofstream vol("vol.txt");
				//	std::vector<tet_element> tl;
				for (int i = 0; i < number_of_tets; i++)
				{
					input_file.getline(line, MAXLEN, '\n');
					std::istringstream iss_line(line);
					iss_line >> tet_id >> a >> b >> c >> d;


					vertices.push_back(a);
					vertices.push_back(b);
					vertices.push_back(c);
					vertices.push_back(d);

					tet_element new_tet(tet_id, vertices);
					vertices.clear();
					if (calc_volume == 0)
					{
						new_tet.volume = tet_volume(new_tet);
					}
					//					vol << "volume" << i << " " <<  new_tet.volume << std::endl;
					tet_list.push_back(new_tet);
					//					vol << new_tet.volume << std::endl;
					hash_tet.insert(pair<int, int>(tet_list.at(i).id_label, i));
				}
				input_file.close();
				//				vol.close();
				/*				std::ofstream tet_info("tet_info.txt");
								int j = 0;
								for (auto it = tet_list.begin(); it != tet_list.end(); it++){
								tet_info << tet_list.at(j).id_label << "    " << tet_list.at(j).v_label[0] << "    " << tet_list.at(j).v_label[1] << "    " << tet_list.at(j).v_label[2] << "    " << tet_list.at(j).v_label[3] << "    " << tet_list.at(j).volume << std::endl;
								j++;
								}

								*/
			}
//This should be improved, added it to resolve the linux build error, because delaunay code is referring itoa.

            void reverse(char str[], int length)
            {
                int start = 0;
                int end = length -1;
                while (start < end)
                {
                    swap(*(str+start), *(str+end));
                    start++;
                    end--;
                }
            }
            // Implementation of itoa()
            char* itoa(int num, char* str, int base)
            {
                int i = 0;
                bool isNegative = false;

                /* Handle 0 explicitely, otherwise empty string is printed for 0 */
                if (num == 0)
                {
                    str[i++] = '0';
                    str[i] = '\0';
                    return str;
                }

                // In standard itoa(), negative numbers are handled only with
                // base 10. Otherwise numbers are considered unsigned.
                if (num < 0 && base == 10)
                {
                    isNegative = true;
                    num = -num;
                }

                // Process individual digits
                while (num != 0)
                {
                    int rem = num % base;
                    str[i++] = (rem > 9)? (rem-10) + 'a' : rem + '0';
                    num = num/base;
                }

                // If number is negative, append '-'
                if (isNegative)
                    str[i++] = '-';

                str[i] = '\0'; // Append string terminator

                // Reverse the string
                reverse(str, i);

                return str;
            }


			void mappingNodesToTet4(std::vector<Node*>& nodes_for_mapping)
			{

				std::ofstream node_list_initial("node_list_initial.k");
				std::ofstream sorted_node_list_file("sorted_node_list.k");

				std::vector<point> nodes;
				map<int, int> hash_nodes;


				const int MAXLEN = 512;
				char line[MAXLEN];
				std::vector<int> skipped_nodes;

				int  node_id = 0, i = 0, run, skip;
				double x, y, z, tc, rc;


				int mesh_node_count = 0;
				/***comments removed***/
//				std::cout << "Mapping Started" << std::endl;
				/***comments removed***/

				for (int i = 0; i < nodes_for_mapping.size(); i++)
				{
					node_list.push_back(nodes_for_mapping[i]);

					hash_node.insert((pair<int, int>(node_list[i]->getId(), mesh_node_count)));
					point newpoint(node_list[i]->getId(), node_list[i]->getCoordX(), node_list[i]->getCoordY(), node_list[i]->getCoordZ());
					nodes.push_back(newpoint);
					++mesh_node_count;
				}


				/***comments removed***/
//				std::cout << "\n""Complete.....";
				/***comments removed***/

				std::vector <point> sorted_node_list = nodes;


/*				int n = 40000;
				for (std::vector<point>::iterator it = sorted_node_list.begin(); it != sorted_node_list.end(); ++it) {
					point a = *it;
					node_list_initial << std::endl << std::setw(8) << n << std::setw(16) << a.p_x << std::setw(16) << a.p_y << std::setw(16) << a.p_z;
					n++;
				}
*/

				/***comments removed***/
//				std::cout << "\n""Sorting mesh node list..";
				/***comments removed***/

				std::sort(sorted_node_list.begin(), sorted_node_list.end(), point_z_comparator());	// sort node_list by z coordinates

/*				int m = 10000;
				for (std::vector<point>::iterator it = sorted_node_list.begin(); it != sorted_node_list.end(); ++it) {
					point a = *it;
					node_list_initial << std::endl << std::setw(8) << m << std::setw(16) << a.p_x << std::setw(16) << a.p_y << std::setw(16) << a.p_z;
					m++;
				}
*/


				/***comments removed***/
//				std::cout << "complete.";
				/***comments removed***/






				/************************************sort tet_list by zmin of 4 vertices*********************************************/


				// --------------------------------------------------------------------------------------------------
				// sort tet_list by zmin of 4 vertices
				// we do this by generating an intermediate vector of <tet_list index, zmin> pairs,
				// sorting the same by zmin values, and then use the resulting sorted vector to generate sorted_tet_list from tet_list

				/***comments removed***/
//				std::cout << "\n""Sorting tet list..";
				/***comments removed***/

				std::vector< pair<vector<int>::size_type, double> > tet_list_ilist(tet_list.size());


				for (int i = 0; i < tet_list.size(); ++i)
				{
					int tetj = 0;
					const point& node_zmin = tet_node_list[hash_tet_node[tet_list[i].v_label[tetj]]];
					for (int j = 1; j < 4; ++j)
					{
						if (tet_node_list[hash_tet_node[tet_list[i].v_label[j]]].p_z < tet_node_list[hash_tet_node[tet_list[i].v_label[tetj]]].p_z)
						{
							tetj = j;
						}
					}
					double zmin = tet_node_list[hash_tet_node[tet_list[i].v_label[tetj]]].p_z;
					pair<vector<int>::size_type, double> newi;
					newi.first = i;
					newi.second = zmin;
					tet_list_ilist[i] = newi;
				}



				std::sort(tet_list_ilist.begin(), tet_list_ilist.end(), zmin_comparator());

				std::ofstream tet_list_zmin("tet_list_zmin.k");
				for (std::vector< pair<vector<int>::size_type, double> >::iterator it = tet_list_ilist.begin(); it != tet_list_ilist.end(); ++it) {
					pair<vector<int>::size_type, double> a = *it;
					tet_list_zmin << std::endl << std::setw(8) << a.first << std::setw(16) << a.second;
				}





				/************************************sort tet_list by zmin of 4 vertices*********************************************/




				vector <tet_element> sorted_tet_list(tet_list.size());


	
				for (int i = 0; i < tet_list_ilist.size(); ++i)
				{
					sorted_tet_list[i] = tet_list[tet_list_ilist[i].first];
				}



				/***comments removed***/
//				std::cout << "complete...";
				/***comments removed***/



				std::vector< pair<int, double> > tetzmin(tet_list.size()), tetzmax(tet_list.size());

	
				for (int i = 0; i < sorted_tet_list.size(); ++i)
				{
					int zmini = 0, zmaxi = 0;
					for (int j = 1; j < 4; ++j)
					{
						if (tet_node_list[hash_tet_node[sorted_tet_list[i].v_label[j]]].p_z < tet_node_list[hash_tet_node[sorted_tet_list[i].v_label[zmini]]].p_z)
						{
							zmini = j;
						}
						if (tet_node_list[hash_tet_node[sorted_tet_list[i].v_label[j]]].p_z > tet_node_list[hash_tet_node[sorted_tet_list[i].v_label[zmaxi]]].p_z)
						{
							zmaxi = j;
						}
					}
					pair<int, double> newtetzmin;
					newtetzmin.first = i;
					newtetzmin.second = tet_node_list[hash_tet_node[sorted_tet_list[i].v_label[zmini]]].p_z;
					tetzmin[i] = newtetzmin;

					pair<int, double> newtetzmax;
					newtetzmax.first = i;
					newtetzmax.second = tet_node_list[hash_tet_node[sorted_tet_list[i].v_label[zmaxi]]].p_z;
					tetzmax[i] = newtetzmax;

				}







				// --------------------------------------------------------------------------------------------------
				// map node_list to tet_list (main loop)

				// tolerances
				double d_zmax = 10.0;
				double d_zmin = 10.0;

				typedef std::list< typename std::vector<tet_element>::size_type > atl_t;	// linked list of indices into sorted_tet_list

				atl_t atl;

				std::vector<tet_element>::size_type tetlist_next = 0;	// index of sorted_tet_list to start scanning for next node in phase 2
				point p0, p1, p2, p3;

				std::vector<double> vol_coord(4);
				int index = 0;
				std::ofstream map_file(mapNode2TetOutputFileName);
				std::ofstream skipped_nodes_file(skippedNodesOutputFileName);


				for (int i = 0; i < sorted_node_list.size(); ++i)
				{
					if (i % 1000 == 0)
					{
						/***comments removed***/
//						std::cout << "\n";
						/***comments removed***/
						char buffer[20];
						char *integer = itoa(i, buffer, 10);
						/***comments removed***/
//						std::cout << integer;
//						std::cout << " nodes mapped..";
						/***comments removed***/
					}





					const point& p = sorted_node_list[i];

					atl_t::iterator j = atl.begin();
					bool zmaxtestfail;
					while (j != atl.end())			// phase 1
					{
						zmaxtestfail = false;
						if (tetzmax[*j].second + d_zmax < p.p_z)
						{
							j = atl.erase(j);
							zmaxtestfail = true;
						}
						else {
							const tet_element& next_tet = sorted_tet_list[*j];



							//---------------------------------------
							// test of p lies inside tet sorted_tet_list[*j]
							// if it does then output result in map

							const point& ntet0 = tet_node_list[hash_tet_node[next_tet.v_label[0]]];
							const point& ntet1 = tet_node_list[hash_tet_node[next_tet.v_label[1]]];
							const point& ntet2 = tet_node_list[hash_tet_node[next_tet.v_label[2]]];
							const point& ntet3 = tet_node_list[hash_tet_node[next_tet.v_label[3]]];

							//const node& ntet0 = tet_node_list[next_tet.v_label[0]];
							//const node& ntet1 = tet_node_list[next_tet.v_label[1]];
							//const node& ntet2 = tet_node_list[next_tet.v_label[2]];
							//const node& ntet3 = tet_node_list[next_tet.v_label[3]];

							//point p0, p1, p2, p3;
							p0.p_x = ntet0.p_x; p0.p_y = ntet0.p_y; p0.p_z = ntet0.p_z; p0.point_id = ntet0.point_id;
							p1.p_x = ntet1.p_x; p1.p_y = ntet1.p_y; p1.p_z = ntet1.p_z; p1.point_id = ntet1.point_id;
							p2.p_x = ntet2.p_x; p2.p_y = ntet2.p_y; p2.p_z = ntet2.p_z; p2.point_id = ntet2.point_id;
							p3.p_x = ntet3.p_x; p3.p_y = ntet3.p_y; p3.p_z = ntet3.p_z; p3.point_id = ntet3.point_id;



							if (tet_contains_point(p, p0, p1, p2, p3, vol_coord))
							{
								volume_cordinates new_coordinate(p.point_id, next_tet.id_label, vol_coord);
								mapped_node_list.push_back(new_coordinate);
								hash_map_node[mapped_node_list[index].node_label] = index;
								map_file << setw(8) << p.point_id << setw(8) << next_tet.id_label << setw(16) << vol_coord[0] << setw(16) << vol_coord[1] << setw(16) << vol_coord[2] << setw(16) << vol_coord[3] << std::endl;
								++index;

								break;
							}


	




							//---------------------------------------
						}

						// update j *only* if zmax test did *not* fail
						if (zmaxtestfail != true)
						{
							++j;
						}

					}


					if (j == atl.end())		// exhaustively searched ATL, now proceed to search in remaining part of sorted_tet_list
					{




						int k = tetlist_next;
						for (; k < sorted_tet_list.size(); ++k)				// phase 2
						{
							const tet_element& next_tet = sorted_tet_list[k];

							if (tetzmin[k].second - d_zmin > p.p_z)		// this tet (and all subsequent ones) lie above p, so declare p as skipped node
							{
								skipped_nodes.push_back(p.point_id);
								ostringstream iss;
								iss << "zmin [" << tetzmin[k].second << "] of next tet ID [" << sorted_tet_list[k].id_label << "] exceeds node z [" << p.p_z << "]";
								skipped_nodes_file << p.point_id << "\t" << iss.str() << std::endl;
								break;

							}
							else {

								++tetlist_next;

								if (tetzmax[k].second + d_zmax < p.p_z)
								{
									continue;

								}
								else {
									atl.push_back(k);

									//---------------------------------------
									// test of p lies inside tet sorted_tet_list[*j]
									// if it does then output result in map

									const point& ntet0 = tet_node_list[hash_tet_node[next_tet.v_label[0]]];
									const point& ntet1 = tet_node_list[hash_tet_node[next_tet.v_label[1]]];
									const point& ntet2 = tet_node_list[hash_tet_node[next_tet.v_label[2]]];
									const point& ntet3 = tet_node_list[hash_tet_node[next_tet.v_label[3]]];

									//const node& ntet0 = tet_node_list[next_tet.v_label[0]];
									//const node& ntet1 = tet_node_list[next_tet.v_label[1]];
									//const node& ntet2 = tet_node_list[next_tet.v_label[2]];
									//const node& ntet3 = tet_node_list[next_tet.v_label[3]];

									//point p0, p1, p2, p3;
									p0.p_x = ntet0.p_x; p0.p_y = ntet0.p_y; p0.p_z = ntet0.p_z; p0.point_id = ntet0.point_id;
									p1.p_x = ntet1.p_x; p1.p_y = ntet1.p_y; p1.p_z = ntet1.p_z; p1.point_id = ntet1.point_id;
									p2.p_x = ntet2.p_x; p2.p_y = ntet2.p_y; p2.p_z = ntet2.p_z; p2.point_id = ntet2.point_id;
									p3.p_x = ntet3.p_x; p3.p_y = ntet3.p_y; p3.p_z = ntet3.p_z; p3.point_id = ntet3.point_id;




									if (tet_contains_point(p, p0, p1, p2, p3, vol_coord))
									{
										volume_cordinates new_coordinate(p.point_id, next_tet.id_label, vol_coord);
										mapped_node_list.push_back(new_coordinate);
										hash_map_node[mapped_node_list[index].node_label] = index;
										map_file << setw(8) << p.point_id << setw(8) << next_tet.id_label << setw(16) << vol_coord[0] << setw(16) << vol_coord[1] << setw(16) << vol_coord[2] << setw(16) << vol_coord[3] << std::endl;
										++index;

										break;
									}







									//---------------------------------------
								}
							}
						}
						if (k == sorted_tet_list.size())
						{
							skipped_nodes.push_back(p.point_id);
							skipped_nodes_file << p.point_id << std::endl;
							ostringstream iss;
							iss << "cannot map node into any tet in tet list";
							skipped_nodes_file << p.point_id << "\t" << iss.str() << std::endl;
						}
					}

				}


				map_file.close();
				skipped_nodes_file.close();


			}

			void mappingNodesToTxTets(string node_fileName)
			{
				//cout << "\n\tDelaunay TetGen and Mapping Utility\n";
				ifstream node_file(node_fileName);
				ofstream data(keywordFileName);
				const int MAXLEN = 512;
				char line[MAXLEN];
				int node_id, tet_id;
				double v1, v2, v3, v4, X, Y, Z;
				std::vector<double> x, y, z;
				string A;
				data << "*NODE" << std::endl;
				while (!node_file.eof())
				{
					node_file.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);
					A = line;
					A.erase(std::remove(A.begin(), A.end(), '\n'), A.end());
					if (!A.empty())
					{

						if (line[0] == '$')
						{
							break;
						}
						iss_line >> node_id >> tet_id >> v1 >> v2 >> v3 >> v4;

						for (int i = 0; i<4; i++)
						{
							x.push_back(tet_node_list[hash_tet_node[tet_list[hash_tet[tet_id]].v_label[i]]].p_x);
							y.push_back(tet_node_list[hash_tet_node[tet_list[hash_tet[tet_id]].v_label[i]]].p_y);
							z.push_back(tet_node_list[hash_tet_node[tet_list[hash_tet[tet_id]].v_label[i]]].p_z);
						}

						X = x[0] * v1 + x[1] * v2 + x[2] * v3 + x[3] * v4;
						Y = y[0] * v1 + y[1] * v2 + y[2] * v3 + y[3] * v4;
						Z = z[0] * v1 + z[1] * v2 + z[2] * v3 + z[3] * v4;
						vec_pt.push_back(point(node_id, X, Y, Z));
//						node_list.push_back(point(node_id, X, Y, Z));
						data << setw(8) << node_id << setw(16) << X << setw(16) << Y << setw(16) << Z << std::endl;
						x.clear(); X = 0;
						y.clear(); Y = 0;
						z.clear(); Z = 0;
					}

				}
				data << "*END";
				node_file.close();
				data.close();
			}



		





		









			
			




			
			void clear_all(){
				node_list.clear();
				hash_node.clear();
				tet_list.clear();
				hash_tet.clear();
				hash_map_node.clear();
				tet_node_list.clear();
				hash_tet_node.clear();

			}


			std::vector<point> call_delaunay(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes){
				
				char fname[512];
				const char * c = tetGen_file.c_str();
				strcpy(fname, c);
				char *pch;
				pch = strtok(fname, ".");

				tetNodeListInputFileName = string(pch) + ".1." + "node";
				tetListInputFileName = string(pch) + ".1." + "ele";
				mapNode2TetOutputFileName = string(pch) + ".map." + "node";
				delaunayInputFileName = tetGen_file;
				keywordFileName = string(pch) + "_transformed.k";
				/***comments removed***/
//				std::cout << "Calling Delaunay...";
				/***comments removed***/
				delaunayTetGen(delaunayInputFileName);
				/***comments removed***/
//				std::cout << "Delaunay completed.";
				/***comments removed***/

				

				/***comments removed***/
//				std::cout << "Reading tet node file";
				/***comments removed***/
				readTetNodeListFile(tetNodeListInputFileName);
//				std::ofstream size("size.txt");
//				size << hash_tet_node.size() << std::endl;
//				size << tet_node_list.size();
				/***comments removed***/
//				std::cout << "Reading Done";
				/***comments removed***/

				
				/***comments removed***/
//				std::cout << "Now reading tetListfile ";
//				std::cout << tetListInputFileName;
				/***comments removed***/
				readTetListFile(tetListInputFileName);
//				std::ofstream size2("size2.txt");
//				size2 << tet_list.size() << std::endl;
//				size2 << hash_tet_node.size() << std::endl;



				/***comments removed***/
//				std::cout << "\n\n""Reading Done""\n";
//				std::cout << "\n""Mapping nodes to tet....""\n";
				/***comments removed***/
				mappingNodesToTet4(mapping_nodes);
				/***comments removed***/
//				std::cout << "\n""Mapping Done""\n";
				/***comments removed***/
				//mappingNodesToTxTets(mapNode2TetOutputFileName);
				clear_all();

				txTetNodeListInputFileName = final_tet_file;
				/***comments removed***/
//				std::cout << "\n""Reading tet node file""\n";
				/***comments removed***/
				readTetNodeListFile(txTetNodeListInputFileName);
				/***comments removed***/
//				std::cout << "\n""Reading Done""\n";
//				std::cout << "\n""Now reading tetListfile ";
//				std::cout << tetListInputFileName;
				/***comments removed***/
				readTetListFile(tetListInputFileName, 1);
				/***comments removed***/
//				std::cout << "\n\n""Reading Done""\n";
//				std::cout << "\n""Repositiining nodes...";
				/***comments removed***/
				mappingNodesToTxTets(mapNode2TetOutputFileName);
				/***comments removed***/
//				std::cout << "\n""Repositiining Done";
				/***comments removed***/
				clear_all();
				return vec_pt;
				
			}

			std::vector<point> call_delaunay_2(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes){

				char fname[512];
				const char * c = tetGen_file.c_str();
				strcpy(fname, c);
				char *pch;
				pch = strtok(fname, ".");

				tetNodeListInputFileName = string(pch) + ".1." + "node";
				tetListInputFileName = string(pch) + ".1." + "ele";
				mapNode2TetOutputFileName = string(pch) + ".map." + "node";
				keywordFileName = string(pch) + "_transformed.k";

				txTetNodeListInputFileName = final_tet_file;
				/***comments removed***/
//				std::cout << "\n""Reading tet node file""\n";
				/***comments removed***/
				readTetNodeListFile(txTetNodeListInputFileName);
				/***comments removed***/
//				std::cout << "\n""Reading Done""\n";
//				std::cout << "\n""Now reading tetListfile ";
//				std::cout << tetListInputFileName;
				/***comments removed***/
				readTetListFile(tetListInputFileName, 1);
				/***comments removed***/
//				std::cout << "\n\n""Reading Done""\n";
//				std::cout << "\n""Repositiining nodes...";
				/***comments removed***/
				mappingNodesToTxTets(mapNode2TetOutputFileName);
				/***comments removed***/
//				std::cout << "\n""Repositiining Done";
				/***comments removed***/
				clear_all();
				return vec_pt;

			}




			bool mapping;







		};






	
	}

}
#endif

