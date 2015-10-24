#include "Contour.h"
#include <math.h>
#include "spline.h"
#include <algorithm>
#include "hbm/Metadata.h"


using namespace std;

namespace piper {
	namespace hbm {

		double distance(Node* a, Node* b)
		{
			double dist;
			dist = sqrt((a->getCoordX()-b->getCoordX())*(a->getCoordX()-b->getCoordX())+(a->getCoordY()-b->getCoordY())*(a->getCoordY()-b->getCoordY())+(a->getCoordZ()-b->getCoordZ())*(a->getCoordZ()-b->getCoordZ()));
			return dist;
		}

		Nodecoord translate(Node* c, Node *a, Node* b, double translate_distance){
			
			double dist = piper::hbm::distance(a,b), ratio;
			double x,y,z;
			
			ratio = translate_distance/dist;

			x = (b->getCoordX() - a->getCoordX()) * ratio + c->getCoordX();
			y = (b->getCoordY() - a->getCoordY()) * ratio + c->getCoordY();
			z = (b->getCoordZ() - a->getCoordZ()) * ratio + c->getCoordZ();
			Nodecoord XYZ = Nodecoord(x,y,z);
			
			return XYZ;
		}

		int Plane::max_id = 1;
		int contour_base::max_id = 1;

		circle::circle()
		{
		}
		
		circle::circle(Node* centre_point, Plane* plane, const Frame* clcs, const double& cR1)
		{
			centre = centre_point;
			circle_plane = plane;
			set_lcs(clcs);
			R1 = cR1;
			
		}

		circle::circle(Node* centre_point, Plane* plane, const Frame* clcs, const double& cR1, const double& cR2)
		{
			centre = centre_point;
			circle_plane = plane;
			set_lcs(clcs);
			R1 = cR1;
			R2 = cR2;
		}

		polyline::polyline()
		{
		
		}
		
		polyline::polyline(const vector<Node*>& pi): Pi(pi)
		{
		
		}

		spline_base::spline_base()
		{
		}
		
		spline_base::spline_base(enum spline_type spline_type1, const vector<Node*>& pi1, const vector<double>& ui1) : type(spline_type1), Pi(pi1), Ui(ui1)
		{
		
		}
		
		spline_base::~spline_base()
		{
		}

		void spline_base::generate_cubic_spline_SPs(int num)
		{
			Si.clear();
			
			vector<double> u;
		
			Matrix b_mat(4,3);
			
			b_mat(0,0) = Ci[0]->getCoordX();
			b_mat(0,1) = Ci[0]->getCoordY();
			b_mat(0,2) = Ci[0]->getCoordZ();
		
			b_mat(1,0) = Ci[1]->getCoordX();
			b_mat(1,1) = Ci[1]->getCoordY();
			b_mat(1,2) = Ci[1]->getCoordZ();
		
			b_mat(2,0) = Ci[2]->getCoordX();
			b_mat(2,1) = Ci[2]->getCoordY();
			b_mat(2,2) = Ci[2]->getCoordZ();
		
			b_mat(3,0) = Ci[3]->getCoordX();
			b_mat(3,1) = Ci[3]->getCoordY();
			b_mat(3,2) = Ci[3]->getCoordZ();
			
		
			Matrix m(4,4);	// M for bezier spline
			// Row 1
			m(0,0) = -1.0;
			m(0,1) = 3.0;
			m(0,2) = -3.0;
			m(0,3) = 1.0;
			// Row 2
			m(1,0) = 3.0;
			m(1,1) = -6.0;
			m(1,2) = 3.0;
			m(1,3) = 0.0;
			// Row 3
			m(2,0) = -3.0;
			m(2,1) = 3.0;
			m(2,2) = 0.0;
			m(2,3) = 0.0;
			// Row 4
			m(3,0) = 1.0;
			m(3,1) = 0.0;
			m(3,2) = 0.0;
			m(3,3) = 0.0;
		
			Matrix Nf(4,4);	// Nf for four point form
			// Row 1
			Nf(0,0) = -9.0/2.0;
			Nf(0,1) = 27.0/2.0;
			Nf(0,2) = -27.0/2.0;
			Nf(0,3) = 9.0/2.0;
			// Row 2
			Nf(1,0) = 9.0;
			Nf(1,1) = -45.0/2.0;
			Nf(1,2) = 18.0;
			Nf(1,3) = -9.0/2.0;
			// Row 3
			Nf(2,0) = -11.0/2.0;
			Nf(2,1) = 9.0;
			Nf(2,2) = -9.0/2.0;
			Nf(2,3) = 1.0;
			// Row 4
			Nf(3,0) = 1.0;
			Nf(3,1) = 0.0;
			Nf(3,2) = 0.0;
			Nf(3,3) = 0.0;
		
		
			for (int i=0; i<num; i++){
		
				double ui = (double) i/(num-1);
		
				Matrix U((1,4));
		
				U(0,0) = ui*ui*ui;
				U(0,1) = ui*ui;
				U(0,2) = ui;
				U(0,3) = 1.0;
		
				Matrix mat_temp(1,4),mat_temp1(4,3), p_u(1,3);
		
				mat_temp = U * m;
		
				p_u = mat_temp * b_mat;

				Id newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", ++max_contour_node_id));
				
				Node* p = new Node(newid, p_u(0,0),p_u(0,1),p_u(0,2));
		
				Si.push_back(p);
			}
		
		}

