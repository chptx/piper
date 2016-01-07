#include "delaunnay_func.h"
#include <iostream>

namespace piper {
	namespace contours {


		DelaunnayFunc::DelaunnayFunc()
		{

		}

		double DelaunnayFunc::tet_volume(tet_element tet){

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

		void DelaunnayFunc::delaunayTetGen(string fileName){
			string command("TetGen.exe ");
			command += fileName;
			ofstream data("Command.txt");
			data << command << std::endl;
			data.close();
			system(command.c_str());

		}

		void DelaunnayFunc::readTetNodeListFile(string node_fileName){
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



}
}