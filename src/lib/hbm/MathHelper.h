#ifndef MATHHELPER__H
#define MATHHELPER__H

#include "Node.h"


#include <math.h>

namespace piper {
	namespace hbm {


		class Quaternion {
		public:
			Quaternion(): w(0.0), x(0.0), y(0.0), z(0.0) {}
			Quaternion( double w, double x, double y, double z): w(w), x(x), y(y), z(z) {}
			Quaternion( const Quaternion& other);
			~Quaternion() {};
			// compute quaternion from matrice 3*3 that represent a rotation

			// compute matrice 3*3 from quaternion that represent a rotation

			// operator
			Quaternion& operator= (const Quaternion& other);
			Quaternion operator+ (const Quaternion& other);
			Quaternion operator- (const Quaternion& other);
			Quaternion operator* (const Quaternion& other);
			Quaternion operator/ (const Quaternion& other);
			Quaternion& operator+= (const Quaternion& other);
			Quaternion& operator-= (const Quaternion& other);
			Quaternion& operator*= (const Quaternion& other);
			Quaternion& operator/= (const Quaternion& other);
			bool operator== (const Quaternion& other) const;
			bool operator!= (const Quaternion& other) const;

			double norm() const;
			double magnitude() const;
			Quaternion scale( double s) const;
			Quaternion inverse( ) const;
			Quaternion conjugate( ) const;
			Quaternion unitQuaternion() const;



			double w;
			double x;
			double y;
			double z;

		};

		void Quaternion_from_matrotation( Quaternion& q, const double* rot);
		void Quaternion_to_matrotation( const Quaternion& q, double* rot);


		class Vector {
		public:
			Vector() {}
			Vector(double vx, double vy, double vz): m_vx(vx),  m_vy(vy),  m_vz(vz) {} 
			Vector( const Nodecoord& a, const Nodecoord& b);
			bool operator==(const Vector& other) const;
			bool operator!= (const Vector& other) const;
			Vector operator+( const Vector& other);
			Vector operator-( const Vector& other);
			Vector operator+(double scalar);
			Vector operator-(double scalar);
			Vector operator*(double scalar);
			Vector operator/(double scalar);
			Vector cross(Vector other);
			double dot(Vector other);
			double norm() const;
			Vector normalize();

		private:
			double m_vx;
			double m_vy;
			double m_vz;

		};

	}

}


#endif