#ifndef PLANEPOINT_H
#define PLANEPOINT_H

#include <iostream>

namespace piper {
	namespace hbm {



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