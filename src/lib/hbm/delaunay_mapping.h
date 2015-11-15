#ifndef PIPER_HBM_delaunay_mapping_H
#define PIPER_HBM_delaunay_mapping_H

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
#include "Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include "Plane.h"
#include "ModCoord.h"
#include "structures_del.h"
#include <math.h>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <time.h>
#include <algorithm>
#include <list>
#define PI 3.1415926535897932384626433832795



using namespace std;


namespace piper {
	namespace hbm {
		using namespace std;

	class delaunay_mapping
		{

		public:
			repositioning repo;
			private:
			std::vector<Node*> node_list;
			std::vector<Node*> tet_node_list;
			vector<tet_element> tet_list;
			vector<volume_cordinates> mapped_node_list;
		
			//Mapping of node id's to the indices in node_list
			map<Id,int> hash_node;
			map<Id,int> hash_tet_node;
			//Mapping of tet element id's to the indices in tet_list
			map<int,int> hash_tet;
			map<int,int> hash_map_node;
	
			double tet_volume(tet_element tet);
			double mtet_volume(tet_element tet, int j);
			// private functions for contour generation

			//double volume_tet(point p1, point p2, point p3, point p4);
			double volume_tet(const Node& p1, const Node& p2, const Node& p3, const Node& p4);

			class point_z_comparator
			{
			public:
				bool operator() (Node& a, Node& b)
				{
					return (a.getCoordZ() < b.getCoordZ());
				}
			};

			class zmin_comparator
			{
			public:
				bool operator() (pair<vector<int>::size_type, double>& a, pair<vector<int>::size_type, double>& b)
				{
					return (a.second < b.second);
				}
			};

			bool tet_contains_point(const Node& p, const Node& p0, const Node& p1, const Node& p2, const Node& p3, vector<double>& vol_coord);
//			HANDLE out;
	
		public:
			delaunay_mapping()
			{

			}
			string subDirPrefix;
			void delaunayTetGen(string fileName);
			void clear_all();
			void readTetListFile(string fileName, int calc_volume);
			void readTetNodeListFile(string node_fileName);
			void mappingNodesToTet(string node_fileName);
			void mappingNodesToTxTets(string fileName);
			void mappingNodesToTet4(vector<Node*>& nodes_for_mapping);
			void Onconsole();
			void printconsole(string str);
			vector<Node*>& Call_Delaunay_1(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes);
			void Call_Delaunnay_1(string tetGen_file);
			vector<Node*>& Call_Delaunay_2(string tetGen_file, string final_tet_file);
			void Call_Delaunay_mapping(string tetGen_file, vector<Node*>& mapping_nodes);
			bool mapping;







		};


/*************************************************************** cpp file starts here ***********************************************************************************/



			string delaunayInputFileName("tetGen_input.node");

			string tetNodeListInputFileName("keypoints.1.node");
			string tetListInputFileName("keypoints.1.ele");
			string mapNode2TetOutputFileName("map_node_file.txt");
			string nodeListForMappingFileName("transform_node.txt");

			string txTetNodeListInputFileName("GHBMC_Hip_Joint_DelaunayInputTx.1.node");
			string txNodeListOutputFileName("keypointstx.node");
			string new_node_FileName("new_nodes.txt");
			string skippedNodesOutputFileName("skipped_nodes_file.txt");
			string keywordFileName("model.k");
			string tranformedKeywordFileName("model_transformed.k");

			
/******************* delaunay 1st func ******************************/
			
			void delaunay_mapping::delaunayTetGen(string fileName)
			{
				string command("TetGen.exe ");
				command += fileName;
				ofstream data("Command.txt");
				data << command << endl;
				data.close();
				system(command.c_str());
			}


/******************* delaunay 1st func ******************************/



/******************* delaunay 2nd func ******************************/

			void delaunay_mapping::clear_all()
			{
				node_list.clear();
				hash_node.clear();
				tet_list.clear();
				hash_tet.clear();
				hash_map_node.clear();
				tet_node_list.clear();
				hash_tet_node.clear();
			}

/******************* delaunay 2nd func ******************************/


/******************* delaunay 3rd func ******************************/

