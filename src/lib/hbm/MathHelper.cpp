#include "MathHelper.h"

#include <math.h>


namespace piper {
	namespace hbm {
		Quaternion::Quaternion( const Quaternion& other) {
			x=other.x;
			y=other.y;
			z=other.z;
			w=other.w;
		}

		Quaternion& Quaternion::operator= (const Quaternion& other) {
			if (this != &other)	{
				x=other.x;
				y=other.y;
				z=other.z;
				w=other.w;
			}
			return (*this);
		}



		Quaternion Quaternion::operator+ (const Quaternion& other) {
			return Quaternion(w+other.w, x+other.x, y+other.y, z+other.z);
		}

		Quaternion Quaternion::operator- (const Quaternion& other) {
			return Quaternion(w-other.w, x-other.x, y-other.y, z-other.z);
		}

		Quaternion Quaternion::operator* (const Quaternion& other) {
			double xx,yy,zz,ww;
			ww=w*other.w - x*other.x - y*other.y - z*other.z;
			xx=w*other.x + x*other.w + y*other.z - z*other.y;
			yy=w*other.y + y*other.w + z*other.x - x*other.z;
			zz=w*other.z + z*other.w + x*other.y - y*other.x;
			return Quaternion(ww, xx, yy, zz);
		}

		Quaternion Quaternion::operator/ (const Quaternion& other) {
			return (*this) * (other.inverse());
		}

		Quaternion& Quaternion::operator+= (const Quaternion& other) {
			x+=other.x;
			y+=other.y;
			z+=other.z;
			w+=other.w;
			return (*this);
		}

		Quaternion& Quaternion::operator-= (const Quaternion& other) {
			x-=other.x;
			y-=other.y;
			z-=other.z;
			w-=other.w;
			return (*this);
		}

		Quaternion& Quaternion::operator*= (const Quaternion& other) {
			double xx,yy,zz,ww;
			ww=w*other.w - x*other.x - y*other.y - z*other.z;
			xx=w*other.x + x*other.w + y*other.z - z*other.y;
			yy=w*other.y + y*other.w + z*other.x - x*other.z;
			zz=w*other.z + z*other.w + x*other.y - y*other.x;
			x=xx;
			y=yy;
			z=zz;
			w=ww;
			return (*this);
		}

		Quaternion& Quaternion::operator/= (const Quaternion& other) {
			(*this) = (*this) * other.inverse();
			return (*this);
		}

		bool Quaternion::operator== (const Quaternion& other) const {
			return (w==other.w && x==other.x && y==other.y && z==other.z) ? true : false;
		}

		bool Quaternion::operator!= (const Quaternion& other) const {
			return (!((*this)==other));
		}


		double Quaternion::norm() const {
			return (w*w + x*x + y*y + z*z);
		}

		double Quaternion::magnitude() const {
			return (sqrt(norm()));
		}

		Quaternion Quaternion::scale( double s) const{
			return Quaternion( s*w, s*x, s*y, s*z);
		}

		Quaternion Quaternion::inverse( ) const{
			return conjugate().scale( 1/ norm());
		}

		Quaternion Quaternion::conjugate( ) const{
			return Quaternion( w, -x, -y, -z);
		}

		Quaternion Quaternion::unitQuaternion() const{
			return (*this).scale( 1 / this->magnitude());
		}

