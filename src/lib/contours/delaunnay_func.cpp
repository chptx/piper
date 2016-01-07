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


		void DelaunnayFunc::readTetListFile(string fileName, int calc_volume){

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

		void DelaunnayFunc::reverse(char str[], int length)
		{
			int start = 0;
			int end = length - 1;
			while (start < end)
			{
				swap(*(str + start), *(str + end));
				start++;
				end--;
			}
		}

		char* DelaunnayFunc::itoa(int num, char* str, int base)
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
				str[i++] = (rem > 9) ? (rem - 10) + 'a' : rem + '0';
				num = num / base;
			}

			// If number is negative, append '-'
			if (isNegative)
				str[i++] = '-';

			str[i] = '\0'; // Append string terminator

			// Reverse the string
			reverse(str, i);

			return str;
		}

		void DelaunnayFunc::clear_all(){
			node_list.clear();
			hash_node.clear();
			tet_list.clear();
			hash_tet.clear();
			hash_map_node.clear();
			tet_node_list.clear();
			hash_tet_node.clear();

		}


		std::vector<point> DelaunnayFunc::call_delaunay(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes){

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

		std::vector<point> DelaunnayFunc::call_delaunay_2(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes){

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

		void DelaunnayFunc::mappingNodesToTxTets(string node_fileName)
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


}
}