			double delaunay_mapping::tet_volume(tet_element tet)
			{
				std::vector<double> a,b,c;
				double volume;
				// v_id_label is a vector of ids
				for(int i=0; i<4; i++)
				{
					a.push_back(tet_node_list[hash_tet_node[tet.v_id_label[i]]]->getCoordX());
					/*breaking the above line
					1) a : vector <double>
					2) tet_node_list : std::vector<Node> tet_node_list
					3) hash_tet_node : std::map<Id,int> hash_tet_node
					4) tet.v_id_label : vector<Id>
					5) tet.v_id_label[i] : any ith element of vector of ids
					6) hash_tet_node[piperid] = node
					*/
					b.push_back(tet_node_list[hash_tet_node[tet.v_id_label[i]]]->getCoordY());
					c.push_back(tet_node_list[hash_tet_node[tet.v_id_label[i]]]->getCoordZ());
				}
				volume = abs((a[0]-a[3])*((b[1]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[1]-c[3]))-(a[1]-a[3])*((b[0]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[0]-c[3]))+(a[2]-a[3])*((b[0]-b[3])*(c[1]-c[3])-(b[1]-b[3])*(c[0]-c[3])))/6;
				return volume;
			}

/******************* delaunay 3rd func ******************************/


/******************* delaunay 4th func ******************************/

			double delaunay_mapping::mtet_volume(tet_element tet, int j)
			{
				vector<double> a,b,c;
				double volume;
				for(int i=0; i<4; i++)
				{
					if(i==j)
					{
						a.push_back(node_list[hash_node[tet.v_id_label[i]]]->getCoordX());
						b.push_back(node_list[hash_node[tet.v_id_label[i]]]->getCoordY());
						c.push_back(node_list[hash_node[tet.v_id_label[i]]]->getCoordZ());
					}
					else
					{
						a.push_back(tet_node_list[hash_tet_node[tet.v_id_label[i]]]->getCoordX());
						b.push_back(tet_node_list[hash_tet_node[tet.v_id_label[i]]]->getCoordY());
						c.push_back(tet_node_list[hash_tet_node[tet.v_id_label[i]]]->getCoordZ());
					}

				}
				volume = abs((a[0]-a[3])*((b[1]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[1]-c[3]))-(a[1]-a[3])*((b[0]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[0]-c[3]))+(a[2]-a[3])*((b[0]-b[3])*(c[1]-c[3])-(b[1]-b[3])*(c[0]-c[3])))/6;
				return volume;
			}

/******************* delaunay 4th func ******************************/



/******************* delaunay 5th func ******************************/



			inline double delaunay_mapping::volume_tet(const Node& p1, const Node& p2, const Node& p3, const Node& p4){
					//double volume = abs((a[0]-a[3])*((b[1]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[1]-c[3]))-(a[1]-a[3])*((b[0]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[0]-c[3]))+(a[2]-a[3])*((b[0]-b[3])*(c[1]-c[3])-(b[1]-b[3])*(c[0]-c[3])))/6;
					double volume = ((p1.getCoordX()-p4.getCoordX())*((p2.getCoordY()-p4.getCoordY())*(p3.getCoordZ()-p4.getCoordZ())-(p3.getCoordY()-p4.getCoordY())*(p2.getCoordZ()-p4.getCoordZ()))-(p2.getCoordX()-p4.getCoordX())*((p1.getCoordY()-p4.getCoordY())*(p3.getCoordZ()-p4.getCoordZ())-(p3.getCoordY()-p4.getCoordY())*(p1.getCoordZ()-p4.getCoordZ()))+(p3.getCoordX()-p4.getCoordX())*((p1.getCoordY()-p4.getCoordY())*(p2.getCoordZ()-p4.getCoordZ())-(p2.getCoordY()-p4.getCoordY())*(p1.getCoordZ()-p4.getCoordZ())))/6;

					//vectors a=vectors(p1,p4),b=vectors(p2,p4),c=vectors(p3,p4);
					//vectors vol=vectors();
					//vol=b.cross(c);
					//return vol.dot(a) / 6.0;
					return volume;
			}



/******************* delaunay 5th func ******************************/

/******************* delaunay 6th func ******************************/