		void Quaternion_from_matrotation( Quaternion& q, const double* rot) {
			//https://software.intel.com/sites/default/files/m/d/4/1/d/8/293748.pdf
			double scale, trace;
			//
			trace=rot[0 * 3 + 0] + rot[1 * 3 + 1] + rot[2 * 3 + 2];
			if (trace >0.0) {
				scale=0.5 / sqrt( trace + 1.0);
				q.w = 0.25 / scale;
				q.x = ( rot[1 * 3 + 2] - rot[2 * 3 + 1] ) * scale;
				q.y = ( rot[2 * 3 + 0] - rot[0 * 3 + 2] ) * scale;
				q.z = ( rot[0 * 3 + 1] - rot[1 * 3 + 0] ) * scale;
			}
			else {
				if (rot[0 * 3 + 0] > rot[1 * 3 + 1] && rot[0 * 3 + 0] > rot[2 * 3 + 2]) {
					double t = ( rot[0 * 3 + 0] - ( rot[1 * 3 + 1] + rot[2 * 3 + 2] ) ) + 1.0;
					scale = 1 /sqrt(t) * 0.5;
					q.w= ( rot[1 * 3 + 2] + rot[2 * 3 + 1] ) * scale;
					q.x = scale * t;
					q.y = ( rot[1 * 3 + 0] + rot[0 * 3 + 1] ) * scale;					
					q.z = ( rot[2 * 3 + 0] - rot[0 * 3 + 2] ) * scale;				
				}
				else if ( rot[1 * 3 + 1] > rot[2 * 3 + 2] ) {
					double t = ( rot[1 * 3 + 1] - ( rot[2 * 3 + 2] + rot[0 * 3 + 0] ) ) + 1.0;
					scale = 1 /sqrt(t) * 0.5;
					q.w = ( rot[2 * 3 + 0] - rot[0 * 3 + 2] ) * scale;
					q.x = ( rot[0 * 3 + 1] + rot[1 * 3 + 0] ) * scale;
					q.y = scale * t;
					q.z = ( rot[1 * 4 + 2] + rot[2 * 3 + 1] ) * scale; 		
				}
				else {
					double t = - rot[0 * 3 + 0] - rot[1 * 3 + 1] + rot[2 * 3 + 2] + 1.0;
					scale = 1 /sqrt(t) * 0.5;
					q.w = ( rot[0 * 3 + 1] - rot[1 * 3 + 0] ) * scale;
					q.x = ( rot[2 * 3 + 0] + rot[0 * 3 + 2] ) * scale;
					q.y = ( rot[1 * 3 + 2] + rot[2 * 3 + 1] ) * scale;
					q.z = scale * t;
				}
			}
		}


		void Quaternion_to_matrotation( const Quaternion& q, double* rot) {
			double x2 = q.x + q.x;
			double y2 = q.y + q.y;
			double z2 = q.z + q.z;
			{
				double xx2 = q.x * x2;
				double yy2 = q.y * y2;
				double zz2 = q.z * z2;
				rot[0*3+0] = 1.0 - yy2 - zz2;
				rot[1*3+1] = 1.0 - xx2 - zz2;
				rot[2*3+2] = 1.0 - xx2 - yy2;
			}
			{
				double yz2 = q.y * z2;
				double wx2 = q.w * x2;
				rot[2*3+1] = yz2 - wx2;
				rot[1*3+2] = yz2 + wx2;
			}
			{
				double xy2 = q.x * y2;
				double wz2 = q.w * z2;
				rot[1*3+0] = xy2 - wz2;
				rot[0*3+1] = xy2 + wz2;
			}
			{
				double xz2 = q.x * z2;
				double wy2 = q.w * y2;
				rot[0*3+2] = xz2 - wy2;
				rot[2*3+0] = xz2 + wy2;
			}
		}


		Vector::Vector( const Nodecoord& a, const Nodecoord& b) {
			m_vx = b.getX() - a.getX();
			m_vy = b.getY() - a.getY();
			m_vz = b.getZ() - a.getZ();
		}

		bool Vector::operator==(const Vector& other) const {
			return(m_vx == other.m_vx && m_vy == other.m_vy && m_vy == other.m_vy) ? true : false;
		}

		bool Vector::operator!=(const Vector& other) const {
			return (!((*this)==other));
		}

		Vector Vector::operator+( const Vector& other) {
			    return Vector( m_vx + other.m_vx, m_vy + other.m_vy, m_vz + other.m_vz);
		}

		Vector Vector::operator-( const Vector& other) {
			return Vector( m_vx - other.m_vx, m_vy - other.m_vy, m_vz - other.m_vz);
		}

		Vector Vector::operator+(double scalar) {
			return Vector( m_vx + scalar, m_vy + scalar, m_vz + scalar);
		}

		Vector Vector::operator-(double scalar) {
			return Vector( m_vx - scalar, m_vy - scalar, m_vz - scalar);
		}

		Vector Vector::operator*(double scalar) {
			return Vector( m_vx * scalar, m_vy * scalar, m_vz * scalar);
		}

		Vector Vector::operator/(double scalar) {
			return Vector( m_vx / scalar, m_vy / scalar, m_vz / scalar);
		}

		Vector Vector::cross(Vector other) {
			    return Vector( m_vy * other.m_vz - m_vz * other.m_vy,
							   m_vz * other.m_vx - m_vx * other.m_vz,
                               m_vx * other.m_vy - m_vy * other.m_vx);
		}

		double Vector::dot(Vector other) {
			    return (m_vx * other.m_vx + m_vy * other.m_vy + m_vz * other.m_vz);
		}

		double Vector::norm() const{
			return sqrt( m_vx*m_vx + m_vy*m_vy + m_vz*m_vz );
		}

		Vector Vector::normalize() {
			double n = norm();
			return Vector( m_vx/n,  m_vy/n, m_vz/n); 
		}

	}
}