		cubic_interp_spline::cubic_interp_spline() : spline_base()
		{
		}
		
		cubic_interp_spline::cubic_interp_spline(const vector<Node*> & pi, const vector<double>& ui) : spline_base(CUBIC_INTERP, pi, ui)
		{
		
			Ci.resize(0);
			// matrix M inverse for Bezier spline
			Matrix m_inv(4,4);	// M inverse for bezier spline
			// Row 1
			m_inv(0,0) = 0.0;
			m_inv(0,1) = 0.0;
			m_inv(0,2) = 0.0;
			m_inv(0,3) = 1.0;
			// Row 2
			m_inv(1,0) = 0.0;
			m_inv(1,1) = 0.0;
			m_inv(1,2) = 1/3.0;
			m_inv(1,3) = 1.0;
			// Row 3
			m_inv(2,0) = 0.0;
			m_inv(2,1) = 1/3.0;
			m_inv(2,2) = 2/3.0;
			m_inv(2,3) = 1.0;
			// Row 4
			m_inv(3,0) = 1.0;
			m_inv(3,1) = 1.0;
			m_inv(3,2) = 1.0;
			m_inv(3,3) = 1.0;
		
			Matrix u_mat(4,4);	// U matrix using the input u values
			Matrix u_mat_inv(4,4);	// inverse U matrix above
		
			// Row 1
			u_mat(0,0) = ui[0]*ui[0]*ui[0];
			u_mat(0,1) = ui[0]*ui[0];
			u_mat(0,2) = ui[0];
			u_mat(0,3) = 1.0;
			// Row 2
			u_mat(1,0) = ui[1]*ui[1]*ui[1];
			u_mat(1,1) = ui[1]*ui[1];
			u_mat(1,2) = ui[1];
			u_mat(1,3) = 1.0;
			// Row 3
			u_mat(2,0) = ui[2]*ui[2]*ui[2];
			u_mat(2,1) = ui[2]*ui[2];
			u_mat(2,2) = ui[2];
			u_mat(2,3) = 1.0;
			// Row 4
			u_mat(3,0) = ui[3]*ui[3]*ui[3];
			u_mat(3,1) = ui[3]*ui[3];
			u_mat(3,2) = ui[3];
			u_mat(3,3) = 1.0;
		
			u_mat_inv = u_mat.Inv();
		
			Matrix mat_inter(4,4);	// m_inv * u_mat_inv   // u_mat_inv is the N matrix
		
			Matrix b_mat(4,3);	// B the control points matrix
		
			mat_inter = m_inv * u_mat_inv;
		
			Matrix p_mat(4,3); // Four points matrix
		
			p_mat(0,0) = pi[0]->getCoordX();
			p_mat(0,1) = pi[0]->getCoordY();
			p_mat(0,2) = pi[0]->getCoordZ();
		
			p_mat(1,0) = pi[1]->getCoordX();
			p_mat(1,1) = pi[1]->getCoordY();
			p_mat(1,2) = pi[1]->getCoordZ();
		
			p_mat(2,0) = pi[2]->getCoordX();
			p_mat(2,1) = pi[2]->getCoordY();
			p_mat(2,2) = pi[2]->getCoordZ();
		
			p_mat(3,0) = pi[3]->getCoordX();
			p_mat(3,1) = pi[3]->getCoordY();
			p_mat(3,2) = pi[3]->getCoordZ();
		
			b_mat = mat_inter * p_mat;
			
			Id newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", ++max_contour_node_id));
			Node* p = new Node(newid,b_mat(0,0),b_mat(0,1),b_mat(0,2));
			Ci.push_back(p);

			newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", ++max_contour_node_id));
			Node* q = new Node(newid,b_mat(1,0),b_mat(1,1),b_mat(1,2));
			Ci.push_back(q);

			newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", ++max_contour_node_id));
			Node* r = new Node(newid,b_mat(2,0),b_mat(2,1),b_mat(2,2));
			Ci.push_back(r);

			newid = Node::getIdfromIdFormat(IdFormat("Contour_Nodes", ++max_contour_node_id));
			Node* s = new Node(newid,b_mat(3,0),b_mat(3,1),b_mat(3,2));
			Ci.push_back(s);
		
		
		}