			inline bool delaunay_mapping::tet_contains_point(const Node& p, const Node& p0, const Node& p1, const Node& p2, const Node& p3, vector<double>& vol_coord){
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
		
					if ( (vol_coord[0] >= - d_sum) &&
							(vol_coord[1] >= - d_sum) &&
							(vol_coord[2] >= - d_sum) &&
							(vol_coord[3] >= - d_sum) )
				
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





/******************* delaunay 6th func ******************************/



/******************* delaunay 7th func ******************************/


			void delaunay_mapping::readTetListFile(string fileName, int calc_volume=0){
				const int MAXLEN = 512;
				char line[MAXLEN];
				ifstream input_file(fileName);
				//ofstream data("volume.txt");
				input_file.getline(line, MAXLEN, '\n');
				int number_of_tets;
				istringstream iss_line(line);
				iss_line >> number_of_tets;

				int tet_id, a, b, c, d;
				vector<Id> vertices;
	
				for(int i=0; i<number_of_tets; i++)
				{
					input_file.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);

					iss_line >> tet_id >> a >> b >> c >> d;
		
					vertices.push_back(a);
					vertices.push_back(b);
					vertices.push_back(c);
					vertices.push_back(d);
		
					tet_element new_tet(tet_id, vertices);
					vertices.clear();
					if(calc_volume==0)
					{
						new_tet.volume= tet_volume(new_tet);
					}
					tet_list.push_back(new_tet);
					//data << new_tet.volume << endl;
					hash_tet.insert ( pair<int,int>(tet_list[i].id_label,i) );
				}
				input_file.close();
				//data.close();
			}



/******************* delaunay 7th func ******************************/



/******************* delaunay 8th func ******************************/



			void delaunay_mapping::readTetNodeListFile(string node_fileName){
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
				for(int i=0; i<number_of_nodes; i++)
				{
					node_file.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);

					iss_line >> nodeid >> x >> y >> z ;
					//data << node_id << "\t" << x << "\t" << y << "\t" << z << endl;
					newid = Node::getIdfromIdFormat( IdFormat( "delaunay_mapping", nodeid));
					Node* newnode = new Node(newid,x,y,z);

					tet_node_list.push_back(newnode);
					hash_tet_node.insert( (pair<Id,int>(newid,i)) );
				}
				node_file.close();
				//data.close();
			}


/******************* delaunay 8th func ******************************/

/******************* delaunay 9th func ******************************/


