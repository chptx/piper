#include "processing_func.h"
using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {



		Node* ProcessingFunc::tpointOnCubicBezier(std::vector<Node*> spline_nodess, float t, int f){


			float   ax, bx, cx;
			float   az, bz, cz;
			float   tSquared, tCubed;
			double x1, y1, z1;
			/* calculate the polynomial coefficients */


			cx = 3.0 * (spline_nodess.at(1)->getCoordX() - spline_nodess.at(0)->getCoordX());
			bx = 3.0 * (spline_nodess.at(2)->getCoordX() - spline_nodess.at(1)->getCoordX()) - cx;
			ax = spline_nodess.at(3)->getCoordX() - spline_nodess.at(0)->getCoordX() - cx - bx;

			cz = 3.0 * (spline_nodess.at(1)->getCoordZ() - spline_nodess.at(0)->getCoordZ());
			bz = 3.0 * (spline_nodess.at(2)->getCoordZ() - spline_nodess.at(1)->getCoordZ()) - cz;
			az = spline_nodess.at(3)->getCoordZ() - spline_nodess.at(0)->getCoordZ() - cz - bz;
			/* calculate the curve point at parameter value t */

			tSquared = t * t;
			tCubed = tSquared * t;
			x1 = (ax * tCubed) + (bx * tSquared) + (cx * t) + spline_nodess.at(0)->getCoordX();
			z1 = (az * tCubed) + (bz * tSquared) + (cz * t) + spline_nodess.at(0)->getCoordZ();
			y1 = 0;

			Node* newnode = new Node();
			Id id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(x1, y1, z1);
			Node* result = newnode;



			return result;

		}

		Node* ProcessingFunc::diff_PointOnCubicBezier(std::vector<Node*> spline_nodess, float t, int k){


			float   ax, bx, cx;
			float   az, bz, cz;
			float   tSquared, tCubed;
			double  x1, y1, z1;
			/* calculate the polynomial coefficients */



			Node* n0 = spline_nodess.at(0);
			Node* n1 = spline_nodess.at(1);
			Node* n2 = spline_nodess.at(2);
			Node* n3 = spline_nodess.at(3);


			cx = 3.0 * (spline_nodess.at(1)->getCoordX() - spline_nodess.at(0)->getCoordX());
			bx = 3.0 * (spline_nodess.at(2)->getCoordX() - spline_nodess.at(1)->getCoordX()) - cx;
			ax = spline_nodess.at(3)->getCoordX() - spline_nodess.at(0)->getCoordX() - cx - bx;

			cz = 3.0 * (spline_nodess.at(1)->getCoordZ() - spline_nodess.at(0)->getCoordZ());
			bz = 3.0 * (spline_nodess.at(2)->getCoordZ() - spline_nodess.at(1)->getCoordZ()) - cz;
			az = spline_nodess.at(3)->getCoordZ() - spline_nodess.at(0)->getCoordZ() - cz - bz;

			/* calculate the curve point at parameter value t */

			tSquared = t * t;
			tCubed = tSquared * t;

			x1 = (ax * tSquared) * 3 + (bx * t) * 2 + (cx);
			z1 = (az * tSquared) * 3 + (bz * t) * 2 + (cz);
			y1 = 0;




			Node* newnode = new Node();
			Id id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(x1, y1, z1);
			Node* result = newnode;

			return result;


		}

		Node* ProcessingFunc::perform_rotation(Node* p, double theta, vectors A, vectors B)
		{
			double u1, u2, u3;
			double x, y, z;
			x = p->getCoordX();
			y = p->getCoordY();
			z = p->getCoordZ();

			double x1 = A.a[0], y1 = A.a[1], z1 = A.a[2];
			double x2 = B.a[0], y2 = B.a[1], z2 = B.a[2];

			double u = x2 - x1, v = y2 - y1, w = z2 - z1;
			double t = double(theta)*PI / 180;
			u1 = (x1*(v*v + w*w) + u*(-y1*v - z1*w + u*x + v*y + w*z) + (-x1*(v*v + w*w) + u*(y1*v + z1*w - v*y - w*z) + (v*v + w*w)*x)*cos(t) + sqrt(u*u + v*v + w*w)*(-z1*v + y1*w - w*y + v*z)*sin(t)) / (u*u + v*v + w*w);
			u2 = (y1*(u*u + w*w) + v*(-x1*u - z1*w + u*x + v*y + w*z) + (-y1*(u*u + w*w) + v*(x1*u + z1*w - u*x - w*z) + (u*u + w*w)*y)*cos(t) + sqrt(u*u + v*v + w*w)*(z1*u - x1*w + w*x - u*z)*sin(t)) / (u*u + v*v + w*w);
			u3 = (z1*(u*u + v*v) + w*(-x1*u - y1*v + u*x + v*y + w*z) + (-z1*(u*u + v*v) + w*(x1*u + y1*v - u*x - v*y) + (u*u + v*v)*z)*cos(t) + sqrt(u*u + v*v + w*w)*(-y1*u + x1*v - v*x + u*y)*sin(t)) / (u*u + v*v + w*w);
			p->setCoord(u1, u2, u3);
			return p;

		}

		set<Id> ProcessingFunc::getnodesbypart(const Entity& entity, set<Id> sidnodes, FEModel const& fem) {

			for (auto it = entity.groupElement2D.begin(); it != entity.groupElement2D.end(); ++it) {
				SId sid = fem.getGroupElements2D(*it).get();
				for (auto it = sid.begin(); it != sid.end(); ++it) {
					Element2D const& elem = fem.getElement2D(*it);
					std::vector<Id>node_elem = fem.getElement2D(*it).get();
					for (auto itt = node_elem.begin(); itt != node_elem.end(); ++itt){
						sidnodes.insert(*itt);
					}
				}
			}




			for (auto it = entity.groupElement3D.begin(); it != entity.groupElement3D.end(); ++it) {
				SId sid = fem.getGroupElements3D(*it).get();
				for (auto it = sid.begin(); it != sid.end(); ++it) {
					Element3D const& elem = fem.getElement3D(*it);
					std::vector<Id>node_elem = fem.getElement3D(*it).get();
					for (auto itt = node_elem.begin(); itt != node_elem.end(); ++itt){
						sidnodes.insert(*itt);
					}
				}

			}
			return sidnodes;
		}

		set<Id> ProcessingFunc::getnodesfromentity(const Entity& entity, set<Id> sidnodes, FEModel& fem) {

			for (auto it = entity.groupElement2D.begin(); it != entity.groupElement2D.end(); ++it) {
				SId sid = fem.getGroupElements2D(*it).get();
				for (auto it = sid.begin(); it != sid.end(); ++it) {
					Element2D const& elem = fem.getElement2D(*it);
					std::vector<Id>node_elem = fem.getElement2D(*it).get();
					for (auto itt = node_elem.begin(); itt != node_elem.end(); ++itt){
						sidnodes.insert(*itt);
					}
				}
			}




			for (auto it = entity.groupElement3D.begin(); it != entity.groupElement3D.end(); ++it) {
				SId sid = fem.getGroupElements3D(*it).get();
				for (auto it = sid.begin(); it != sid.end(); ++it) {
					Element3D const& elem = fem.getElement3D(*it);
					std::vector<Id>node_elem = fem.getElement3D(*it).get();
					for (auto itt = node_elem.begin(); itt != node_elem.end(); ++itt){
						sidnodes.insert(*itt);
					}
				}

			}
			return sidnodes;
		}

		double ProcessingFunc::distance(Node a, Node b)
		{
			double dist;
			dist = sqrt((a.getCoordX() - b.getCoordX())*(a.getCoordX() - b.getCoordX()) + (a.getCoordY() - b.getCoordY())*(a.getCoordY() - b.getCoordY()) + (a.getCoordZ() - b.getCoordZ())*(a.getCoordZ() - b.getCoordZ()));
			return dist;
		}


		Node ProcessingFunc::translate(Node c, Node a, Node b, double translate_distance)
		{
			double dist = distance(a, b), ratio;
			double x, y, z;

			ratio = translate_distance / dist;

			x = (b.getCoordX() - a.getCoordX()) * ratio + c.getCoordX();
			y = (b.getCoordY() - a.getCoordY()) * ratio + c.getCoordY();
			z = (b.getCoordZ() - a.getCoordZ()) * ratio + c.getCoordZ();

			Node d;
			d.setCoord(x, y, z);
			return d;
		}


		void ProcessingFunc::translate2(Node& c, Node a, Node b, double translate_distance)
		{
			double dist = distance(a, b), ratio;
			double x, y, z;

			ratio = translate_distance / dist;

			x = (b.getCoordX() - a.getCoordX()) * ratio + c.getCoordX();
			y = (b.getCoordY() - a.getCoordY()) * ratio + c.getCoordY();
			z = (b.getCoordZ() - a.getCoordZ()) * ratio + c.getCoordZ();

			c.setCoord(x, y, z);
		}


		void ProcessingFunc::translate1(Node* c, Node a, Node b, double translate_distance)
		{
			double dist = distance(a, b), ratio;
			double x, y, z, cx, cy, cz;
			ratio = translate_distance / dist;
			cx = c->getCoordX();
			cy = c->getCoordY();
			cz = c->getCoordZ();

			x = (b.getCoordX() - a.getCoordX()) * ratio + cx;
			y = (b.getCoordY() - a.getCoordY()) * ratio + cy;
			z = (b.getCoordZ() - a.getCoordZ()) * ratio + cz;

			c->setCoord(x, y, z);
		}


		void ProcessingFunc::translate_contour(std::map<int, piper::hbm::Contour*> cont_map, int cont_id, double distance, Node a, Node b){

			std::map<int, piper::hbm::Contour*> cmap = cont_map;
			int total_points = cmap[cont_id]->contour_points.size();

			if (cmap[cont_id]->body_region == 9){
			}


			for (int i = 0; i < total_points; i++){
				Node* t = cmap[cont_id]->contour_points.at(i);
				translate1(t, a, b, distance);
			}



		}


		double ProcessingFunc::lagrangeInterpolatingPolynomial(double pos[], double val[], int degree, double desiredPos)
		{
			double retVal = 0;

			for (int i = 0; i < degree; ++i)
			{
				double weight = 1;

				for (int j = 0; j < degree; ++j)
				{
					// The i-th term has to be skipped
					if (j != i)
					{
						weight *= (desiredPos - pos[j]) / (pos[i] - pos[j]);
					}
				}
				retVal += weight * val[i];
			}

			return retVal;
		}


		void ProcessingFunc::rotate_points1(vector<Node*>* selectedPoints, double theta, vectors A, vectors B)
		{
			vector<Node*>* initial;
			vector<Node*>* final;
			initial->clear();
			final->clear();
			initial = selectedPoints;
			for (unsigned int i = 0; i<initial->size(); i++)
				final->push_back(perform_rotation(initial->at(i), theta, A, B));
			initial->clear();
		}


		vector<Node*> ProcessingFunc::rotate_points(vector<Node*> selectedPoints, double theta, vectors A, vectors B)
		{

			vector<Node*> initial, final; initial.clear(); final.clear();
			initial = selectedPoints;
			for (unsigned int i = 0; i < initial.size(); i++){
				final.push_back(perform_rotation(initial[i], theta, A, B));
			}


			initial.clear();
			return final;
		}

		vectors ProcessingFunc::circumcentre(vectors A, vectors B)
		{
			double k1 = (B.mod())*(B.mod())*((A - B).dot(A)) / 2 / (((A - B)*B).mod()) / (((A - B)*B).mod());
			double k2 = (A.mod())*(A.mod())*((B - A).dot(A)) / 2 / (((A - B)*B).mod()) / (((A - B)*B).mod());
			return A.mult(k1) + B.mult(k2);
		}



		std::vector<Node*> ProcessingFunc::rotate_this_contour(std::vector<Node*>* v, double theta, vectors A, vectors B)
		{
			std::vector<Node*> res;
			res.clear();

			for (unsigned int i = 0; i<v->size(); i++)
			{
				res.push_back(perform_rotation(v->at(i), theta, A, B));
			}
			return res;
		}


		void ProcessingFunc::rotate_contours(std::vector<std::vector<Node*>>::iterator FIRST, std::vector<std::vector<Node*>>::iterator LAST, double theta, vectors A, vectors B)
		{

			for (std::vector<vector<Node*>>::iterator iter = FIRST; iter <= LAST; iter++)
			{
				std::vector<Node*> a;
				a = *iter;
				*iter = rotate_this_contour(&a, theta, A, B);
			}

		}


		vectors ProcessingFunc::line_plane_intersect(vector<Node*> PLANE, vectors A, vectors B)
		{
			vectors normal = vectors(PLANE.at(0), PLANE.at(1)).cross(vectors(PLANE.at(1), PLANE.at(2)));
			normal = normal.unit();
			double x = 0;
			double y = 0;
			double z = 0;
			//Id newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", 43));

			//contour_data << point_id << "  " << newid << std::endl;
			Node* a = new Node();
			a->setCoord(x, y, z);

			double lambda = (normal.dot(vectors(PLANE.at(0), a) - A)) / (normal.dot(B - A));

			return A + (B - A).unit().mult(lambda*(B - A).mod());
		}

		void ProcessingFunc::write_delaunay_input_file(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours)
		{
			char fname[512];
			strcpy(fname, filename.c_str());
			char *pch;
			pch = strtok(fname, ".");
			string delaunay_file = string(pch) + ".node";
			string key_file = string(pch) + ".k";


			int num = 0;
			vector<Node*> c_point;
			std::vector<piper::hbm::Contour*> cont_vec;
			if (modify){
				for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
					for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
						if (m_hbm_contours->full_body.at(i).size() == 0){
							for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
								c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
							}
						}
						else{
							for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.size(); k++){
								c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.at(k));
							}
						}
					}
				}
			}
			else{
				for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
					for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
						for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
							c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
						}
					}
				}
			}


			if (c_point.size() != 0)
			{
				ofstream output_file(delaunay_file);
				output_file.precision(12);
				ofstream keyword_file;
				int knum = 1;;
				if (k_file)
				{
					keyword_file.open(key_file);
					keyword_file << "*NODE";
				}

				output_file << c_point.size();
				for (int j = 0; j<c_point.size(); j++)
				{
					output_file << std::endl << num++ << " " << c_point.at(j)->getCoordX() << " " << c_point.at(j)->getCoordY() << " " << c_point.at(j)->getCoordZ();
					keyword_file << std::endl << std::setw(8) << knum++ << std::setw(16) << c_point.at(j)->getCoordX() << std::setw(16) << c_point.at(j)->getCoordY() << std::setw(16) << c_point.at(j)->getCoordZ();
				}
				output_file.close();
				if (k_file)
				{
					keyword_file << std::endl << "*END";
					keyword_file.close();
				}

				c_point.clear();



			}


		}


		void ProcessingFunc::write_delaunay_input_file_2(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours, std::vector<Node> all_bones)
		{
			char fname[512];
			strcpy(fname, filename.c_str());
			char *pch;
			pch = strtok(fname, ".");
			string delaunay_file = string(pch) + ".node";
			string key_file = string(pch) + ".k";


			int num = 0;
			std::vector<Node> c_point;
			std::vector<piper::hbm::Contour*> cont_vec;
			if (modify){
				for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
					for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
						for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->final_contour_points.size(); k++){
							c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->final_contour_points.at(k));
						}
					}
				}
			}
			else{
				for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
					for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
						for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->initial_contour_points.size(); k++){
							c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->initial_contour_points.at(k));
						}
					}
				}
			}

			for (std::vector<Node>::iterator it = all_bones.begin(); it != all_bones.end(); ++it) {
				c_point.push_back(*it);
			}

			if (c_point.size() != 0)
			{

				std::ofstream output_file(delaunay_file);
				output_file.precision(12);
				std::ofstream keyword_file;
				int knum = 1;;
				if (k_file)
				{
					keyword_file.open(key_file);
					keyword_file << "*NODE";
				}

				output_file << c_point.size();
				for (int j = 0; j<c_point.size(); j++)
				{
					output_file << std::endl << num++ << " " << c_point.at(j).getCoordX() << " " << c_point.at(j).getCoordY() << " " << c_point.at(j).getCoordZ();
					keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j).getCoordX() << setw(16) << c_point.at(j).getCoordY() << setw(16) << c_point.at(j).getCoordZ();
				}
				output_file.close();
				if (k_file)
				{
					keyword_file << std::endl << "*END";
					keyword_file.close();
				}

				//		c_point.clear();

				ifstream data(delaunay_file);
				const int MAXLEN = 512;
				char line[MAXLEN];
				data.getline(line, MAXLEN, '\n');
				int nid;
				double x, y, z;

				for (int i = 0; i<c_point.size(); i++)
				{
					for (int j = i + 1; j<c_point.size(); j++)
					{
						if (c_point[i].getCoordX() == c_point[j].getCoordX())
						{
							if (c_point[i].getCoordY() == c_point[j].getCoordY())
							{
								if (c_point[i].getCoordZ() == c_point[j].getCoordZ())
								{
									c_point.erase(c_point.begin() + i);
									i--;
									j--;
									break;
								}
							}
						}
					}
				}
				num = 0;
				std::ofstream data1(delaunay_file);
				data1.precision(12);
				data1 << c_point.size();
				for (int i = 0; i<c_point.size(); i++)
				{
					Node a = c_point.at(i);
					data1 << std::endl << num++ << " " << a.getCoordX() << " " << a.getCoordY() << " " << a.getCoordZ();
				}
				data1.close();
				output_file.close();
				keyword_file.close();


			}


			cont_vec.clear();
			c_point.clear();
		}




		void ProcessingFunc::write_delaunay_input_file_3(string filename, bool k_file, std::vector<Node> all_cont)
		{
			char fname[512];
			strcpy(fname, filename.c_str());
			char *pch;
			pch = strtok(fname, ".");
			string delaunay_file = string(pch) + ".node";
			string key_file = string(pch) + ".k";


			int num = 0;
			vector<Node> c_point;
			std::vector<piper::hbm::Contour*> cont_vec;
			for (int k = 0; k < all_cont.size(); k++){
				c_point.push_back(all_cont.at(k));
			}

			if (c_point.size() != 0)
			{
				ofstream output_file(delaunay_file);
				output_file.precision(12);
				ofstream keyword_file;
				int knum = 1;;
				if (k_file)
				{
					keyword_file.open(key_file);
					keyword_file << "*NODE";
				}

				output_file << c_point.size();
				for (int j = 0; j<c_point.size(); j++)
				{
					output_file << std::endl << num++ << " " << c_point.at(j).getCoordX() << " " << c_point.at(j).getCoordY() << " " << c_point.at(j).getCoordZ();
					keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j).getCoordX() << setw(16) << c_point.at(j).getCoordY() << setw(16) << c_point.at(j).getCoordZ();
				}
				output_file.close();
				if (k_file)
				{
					keyword_file << std::endl << "*END";
					keyword_file.close();
				}

				//		c_point.clear();

				ifstream data(delaunay_file);
				const int MAXLEN = 512;
				char line[MAXLEN];
				data.getline(line, MAXLEN, '\n');
				int nid;
				double x, y, z;

				for (int i = 0; i<c_point.size(); i++)
				{
					for (int j = i + 1; j<c_point.size(); j++)
					{
						if (c_point[i].getCoordX() == c_point[j].getCoordX())
						{
							if (c_point[i].getCoordY() == c_point[j].getCoordY())
							{
								if (c_point[i].getCoordZ() == c_point[j].getCoordZ())
								{
									c_point.erase(c_point.begin() + i);
									i--;
									j--;
									break;
								}
							}
						}
					}
				}

				num = 0;
				ofstream data1(delaunay_file);
				data1.precision(12);
				data1 << c_point.size();
				for (int i = 0; i<c_point.size(); i++)
				{
					Node a = c_point.at(i);
					data1 << std::endl << num++ << " " << a.getCoordX() << " " << a.getCoordY() << " " << a.getCoordZ();
				}
				data1.close();


			}


		}

		void ProcessingFunc::write_delaunay_input_file_hip(string filename, bool k_file, std::vector<Node> c_point)
		{
			char fname[512];
			strcpy(fname, filename.c_str());
			char *pch;
			pch = strtok(fname, ".");
			string delaunay_file = string(pch) + ".node";
			string key_file = string(pch) + ".k";


			int num = 0;

			if (c_point.size() != 0)
			{

				std::ofstream output_file(delaunay_file);
				output_file.precision(12);
				std::ofstream keyword_file;
				int knum = 1;;
				if (k_file)
				{
					keyword_file.open(key_file);
					keyword_file << "*NODE";
				}

				output_file << c_point.size();
				for (int j = 0; j<c_point.size(); j++)
				{
					output_file << std::endl << num++ << " " << c_point.at(j).getCoordX() << " " << c_point.at(j).getCoordY() << " " << c_point.at(j).getCoordZ();
					keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j).getCoordX() << setw(16) << c_point.at(j).getCoordY() << setw(16) << c_point.at(j).getCoordZ();
				}
				output_file.close();
				if (k_file)
				{
					keyword_file << std::endl << "*END";
					keyword_file.close();
				}

				//		c_point.clear();

				ifstream data(delaunay_file);
				const int MAXLEN = 512;
				char line[MAXLEN];
				data.getline(line, MAXLEN, '\n');
				int nid;
				double x, y, z;

				for (int i = 0; i<c_point.size(); i++)
				{
					for (int j = i + 1; j<c_point.size(); j++)
					{
						if (c_point[i].getCoordX() == c_point[j].getCoordX())
						{
							if (c_point[i].getCoordY() == c_point[j].getCoordY())
							{
								if (c_point[i].getCoordZ() == c_point[j].getCoordZ())
								{
									c_point.erase(c_point.begin() + i);
									i--;
									j--;
									break;
								}
							}
						}
					}
				}
				num = 0;
				std::ofstream data1(delaunay_file);
				data1.precision(12);
				data1 << c_point.size();
				for (int i = 0; i<c_point.size(); i++)
				{
					Node a = c_point.at(i);
					data1 << std::endl << num++ << " " << a.getCoordX() << " " << a.getCoordY() << " " << a.getCoordZ();
				}
				data1.close();
				output_file.close();
				keyword_file.close();


			}


			c_point.clear();


		}

		void ProcessingFunc::write_delaunay_input_file_1(string filename, bool k_file, bool modify, HBM_contours* m_hbm_contours, std::vector<Node*> all_bones)
		{
			char fname[512];
			strcpy(fname, filename.c_str());
			char *pch;
			pch = strtok(fname, ".");
			string delaunay_file = string(pch) + ".node";
			string key_file = string(pch) + ".k";


			int num = 0;
			vector<Node*> c_point;
			std::vector<piper::hbm::Contour*> cont_vec;
			if (modify){
				for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
					for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
						if (m_hbm_contours->full_body.at(i).size() == 0){
							for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
								c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
							}
						}
						else{
							for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.size(); k++){
								c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->modified_contour_points.at(k));
							}
						}
					}
				}
			}
			else{
				for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
					for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
						for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->contour_points.size(); k++){
							c_point.push_back(m_hbm_contours->full_body.at(i).at(j)->contour_points.at(k));
						}
					}
				}
			}

			for (std::vector<Node*>::iterator it = all_bones.begin(); it != all_bones.end(); ++it) {
				c_point.push_back(*it);
			}

			if (c_point.size() != 0)
			{
				ofstream output_file(delaunay_file);
				output_file.precision(12);
				ofstream keyword_file;
				int knum = 1;;
				if (k_file)
				{
					keyword_file.open(key_file);
					keyword_file << "*NODE";
				}

				output_file << c_point.size();
				for (int j = 0; j<c_point.size(); j++)
				{
					output_file << std::endl << num++ << " " << c_point.at(j)->getCoordX() << " " << c_point.at(j)->getCoordY() << " " << c_point.at(j)->getCoordZ();
					keyword_file << std::endl << setw(8) << knum++ << setw(16) << c_point.at(j)->getCoordX() << setw(16) << c_point.at(j)->getCoordY() << setw(16) << c_point.at(j)->getCoordZ();
				}
				output_file.close();
				if (k_file)
				{
					keyword_file << std::endl << "*END";
					keyword_file.close();
				}

				//		c_point.clear();

				ifstream data(delaunay_file);
				const int MAXLEN = 512;
				char line[MAXLEN];
				data.getline(line, MAXLEN, '\n');
				int nid;
				double x, y, z;
				/*		while (!data.eof())
				{
				data.getline(line, MAXLEN, '\n');
				istringstream iss_line(line);
				Id node_id;
				iss_line >> node_id >> x >> y >> z;
				Node* a = fem.get<Node>(nid);
				point a(x, y, z, nid);
				c_point.push_back(a);
				}
				data.close();
				*/
				for (int i = 0; i<c_point.size(); i++)
				{
					for (int j = i + 1; j<c_point.size(); j++)
					{
						if (c_point[i]->getCoordX() == c_point[j]->getCoordX())
						{
							if (c_point[i]->getCoordY() == c_point[j]->getCoordY())
							{
								if (c_point[i]->getCoordZ() == c_point[j]->getCoordZ())
								{
									c_point.erase(c_point.begin() + i);
									i--;
									j--;
									break;
								}
							}
						}
					}
				}
				num = 0;
				ofstream data1(delaunay_file);
				data1.precision(12);
				data1 << c_point.size();
				for (int i = 0; i<c_point.size(); i++)
				{
					Node* a = c_point.at(i);
					data1 << std::endl << num++ << " " << a->getCoordX() << " " << a->getCoordY() << " " << a->getCoordZ();
				}
				data1.close();


			}


		}


		void ProcessingFunc::delaunayTetGen(string fileName)
		{
			string command("TetGen.exe ");
			command += fileName;
			ofstream data("Command.txt");
			data << command << endl;
			data.close();
			if (system(command.c_str())){
//				exit(EXIT_SUCCESS);
			}
			else{
				exit(EXIT_FAILURE);
			}
		}


		void ProcessingFunc::readTetNodeListFile(string node_fileName, std::map<Id, int>* hash_tet_node, std::vector<Node*>* tet_node_list){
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


		void ProcessingFunc::readTetListFile(string fileName, std::vector<tet_element>* tet_list, std::map<Id, int>* hash_tet, std::vector<Node*>* tet_node_list, std::map<Id, int>* hash_tet_node, int calc_volume){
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

		
		SId ProcessingFunc::getLandmarks(FEModel& fem, Metadata& m_meta, std::string lname){
			SId nid_content;
			if (m_meta.hasLandmark(lname))
			{
				SId idgroupe = m_meta.landmark(lname).groupNode;
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content = fem.get<GroupNode>(*it)->get();
			}
			return nid_content;
		}
	
}
}