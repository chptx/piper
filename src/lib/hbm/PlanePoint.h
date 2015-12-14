#ifndef PLANEPOINT_H
#define PLANEPOINT_H

#include <iostream>

namespace piper {
	namespace hbm {


		/*
		class Plane_r {
		//private:
		public:
		static int max_id;

		mutable int id;

		double a, b, c, d;		// coefficients of plane equation "ax + by + cz + d = 0"
		Node p1, p2, p3, p4;

		//coord_system_t cs_base;



		public:

		Plane_r();

		Plane_r(double a, double b, double c, double d);		// construct plane_t with specified coefficients

		Plane_r(double x1, double y1, double z1,
		double x2, double y2, double z2,
		double x3, double y3, double z3);						// construct plane_t passing through specified 3 points

		Plane_r(const Node& p1, Node& p2, const Node& p3);		// construct plane_t passing through specified 3 points
		//plane_t(const point& p1, const point& p2, const point& p3, const point& p4);		// construct plane_t passing through specified 4 points

		Plane_r(double px, double py, double pz,				// construct plane_t passing through specified point p
		double nx, double ny, double nz);				// and with specified normal vector n

		static int get_next_id();

		void set_id(int) const;

		//void set_base_cs(const coord_system_t&);

		void translate(double, double, double);

		//	void translate(double, double, double, const coord_system_t&);

		void rotateX(double);
		void rotateY(double);
		void rotateZ(double);

		//	void rotateX(double, const coord_system_t&);
		//	void rotateY(double, const coord_system_t&);
		//	void rotateZ(double, const coord_system_t&);

		void transform(const double*);		// apply to this plane_t the 3D transformation
		// specified by 4x4 (homogenous) matrix in argument buffer (row-major)

		//	double distance(const point&) const;
		//	point projection(const point&) const;
		bool on_positive_side(double, double, double) const;

		//	point_t ray_intersection(const point_t& P1, const point_t& P2) const;		// compute point of intersection of ray (P2 - P1)
		// and plane and return
		//	void generate_disp_quad();	// generate a 4-point quad for visual representation of plane from 3 plane points
		//	void oglDraw(const COpenGLControl*) const;

		//	operator CString() const;			// get a descriptive CString to be used e.g. populating corresponding entry in CToolboxDialog

		vector<Node> Plane_r::get_3points(); // Get the three points (p1, p2 and p3)
		};


		*/


		class PlanePoint {
		public:
			PlanePoint(): m_a(0), m_b(0), m_c(0), m_d(0) {};
			PlanePoint(double a, double b, double c, double d): m_a(a), m_b(b), m_c(c), m_d(d) {}; 
			double& getA() {return m_a;};
			double& getB() {return m_b;};
			double& getC() {return m_c;};
			double& getD() {return m_d;};
			const double& getA() const {return m_a;};
			const double& getB() const {return m_b;};
			const double& getC() const {return m_c;};
			const double& getD() const {return m_d;};
		private:
			double m_a;
			double m_b;
			double m_c;
			double m_d;
		};
        inline std::ostream& operator << (std::ostream& ostr, PlanePoint const& plane) {return ostr<<plane.getA()<<" "<<plane.getB()<<" "<<plane.getC()<<" "<<plane.getD();}

	}
}

#endif