			/*

			void delaunay_mapping::mappingNodesToTet4(vector<Node*>& nodes_for_mapping){
				vector <Node*> nodes;
				map<int, int> hash_nodes;

				const int MAXLEN = 512;
				char line[MAXLEN];
				vector<int> skipped_nodes;
				int i=0,run,skip;
				double x, y, z, tc, rc;

				int mesh_node_count = 0;
				printconsole("\n""Mapping Started");
				Id newid;
				for(int i=0; i<nodes_for_mapping.size(); i++)
				{
					node_list.push_back(nodes_for_mapping[i]);
					hash_node.insert( (pair<Id,int>(node_list[i]->getId(),mesh_node_count)) );

					newid = Node::getIdfromIdFormat( IdFormat( "delaunay_mapping", node_list[i]->getId()));
					Node* newnode = new Node(newid,node_list[i]->getCoordX(),node_list[i]->getCoordY(),node_list[i]->getCoordZ());

					nodes.push_back(newnode);
					hash_nodes.insert(pair<Id, int>(newid, mesh_node_count));

					++mesh_node_count;
				}
				printconsole("\n""Complete.....");
				// --------------------------------------------------------------------------------------------------
				vector<Node*> sorted_node_list = nodes;
				printconsole("\n""Sorting mesh node list..");
				std::sort(sorted_node_list.begin(), sorted_node_list.end(), point_z_comparator());	// sort node_list by z coordinates
	
				printconsole("complete.");
				// --------------------------------------------------------------------------------------------------
				// sort tet_list by zmin of 4 vertices
				// we do this by generating an intermediate vector of <tet_list index, zmin> pairs,
				// sorting the same by zmin values, and then use the resulting sorted vector to generate sorted_tet_list from tet_list
				printconsole("\n""Sorting tet list..");

				vector< pair<vector<int>::size_type, double> > tet_list_ilist(tet_list.size());

				for (int i = 0; i < tet_list.size(); ++i)
				{
					int tetj = 0;
					const Node* node_zmin = tet_node_list[hash_tet_node[tet_list[i].v_id_label[tetj]]];
					for (int j = 1; j < 4; ++j)
					{
						if (tet_node_list[hash_tet_node[tet_list[i].v_id_label[j]]]->getCoordZ() < tet_node_list[hash_tet_node[tet_list[i].v_id_label[tetj]]]->getCoordZ())
						{
							tetj = j;
						}
					}
					double zmin = tet_node_list[hash_tet_node[tet_list[i].v_id_label[tetj]]]->getCoordZ();
					pair<vector<int>::size_type, double> newi;
					newi.first = i;
					newi.second = zmin;
					tet_list_ilist[i] = newi;
				}
		
				std::sort(tet_list_ilist.begin(), tet_list_ilist.end(), zmin_comparator());

				vector <tet_element> sorted_tet_list(tet_list.size());
	
				for (int i = 0; i < tet_list_ilist.size(); ++i)
				{
					sorted_tet_list[i] = tet_list[tet_list_ilist[i].first];
				}
	
				printconsole("complete...");

				// --------------------------------------------------------------------------------------------------
				// generate tet_ID-to-zmin map and tet_ID-to-zmax map
				// we precompute these values so we don't have to repeatedly compute them on-the-fly during main mapping loop

				vector< pair<int, double> > tetzmin(tet_list.size()), tetzmax(tet_list.size());

				for (int i = 0; i < sorted_tet_list.size(); ++i)
				{
					int zmini = 0, zmaxi = 0;
					for (int j = 1; j < 4; ++j)
					{
						if (tet_node_list[hash_tet_node[sorted_tet_list[i].v_id_label[j]]]->getCoordZ() < tet_node_list[hash_tet_node[sorted_tet_list[i].v_id_label[zmini]]]->getCoordZ())
						{
							zmini = j;
						}
						if (tet_node_list[hash_tet_node[sorted_tet_list[i].v_id_label[j]]]->getCoordZ() > tet_node_list[hash_tet_node[sorted_tet_list[i].v_id_label[zmaxi]]]->getCoordZ())
						{
							zmaxi = j;
						}
					}

					pair<int, double> newtetzmin;
					newtetzmin.first = i;
					newtetzmin.second = tet_node_list[hash_tet_node[sorted_tet_list[i].v_id_label[zmini]]]->getCoordZ();
					tetzmin[i] = newtetzmin;

					pair<int, double> newtetzmax;
					newtetzmax.first = i;
					newtetzmax.second = tet_node_list[hash_tet_node[sorted_tet_list[i].v_id_label[zmaxi]]]->getCoordZ();
					tetzmax[i] = newtetzmax;

				}

				// --------------------------------------------------------------------------------------------------
				// map node_list to tet_list (main loop)

				// tolerances
				double d_zmax = 10.0;
				double d_zmin = 10.0;

				clock_t start = clock();

				typedef std::list< typename std::vector<tet_element>::size_type > atl_t;	// linked list of indices into sorted_tet_list
				atl_t atl;
				std::vector<tet_element>::size_type tetlist_next = 0;	// index of sorted_tet_list to start scanning for next node in phase 2
				Node* p0;
				Node* p1;
				Node* p2;
				Node* p3;
				vector<double> vol_coord(4);
				int index = 0;
				ofstream map_file(mapNode2TetOutputFileName);
				ofstream skipped_nodes_file(skippedNodesOutputFileName);

				for (int i = 0; i < sorted_node_list.size(); ++i)
				{
					if (i % 1000 == 0)
					{
						printconsole("\n");
						char buffer [20];
						char *integer = itoa(i,buffer,10);
						printconsole(string(integer));
						printconsole(" nodes mapped..");
					}

					const Node* p = sorted_node_list.at[i];

					atl_t::iterator j = atl.begin();
					bool zmaxtestfail;
					while (j != atl.end())			// phase 1
					{
						zmaxtestfail = false;
						if (tetzmax[*j].second + d_zmax < p->getCoordZ())
						{
							j = atl.erase(j);
							zmaxtestfail = true;
						} else {
							const tet_element& next_tet = sorted_tet_list[*j];

							//---------------------------------------
							// test of p lies inside tet sorted_tet_list[*j]
							// if it does then output result in map
				
							const Node* ntet0 = tet_node_list[hash_tet_node[next_tet.v_id_label[0]]];
							const Node* ntet1 = tet_node_list[hash_tet_node[next_tet.v_id_label[1]]];
							const Node* ntet2 = tet_node_list[hash_tet_node[next_tet.v_id_label[2]]];
							const Node* ntet3 = tet_node_list[hash_tet_node[next_tet.v_id_label[3]]];

							//const node& ntet0 = tet_node_list[next_tet.v_label[0]];
							//const node& ntet1 = tet_node_list[next_tet.v_label[1]];
							//const node& ntet2 = tet_node_list[next_tet.v_label[2]];
							//const node& ntet3 = tet_node_list[next_tet.v_label[3]];

							//point p0, p1, p2, p3;
							p0->getCoordX() = ntet0->getCoordX(); p0->getCoordY() = ntet0->getCoordY(); p0->getCoordZ() = ntet0->getCoordZ(); p0->getId() = ntet0->getId();
							p1->getCoordX() = ntet1->getCoordX(); p1->getCoordY() = ntet1->getCoordY(); p1->getCoordZ() = ntet1->getCoordZ(); p1->getId() = ntet1->getId();
							p2->getCoordX() = ntet2->getCoordX(); p2->getCoordY() = ntet2->getCoordY(); p2->getCoordZ() = ntet2->getCoordZ(); p2->getId() = ntet2->getId();
							p3->getCoordX() = ntet3->getCoordX(); p3->getCoordY() = ntet3->getCoordY(); p3->getCoordZ() = ntet3->getCoordZ(); p3->getId() = ntet3->getId();
			

							if (tet_contains_point(*p, *p0, *p1, *p2, *p3, vol_coord))
							{
								volume_cordinates new_coordinate(p->getId(), next_tet.id_label, vol_coord);
								mapped_node_list.push_back(new_coordinate);
								hash_map_node[mapped_node_list[index].node_label] = index;
								//hash_map_node.insert( (pair<int,int>(mapped_node_list[index].node_label,index)) );
								map_file << setw(8) << p->getId() << setw(8) << next_tet.id_label << setw(16) << vol_coord[0] << setw(16) << vol_coord[1] << setw(16) << vol_coord[2] << setw(16) << vol_coord[3] << endl;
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

							if (tetzmin[k].second - d_zmin > p.z)		// this tet (and all subsequent ones) lie above p, so declare p as skipped node
							{
								skipped_nodes.push_back(p.source_label);
								ostringstream iss;
								iss << "zmin [" << tetzmin[k].second << "] of next tet ID [" << sorted_tet_list[k].id_label << "] exceeds node z [" << p->getCoordZ() << "]";
								skipped_nodes_file << p.source_label << "\t" << iss.str() << endl;
								break;

							} else {

								++tetlist_next;

								if (tetzmax[k].second + d_zmax < p.z)
								{
									continue;

								} else {
									atl.push_back(k);

									//---------------------------------------
									// test of p lies inside tet sorted_tet_list[*j]
									// if it does then output result in map
				
									const Node* ntet0 = tet_node_list[hash_tet_node[sorted_tet_list[k].v_id_label[0]]];
									const Node* ntet1 = tet_node_list[hash_tet_node[sorted_tet_list[k].v_id_label[1]]];
									const Node* ntet2 = tet_node_list[hash_tet_node[sorted_tet_list[k].v_id_label[2]]];
									const Node* ntet3 = tet_node_list[hash_tet_node[sorted_tet_list[k].v_id_label[3]]];

									//const node& ntet0 = tet_node_list[sorted_tet_list[k].v_label[0]];
									//const node& ntet1 = tet_node_list[sorted_tet_list[k].v_label[1]];
									//const node& ntet2 = tet_node_list[sorted_tet_list[k].v_label[2]];
									//const node& ntet3 = tet_node_list[sorted_tet_list[k].v_label[3]];

									//point p0, p1, p2, p3;
									p0->getCoordX() = ntet0->getCoordX(); p0->getCoordY() = ntet0->getCoordY(); p0->getCoordZ() = ntet0->getCoordZ(); p0->getId() = ntet0->getId();
									p1->getCoordX() = ntet1->getCoordX(); p1->getCoordY() = ntet1->getCoordY(); p1->getCoordZ() = ntet1->getCoordZ(); p1->getId() = ntet1->getId();
									p2->getCoordX() = ntet2->getCoordX(); p2->getCoordY() = ntet2->getCoordY(); p2->getCoordZ() = ntet2->getCoordZ(); p2->getId() = ntet2->getId();
									p3->getCoordX() = ntet3->getCoordX(); p3->getCoordY() = ntet3->getCoordY(); p3->getCoordZ() = ntet3->getCoordZ(); p3->getId() = ntet3->getId();

									if (tet_contains_point(*p, *p0, *p1, *p2, *p3, vol_coord))
									{
										volume_cordinates new_coordinate(p.source_label, (sorted_tet_list[k]).id_label, vol_coord);
										mapped_node_list.push_back(new_coordinate);
										hash_map_node[mapped_node_list[index].node_label] = index;
										//hash_map_node.insert( (pair<int,int>(mapped_node_list[index].node_label,index)) );
										map_file << setw(8) << p->getId() << setw(8) << sorted_tet_list[k].id_label << setw(16) << vol_coord[0] << setw(16) << vol_coord[1] << setw(16) << vol_coord[2] << setw(16) << vol_coord[3] << endl;
										++index;

										break;
									}
									//---------------------------------------
								}
							}
						}
						if (k == sorted_tet_list.size())
						{
							skipped_nodes.push_back(p.source_label);
							skipped_nodes_file << p.source_label << endl;
							ostringstream iss;
							iss << "cannot map node into any tet in tet list";
							skipped_nodes_file << p->getId() << "\t" << iss.str() << endl;
						}
					}
				}
				map_file.close();
				skipped_nodes_file.close();
				clock_t finish = clock();
				double time_sec = (finish - start) / CLOCKS_PER_SEC;
				printconsole("\n""Total time consumed: ");
				char buffer [20];
				char *integer = itoa(time_sec,buffer,10);
				printconsole(string(integer));
				printconsole(" seconds");
			}


			*/


/******************* delaunay 9th func ******************************/	



/******************* delaunay 10th func ******************************/	
/*
			void delaunay_mapping::mappingNodesToTxTets(string node_fileName){
				//cout << "\n\tDelaunay TetGen and Mapping Utility\n";
				ifstream node_file(node_fileName);
				ofstream data(keywordFileName);
				const int MAXLEN = 512;
				char line[MAXLEN];
				int node_id, tet_id;
				Id newid;
				double v1, v2, v3, v4, X, Y, Z;
				vector<double> x,y,z;
				string A;
				Id newid;
				data << "*NODE" << endl;
				while(!node_file.eof())
				{
					node_file.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);
					A= line;
					A.erase(std::remove(A.begin(), A.end(), '\n'), A.end());
					if(!A.empty())
					{
		
						if(line[0]=='$')
						{
							break;
						}
						iss_line >> node_id >> tet_id >> v1 >> v2 >> v3 >> v4;
			
						for(int i=0; i<4; i++)
						{
							x.push_back(tet_node_list[hash_tet_node[tet_list[hash_tet[tet_id]].v_id_label[i]]]->getCoordX());
							y.push_back(tet_node_list[hash_tet_node[tet_list[hash_tet[tet_id]].v_id_label[i]]]->getCoordY());
							z.push_back(tet_node_list[hash_tet_node[tet_list[hash_tet[tet_id]].v_id_label[i]]]->getCoordZ());
						}
			
						X=x[0]*v1+x[1]*v2+x[2]*v3+x[3]*v4;
						Y=y[0]*v1+y[1]*v2+y[2]*v3+y[3]*v4;
						Z=z[0]*v1+z[1]*v2+z[2]*v3+z[3]*v4;


						newid = Node::getIdfromIdFormat( IdFormat( "delaunay_mapping", node_id));
						Node* newnode = new Node(newid,X,Y,Z);

						node_list.push_back(newnode);
						data << setw(8) << newid << setw(16) << X << setw(16) << Y << setw(16) << Z << endl;
						x.clear(); X=0;
						y.clear(); Y=0;
						z.clear(); Z=0;
					}
		
				}
				data << "*END";
				node_file.close();
				data.close();
			}
*/


/******************* delaunay 10th func ******************************/	



/******************* delaunay 11th func ******************************/	


