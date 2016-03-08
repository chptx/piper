#include "SpaceTransform.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		SpaceTransform::SpaceTransform() {
		}

		SpaceTransform::~SpaceTransform()
		{
		}

		Eigen::Vector3d SpaceTransform::ApplyRotation3d(Eigen::Vector3d coordinate, double angle, Eigen::MatrixXd axis){
				double u1, u2, u3;
				double x, y, z;
				x = coordinate(0,0);
				y = coordinate(1,0);
				z = coordinate(2,0);

				double x1 = axis(0,0), y1 = axis(0,1), z1 = axis(0,2);
				double x2 = axis(1,0), y2 = axis(1,1), z2 = axis(1,2);

				double u = x2 - x1, v = y2 - y1, w = z2 - z1;
				double t = double(angle)*PI / 180;
				u1 = (x1*(v*v + w*w) + u*(-y1*v - z1*w + u*x + v*y + w*z) + (-x1*(v*v + w*w) + u*(y1*v + z1*w - v*y - w*z) + (v*v + w*w)*x)*cos(t) + sqrt(u*u + v*v + w*w)*(-z1*v + y1*w - w*y + v*z)*sin(t)) / (u*u + v*v + w*w);
				u2 = (y1*(u*u + w*w) + v*(-x1*u - z1*w + u*x + v*y + w*z) + (-y1*(u*u + w*w) + v*(x1*u + z1*w - u*x - w*z) + (u*u + w*w)*y)*cos(t) + sqrt(u*u + v*v + w*w)*(z1*u - x1*w + w*x - u*z)*sin(t)) / (u*u + v*v + w*w);
				u3 = (z1*(u*u + v*v) + w*(-x1*u - y1*v + u*x + v*y + w*z) + (-z1*(u*u + v*v) + w*(x1*u + y1*v - u*x - v*y) + (u*u + v*v)*z)*cos(t) + sqrt(u*u + v*v + w*w)*(-y1*u + x1*v - v*x + u*y)*sin(t)) / (u*u + v*v + w*w);
				Eigen::Vector3d rotatedpoint;
				rotatedpoint << u1
					, u2
					, u3;
				return rotatedpoint;
		}

		double SpaceTransform::lagrangeInterpolatePoly(double pos[], double val[], int degree, double desiredPos)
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


	}
}