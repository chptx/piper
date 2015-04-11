#ifndef MATHHELPER__H
#define MATHHELPER__H

#include "NodeCoord.h"
#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif



#include <math.h>
#include <array>

namespace piper {
	namespace hbm {
		/*!< array of 9 double for orientation in row-major format*/
		typedef std::array < double     , 9         > Orient;

		class HBM_EXPORT Quaternion {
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

		HBM_EXPORT void Quaternion_from_matrotation( Quaternion& q, Orient& rot);
		HBM_EXPORT void Quaternion_to_matrotation( const Quaternion& q, Orient& rot);


		class HBM_EXPORT Vector {
		public:
			Vector() {}
			Vector(double vx, double vy, double vz): vx(vx), vy(vy), vz(vz) {} 
			Vector( const Nodecoord& a, const Nodecoord& b);
			bool operator==(const Vector& other) const;
			bool operator!= (const Vector& other) const;
			Vector operator+( const Vector& other);
			Vector operator-( const Vector& other);
			Vector operator-( );
			Vector operator+(double scalar);
			Vector operator-(double scalar);
			Vector operator*(double scalar);
			Vector operator/(double scalar);
			Vector cross(Vector other);
			double dot(Vector other);
			double norm() const;
			Vector normalize();


			double vx;
			double vy;
			double vz;

		};

	}

}


#endif