			// consoleapi.h
/*
			void delaunay_mapping::Onconsole()
				{
				   if (AllocConsole ())
				   {
					  out = GetStdHandle (STD_OUTPUT_HANDLE);
				   }
				   else
					   AfxMessageBox(_T("Failed to create console"),0,0);
				}

*/

/******************* delaunay 11th func ******************************/	


/******************* delaunay 12th func ******************************/	
// console related
/*
			void delaunay_mapping::printconsole(string str)
				{
					CString ss;
					ss.Format(_T("%S"), str.c_str());
	
					DWORD written;
					WriteConsole (out, (LPCTSTR) ss, ss.GetLength(), &written, 0);
				}

*/
/******************* delaunay 12th func ******************************/	


			void delaunay_mapping::Call_Delaunnay_1(string tetGen_file){
				
//				clock_t begin, end;
//				double time_spent;
//				begin = clock();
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
				std::cout << "Calling Delaunay...";
				delaunayTetGen(delaunayInputFileName);
				std::cout << "Delaunay completed.";

				std::cout << "Reading tet node file";
				readTetNodeListFile(tetNodeListInputFileName);
				std::cout << "Reading Done";

				std::cout << "Now reading tetListfile ";
				std::cout << tetListInputFileName;
				readTetListFile(tetListInputFileName);
			}

			
			
			
			/********************** delaunay 13th func ****************************/

vector<Node*>& delaunay_mapping::Call_Delaunay_1(string tetGen_file,  string final_tet_file, vector<Node*>& mapping_nodes)
{
	clock_t begin, end;
	double time_spent;
	begin = clock();
	Onconsole();
	char fname[512];
	strcpy(fname, tetGen_file.c_str());
	char *pch;
	pch = strtok(fname,".");

	tetNodeListInputFileName = string(pch)+ ".1."+"node";
	tetListInputFileName = string(pch)+ ".1."+"ele";
	mapNode2TetOutputFileName = string(pch)+ ".map."+"node";
	delaunayInputFileName = tetGen_file;
	keywordFileName = string(pch)+"_transformed.k";
	printconsole("\n""Calling Delaunay...");
	delaunayTetGen(delaunayInputFileName);
	printconsole("\n""Delaunay completed.");

	printconsole("\n""Reading tet node file""\n");
	readTetNodeListFile(tetNodeListInputFileName);
	printconsole("\n""Reading Done""\n");
	printconsole("\n""Now reading tetListfile ");
	printconsole(tetListInputFileName);
	readTetListFile(tetListInputFileName);
	printconsole("\n\n""Reading Done""\n");
	printconsole("\n""Mapping nodes to tet....""\n");
	mappingNodesToTet4(mapping_nodes);
	printconsole("\n""Mapping Done""\n");
	//mappingNodesToTxTets(mapNode2TetOutputFileName);
	clear_all();

	txTetNodeListInputFileName = final_tet_file;
	printconsole("\n""Reading tet node file""\n");
	readTetNodeListFile(txTetNodeListInputFileName);
	printconsole("\n""Reading Done""\n");
	printconsole("\n""Now reading tetListfile ");
	printconsole(tetListInputFileName);
	readTetListFile(tetListInputFileName,1);
	printconsole("\n\n""Reading Done""\n");
	printconsole("\n""Repositiining nodes...");
	mappingNodesToTxTets(mapNode2TetOutputFileName);
	printconsole("\n""Repositiining Done");

	end=clock();
	time_spent = (double)(end-begin)/CLOCKS_PER_SEC;
	printconsole("\n""Total time consumed: ");
	char buffer [20];
	char *integer = itoa(time_spent,buffer,10);
	printconsole(string(integer));
	printconsole(" seconds");
//	FreeConsole();
	return(node_list);
}

/*****************************************************delaunay 13th func ****************/

/*****************************************************delaunay 14h func ****************/

