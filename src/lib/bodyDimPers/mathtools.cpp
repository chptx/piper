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

unsigned int fittCircle(Ref<MatrixXd> pts, std::shared_ptr<VectorXd > center, double& radius,  unsigned int maxIterations, double epsilon)
{
    // Compute the average of the data points.
    VectorXd average = pts.colwise().mean();
    *center=average;
    double diffValue=0;
    unsigned int iteration;
    for (iteration = 0; iteration < maxIterations; ++iteration)
    {
        // Update the iterates.
        VectorXd current = *center;

        // Compute average L, dL/da, dL/db.
        double averageDiffToCenterNorm = (double)0;

        MatrixXd ptDiffToCenter = pts.rowwise() - center->transpose();
        averageDiffToCenterNorm = (ptDiffToCenter.rowwise().norm()).mean();

        MatrixXd normalizedDiffToCenter = ptDiffToCenter;
        normalizedDiffToCenter.rowwise().normalize();
        VectorXd meanOfNormalizedDiffToCenter = - normalizedDiffToCenter.colwise().mean();

        *center = average + averageDiffToCenterNorm * meanOfNormalizedDiffToCenter; 

        radius = averageDiffToCenterNorm;

        VectorXd diff = *center - current;
        diffValue=diff.sum();
        if (diff.sum() < epsilon )
        {
            break;
        }
    }

    
   
    if(iteration == maxIterations)
        std::cout<<" diff : "<< diffValue <<std::endl;
    return ++iteration;
}

    }
}