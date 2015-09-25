#include <Eigen/Dense>
#include <Eigen/Core>

//#include <Eigen/Sparse>
#include <iostream>
using namespace Eigen;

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
        unsigned int fittCircle(Ref<MatrixXd> points, std::shared_ptr<VectorXd > center, double& radius,  unsigned int maxIterations=1000, double epsilon=Eigen::NumTraits<double>::dummy_precision());
    }
}