				vector<Node*>& delaunay_mapping::Call_Delaunay_2(string tetGen_file, string final_tet_file)
				{
					clock_t begin, end;
					double time_spent;
					begin = clock();
					Onconsole();

					char fname[512];
					strcpy(fname, tetGen_file.c_str());
					char *pch;
					pch = strtok(fname,".");

					tetNodeListInputFileName = string(pch)+ ".1."+"node";
					tetListInputFileName = string(pch)+ ".1."+"ele";
					mapNode2TetOutputFileName = string(pch)+ ".map."+"node";
					keywordFileName = string(pch)+"_transformed.k";
					txTetNodeListInputFileName = final_tet_file;
					printconsole("\n""Reading tet node file""\n");
					readTetNodeListFile(txTetNodeListInputFileName);
					printconsole("\n""Reading Done""\n");
					printconsole("\n""Now reading tetListfile ");
					printconsole(tetListInputFileName);
					readTetListFile(tetListInputFileName,1);
					printconsole("\n\n""Reading Done""\n");
					printconsole("\n""Repositiining nodes...");
					mappingNodesToTxTets(mapNode2TetOutputFileName);
					printconsole("\n""Repositiining Done");

					end=clock();
					time_spent = (double)(end-begin)/CLOCKS_PER_SEC;
					printconsole("\n""Total time consumed: ");
					char buffer [20];
					char *integer = itoa(time_spent,buffer,10);
					printconsole(string(integer));
					printconsole(" seconds");
				//	FreeConsole();

					return(node_list);
	
	}
/*****************************************************delaunay 14h func ****************/


/*****************************************************delaunay 15h func ****************/