		piecewise_cubic_spline::piecewise_cubic_spline(const vector<Node*>& pi, const vector<double>& ui) : spline_base(PIECEWISE_CUBIC, pi, ui)
		{
		}
		
		piecewise_cubic_spline::piecewise_cubic_spline(): spline_base()
		{
		}

		contour_base::contour_base(int id1, int sequence_no1, enum contour_type_t Type) : id(id1), sequence_no(sequence_no1), contour_type(Type)
		{
			m_id = id;
		}
		
		contour_base::contour_base(int id1, int sequence_no1, enum contour_type_t Type1, const vector<Node*>& contour_points1) : id(id1), sequence_no(sequence_no1), contour_type(Type1), contour_points(contour_points1)
		{
			m_id = id;
		}
		
		contour_base::contour_base()
		{
			m_id = id;
		}

		contour_base::~contour_base()
		{
			m_id = id;
		}
		
		void contour_base::enlarge_contour(double del)
		{
			if(modified_contour_points.size()==0)
			{
				modified_contour_points = contour_points;
			
				for(int i=0; i<contour_points.size(); i++)
				{
					modified_contour_points[i]->getCoordX() =(contour_points[i]->getCoordX() - centroid->getCoordX())*del+centroid->getCoordX();
					modified_contour_points[i]->getCoordY() =(contour_points[i]->getCoordY() - centroid->getCoordY())*del+centroid->getCoordY();
					modified_contour_points[i]->getCoordZ() =(contour_points[i]->getCoordZ() - centroid->getCoordZ())*del+centroid->getCoordZ();
				}
			}
			else
			{
				for(int i=0; i<contour_points.size(); i++)
				{
					modified_contour_points[i]->getCoordX() =(modified_contour_points[i]->getCoordX() - centroid->getCoordX())*del+centroid->getCoordX();
					modified_contour_points[i]->getCoordY() =(modified_contour_points[i]->getCoordY() - centroid->getCoordY())*del+centroid->getCoordY();
					modified_contour_points[i]->getCoordZ() =(modified_contour_points[i]->getCoordZ() - centroid->getCoordZ())*del+centroid->getCoordZ();
				}
			}
		}

		void contour_base::translate_contour(Node *a, Node *b, double translate_distance)
		{
		}

		/*void circle_contour::generate_circle(bool modify=false)
		{
		
		}*/

		void circle_contour::translate_contour(Node *a, Node *b, double translate_distance)
		{
			double x,y,z;
			int vec_size = contour_points.size();
			int next_id = max_id+1;
			
			bool mflag = true;
			if(modified_contour_points.size()!=0)
				mflag = false;

			if(mflag)
			{
				modified_centroid->setCoord(translate(centroid, a, b, translate_distance));
			}

			else
			{
				c_modified.get_circle_plane()->p1->setCoord(translate(c_modified.get_circle_plane()->p1, a, b, translate_distance));
				c_modified.get_circle_plane()->p2 ->setCoord(translate(c_modified.get_circle_plane()->p2, a, b, translate_distance));
				c_modified.get_circle_plane()->p3->setCoord(translate(c_modified.get_circle_plane()->p3, a, b, translate_distance));
				c_modified.get_centre()->setCoord(translate(c_modified.get_centre(), a, b, translate_distance));
				//generate_circle(true);
				modified_centroid->setCoord(translate(modified_centroid, a, b, translate_distance));
			}
		}
		
