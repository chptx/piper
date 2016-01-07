#ifndef PROCESSINGFUNC_H
#define PROCESSINGFUNC_H



#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <vector>
#include "hbm/HumanBodyModel.h"
#include "hbm/Node.h"
#include "hbm/FEModel.h"
//#include "hbm/vectors.h"
#include "vector_func.h"
#include "hbm/Metadata.h"
//#include "hbm/structures_del.h"
#include "delaunnay_data_struct.h"
#include "hbm/Contour.h"
#define PI 3.1415926535897932384626433832795



using namespace std;
using namespace piper::hbm;

namespace piper {
	namespace contours {

// -------------------------------- contour types --------------------------------

class ProcessingFunc
{

public:


// Hip Repositioning 
	Node* tpointOnCubicBezier(std::vector<Node*> spline_nodess, float t, int f);


	Node* diff_PointOnCubicBezier(std::vector<Node*> spline_nodess, float t, int k);

	Node* perform_rotation(Node* p, double theta, vectors A, vectors B);



	set<Id> getnodesbypart(const Entity& entity, set<Id> sidnodes, FEModel const& fem);
	







// Personalization

	double distance(Node a, Node b);


	Node translate(Node c, Node a, Node b, double translate_distance);

	void translate2(Node& c, Node a, Node b, double translate_distance);


	void translate1(Node* c, Node a, Node b, double translate_distance);




	void translate_contour(std::map<int, piper::hbm::Contour*> cont_map, int cont_id, double distance, Node a, Node b);





// Personalization







// Knee Repositioning













	double lagrangeInterpolatingPolynomial(double pos[], double val[], int degree, double desiredPos);





	void rotate_points1(vector<Node*>* selectedPoints, double theta, vectors A, vectors B);



	vector<Node*> rotate_points(vector<Node*> selectedPoints, double theta, vectors A, vectors B);



	vectors circumcentre(vectors A, vectors B);


	std::vector<Node*> rotate_this_contour(std::vector<Node*>* v, double theta, vectors A, vectors B);

	void rotate_contours(std::vector<std::vector<Node*>>::iterator FIRST, std::vector<std::vector<Node*>>::iterator LAST, double theta, vectors A, vectors B);


	vectors line_plane_intersect(vector<Node*> PLANE, vectors A, vectors B);

	void write_delaunay_input_file(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours);


	void write_delaunay_input_file_3(string filename, bool k_file, std::vector<Node> all_cont);



void write_delaunay_input_file_2(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours, std::vector<Node> all_bones);

void write_delaunay_input_file_1(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours, std::vector<Node*> all_bones);


void delaunayTetGen(string fileName)
{
	string command("TetGen.exe ");
	command += fileName;
	ofstream data("Command.txt");
	data << command << endl;
	data.close();
	system(command.c_str());
}

void readTetNodeListFile(string node_fileName, std::map<Id, int>* hash_tet_node, std::vector<Node*>* tet_node_list){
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
	std::vector<Node*> tnl;
	std::map<Id, int> htn;
	for (int i = 0; i<number_of_nodes; i++)
	{
		node_file.getline(line, MAXLEN, '\n');
		istringstream iss_line(line);

		iss_line >> nodeid >> x >> y >> z;
		//data << node_id << "\t" << x << "\t" << y << "\t" << z << endl;
        Node* newnode = new Node();
        newnode->setCoord(x, y, z);
        //newid = Node::getIdfromIdFormat(IdFormat("delaunay_mapping", nodeid));
		//Node* newnode = new Node(newid, x, y, z);
		tnl.push_back(newnode);
        htn.insert((pair<Id, int>(newnode->getId(), i)));
	}
	*tet_node_list = tnl;
	*hash_tet_node = htn;

	node_file.close();
	//data.close();
}


void readTetListFile(string fileName, std::vector<tet_element>* tet_list, std::map<Id, int>* hash_tet, std::vector<Node*>* tet_node_list, std::map<Id, int>* hash_tet_node , int calc_volume = 0){
	const int MAXLEN = 512;
	char line[MAXLEN];
	std::ifstream input_file(fileName);
	//ofstream data("volume.txt");
	input_file.getline(line, MAXLEN, '\n');
	int number_of_tets;
	istringstream iss_line(line);
	iss_line >> number_of_tets;
//	std::map<int, int> ht;
	int tet_id, a, b, c, d;
	std::vector<int> vertices;
//	std::vector<tet_element> tl;
	for (int i = 0; i<number_of_tets; i++)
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
		tet_list->push_back(new_tet);
		//data << new_tet.volume << endl;
		hash_tet->insert(pair<int, int>(tet_list->at(i).id_label, i));
	}
//	*hash_tet = ht;
	input_file.close();
	//data.close();
}




};

	
	}

}
#endif