				void delaunay_mapping::Call_Delaunay_mapping(string tetGen_file, vector<Node*>& mapping_nodes){
					clock_t begin, end;
					double time_spent;
					begin = clock();
					Onconsole();
					char fname[512];
					strcpy(fname, tetGen_file.c_str());
					char *pch;
					pch = strtok(fname,".");

					tetNodeListInputFileName = string(pch)+ ".1."+"node";
					tetListInputFileName = string(pch)+ ".1."+"ele";
					mapNode2TetOutputFileName = string(pch)+ ".map."+"node";
					skippedNodesOutputFileName = string(pch)+ "_skipped_nodes.txt";
					delaunayInputFileName = tetGen_file;
	
					printconsole("\n""Reading tet node file""\n");
					readTetNodeListFile(tetNodeListInputFileName);
					printconsole("\n""Reading Done""\n");
					printconsole("\n""Now reading tetListfile ");
					printconsole(tetListInputFileName);
					readTetListFile(tetListInputFileName);
					printconsole("\n\n""Reading Done""\n");
					printconsole("\n""Mapping nodes to tet....""\n");
					mappingNodesToTet4(mapping_nodes);
					printconsole("\n""Mapping Done""\n");
					//mappingNodesToTxTets(mapNode2TetOutputFileName);
					clear_all();

					end=clock();
					time_spent = (double)(end-begin)/CLOCKS_PER_SEC;
					printconsole("\n""Total time consumed: ");
					char buffer [20];
					char *integer = itoa(time_spent,buffer,10);
					printconsole(string(integer));
					printconsole(" seconds");
				//	FreeConsole();
	
				}

/*****************************************************delaunay 15th func ****************/
			
/*************************************************************** cpp file starts here ***********************************************************************************/



	
	}

}
#endif