		void contour_base::centroid_calculation()
		{
			centroid->getCoordX() = 0;
			centroid->getCoordY() = 0;
			centroid->getCoordZ() = 0;
			for(int i=0; i<contour_points.size(); i++)
			{
				centroid->getCoordX() = centroid->getCoordX() + contour_points[i]->getCoordX();
				centroid->getCoordY() = centroid->getCoordY() + contour_points[i]->getCoordY();
				centroid->getCoordZ() = centroid->getCoordZ() + contour_points[i]->getCoordZ();
			}
			centroid->getCoordX() = centroid->getCoordX()/contour_points.size(); 
			centroid->getCoordY() = centroid->getCoordY()/contour_points.size(); 
			centroid->getCoordZ() = centroid->getCoordZ()/contour_points.size();
			modified_centroid = centroid;
		}

		circle_contour::circle_contour(int id, int sequence_no, const vector<Node*>& contour_points, const circle& cc): contour_base(id, sequence_no, CIRCLE_CONTOUR, contour_points), c(cc)
		{

		}
		
		circle_contour::circle_contour(int cid, int sequ_no, const circle& cc): contour_base(id, sequence_no, CIRCLE_CONTOUR), c(cc)
		{
			id = cid;
			sequence_no = sequ_no;
			circle a = get_c_modified();
			plane = a.get_circle_plane();
			lcs = a.get_lcs();
			contour_type = CIRCLE_CONTOUR;
			c_modified = cc;
		}

		circle_contour::circle_contour()
		{
		}
		
		void circle_contour::generate_contour(const vector<Node*>&)
		{
			
		}

		void polyline_contour::generate_contour(const vector<Node*>&)
		{
			
		}

		polyline_contour::polyline_contour()
		{
		}
		
		polyline_contour::polyline_contour(int id, int sequence_no, const vector<Node*>& contour_points, const polyline& poly) : contour_base(id, sequence_no, POLYLINE_CONTOUR, contour_points), p(poly)
		{
		
		}
		
		polyline_contour::polyline_contour(int cid, int sequ_no, const polyline& poly): contour_base(id, sequence_no, POLYLINE_CONTOUR), p(poly)
		{
			id = cid;
			sequence_no = sequ_no;
			polyline a = get_p();
			contour_points = a.get_Pi();
			contour_type = POLYLINE_CONTOUR;
			centroid_calculation();
			
		}

		void polyline_contour::add_point(Node* p)
		{
			contour_points.push_back(p);
		}
		
		void polyline_contour::add_point_vec(const vector<Node*>& p_vec)
		{
			contour_points.insert(contour_points.end(), p_vec.begin(), p_vec.end());
		}
		
		void polyline_contour::set_p_modified(const polyline& poly)
		{
			p_modified = poly;
		}

		void cubic_interp_spline_contour::generate_contour(const vector<Node*>&)
		{
		}

		cubic_interp_spline_contour::cubic_interp_spline_contour()
		{
		}

		cubic_interp_spline_contour::cubic_interp_spline_contour(int id, int sequence_no, const cubic_interp_spline& cubic_spline) : contour_base(id, sequence_no, CUBIC_INTERP_SPLINE_CONTOUR), s(cubic_spline)
		{
			
		}
		
		cubic_interp_spline_contour::cubic_interp_spline_contour(int id, int sequence_no, const cubic_interp_spline& cubic_spline, int num) : contour_base(id, sequence_no, CUBIC_INTERP_SPLINE_CONTOUR), s(cubic_spline)
		{
			s.generate_cubic_spline_SPs(num);
			contour_points = s.get_Si();
			contour_type = contour_type_t::CUBIC_INTERP_SPLINE_CONTOUR;
		}
		
		piecewise_cubic_spline_contour::piecewise_cubic_spline_contour()
		{
		}

		void piecewise_cubic_spline_contour::generate_contour(const vector<Node*>&)
		{
		}
		
		cubic_interp_spline_contour::cubic_interp_spline_contour(int id, int sequence_no, const vector<Node*>& contour_points, const cubic_interp_spline& cubic_spline) : contour_base(id, sequence_no, CUBIC_INTERP_SPLINE_CONTOUR)
		{
		
		}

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

		
		
	}
}