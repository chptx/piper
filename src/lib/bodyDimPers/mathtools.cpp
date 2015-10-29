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

unsigned int fitCircle(Ref<MatrixXd> pts, std::shared_ptr<VectorXd > center, double& radius,  unsigned int maxIterations, double epsilon)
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



//compute distance of points from the set to plane (here spine to pelvic plane)
void distancePointsSetToPlane(std::vector<unsigned int>& pointsSet, std::shared_ptr<std::vector<VectorXd> > coords,  std::shared_ptr<VectorXd> planeNormal, double D, std::map<double,unsigned int>& distanceMap){        
    distanceMap.clear();
    for(auto pointIt = pointsSet.begin();pointIt!=pointsSet.end(); ++pointIt){
        if(*pointIt<coords->size()){
            double distanceToPlane = (((coords->at(*pointIt).topRows(3).dot(*planeNormal))+D)*(*planeNormal)).norm();
            distanceMap.insert(std::make_pair(distanceToPlane,*pointIt));
        }
    }
}

//looking for the 2 nearest points from the set to the plane each on opposite side of the plane
bool getClosestOpposingSidePointsToPlane(std::map<double,unsigned int>& distanceMap,std::shared_ptr<std::vector<VectorXd> > coords,  std::shared_ptr<VectorXd> planeNormal, double D, unsigned int& o_pointA, unsigned int& o_pointB ){
    VectorXd vecA,vecB;
    auto it=distanceMap.begin();
    if(it==distanceMap.end())
        return false;
    //first point of the map is therefore the nearest
    o_pointA = (*it).second;
    //orthogonal vector to the plane for point A
    vecA = (((coords->at(o_pointA).topRows(3).dot(*planeNormal))+D)*(*planeNormal));
    if(it!=distanceMap.end()) {++it;}
    if(it==distanceMap.end())
        return false;
    // second point of the map will be tested if it is the second nearest on the opposite side
    o_pointB = (*it).second;
    //orhtogonal vector to the plane for point B
    vecB = (((coords->at(o_pointB).topRows(3).dot(*planeNormal))+D)*(*planeNormal));

    //iterate the test through the map to get the nearest point on the opposite side
    while(it!=distanceMap.end() && vecA.dot(vecB)>=0){
        ++it;
        if(it!=distanceMap.end()) {
            o_pointB = (*it).second;
            vecB = (((coords->at(o_pointB).topRows(3).dot(*planeNormal))+D)*(*planeNormal));
        }
    }
    if(it==distanceMap.end())
        return false;
    else
        return true;
}

void computeLinePlaneIntersection(unsigned int pointA, unsigned int pointB, std::shared_ptr<std::vector<VectorXd> > coords, std::shared_ptr<VectorXd> planeNormal, double D, std::shared_ptr<VectorXd> intersectionPt){
    VectorXd vecAB = coords->at(pointB).topRows(3) - coords->at(pointA).topRows(3); 
        //in unrealistic case vecAB is parallel to plane, return the center of AB projected on the plane
        if((coords->at(pointB)-coords->at(pointA)).topRows(3).dot(*planeNormal)==0){
            VectorXd projA, projB;
            projA = coords->at(pointA).topRows(3) - (((coords->at(pointA).topRows(3).dot(*planeNormal))+D)*(*planeNormal));
            projB = coords->at(pointB).topRows(3) - (((coords->at(pointB).topRows(3).dot(*planeNormal))+D)*(*planeNormal));
            *intersectionPt=projA+(projB-projA)/2;
        }
        else{
            MatrixXd diagPlaneNormal=MatrixXd::Zero(3,3);
            diagPlaneNormal.diagonal()=*planeNormal;
            double s = - ((diagPlaneNormal * coords->at(pointA).topRows(3)).sum() + D )/planeNormal->dot(vecAB);
            *intersectionPt = coords->at(pointA).topRows(3) + s * vecAB;
        }
}


    }
}