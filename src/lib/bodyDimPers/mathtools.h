#include <Eigen/Dense>
#include <Eigen/Core>

//#include <Eigen/Sparse>
#include <iostream>
using namespace Eigen;
#include <vector>
#include <map>
#include <memory>

namespace piper {
    namespace BodyDimPers {


        /** \brief computing least square plane for input parameter points pts, returning the normal vector ABC, solution coefficient D, 
         *
         */
        void leastSquarePlane(Ref<MatrixXd> pts, std::shared_ptr<VectorXd> ABC, double& D, double& R, std::shared_ptr<MatrixXd > ptsP );

        /** Compute the least square circle \param center \param radius which best fits the \param points. It uses a maximum number of \param maxIterations for the fixed-point algorithm.
         * \see Theory from http://www.geometrictools.com/Documentation/LeastSquaresFitting.pdf
         * @return the effective number of iteration of the fixed-point algorithm.
         */
        unsigned int fitCircle(Ref<MatrixXd> points, std::shared_ptr<VectorXd > center, double& radius,  unsigned int maxIterations=1000, double epsilon=Eigen::NumTraits<double>::dummy_precision());

        void distancePointsSetToPlane(std::vector<unsigned int>& pointsSet, std::shared_ptr<std::vector<VectorXd> > coords,  std::shared_ptr<VectorXd> planeNormal, double D, std::map<double,unsigned int>& distanceMap);        

        bool getClosestOpposingSidePointsToPlane(std::map<double,unsigned int>& distanceMap,std::shared_ptr<std::vector<VectorXd> > coords,  std::shared_ptr<VectorXd> planeNormal, double D, unsigned int& o_pointA, unsigned int& o_pointB );
        void computeLinePlaneIntersection(unsigned int pointA, unsigned int pointB, std::shared_ptr<std::vector<VectorXd> > coords, std::shared_ptr<VectorXd> planeNormal, double D, std::shared_ptr<VectorXd> intersectionPt);
    }
}
