#include "mathtools.h"
namespace piper {
    namespace BodyDimPers {


void leastSquarePlane(Ref<MatrixXd> pts, std::shared_ptr<VectorXd> ABC, double& D, double& R, std::shared_ptr<MatrixXd > ptsP ){
	MatrixXd centroid = pts.rowwise() - pts.colwise().mean();
	JacobiSVD<MatrixXd> svd(centroid, ComputeThinU | ComputeThinV);
	MatrixXd::Index minIndex;
	double minSingularValue = svd.singularValues().minCoeff(&minIndex);
	*ABC = svd.matrixV().col(minIndex);
	D=-pts.colwise().mean()*(*ABC);
	R=(svd.matrixU().col(minIndex)*minSingularValue).norm();
	*ptsP = pts - ((pts * (*ABC) ).rowwise()+(VectorXd::Ones((*ABC).cols())*D).transpose())*ABC->transpose();
}

unsigned int fittCircle(Ref<MatrixXd> pts, std::shared_ptr<VectorXd > center, double& radius, unsigned int maxIterations){
    // Compute the average of the data points.
    VectorXd average = pts.colwise().mean();
    *center=average;

    unsigned int iteration;
    for (iteration = 0; iteration < maxIterations; ++iteration)
    {
        // Update the iterates.
        VectorXd current = *center;

        // Compute average L, dL/da, dL/db.
        double averageDiffToCenterNorm = (double)0;

        MatrixXd ptDiffToCenter = pts.rowwise() - *center;
        averageDiffToCenterNorm = (ptDiffToCenter.rowwise().norm()).sum()/pts.rows();

        MatrixXd normalizedDiffToCenter = ptDiffToCenter;
        normalizedDiffToCenter.rowwise().normalize();
        VectorXd sumOfNormalizedDiffToCenter = - normalizedDiffToCenter.colwise().sum();


        *center = average + averageDiffToCenterNorm * sumOfNormalizedDiffToCenter; // this seems pretty strange calculation / shouldn't it be center = center + averagedifftocenternorm * sumofnormalizeddifftocenter ???
        radius = averageDiffToCenterNorm;

        VectorXd diff = *center - current;
        if (diff.sum() < Eigen::NumTraits<double>::dummy_precision() )
        {
            break;
        }
    }

    return ++iteration;
}

    }
}