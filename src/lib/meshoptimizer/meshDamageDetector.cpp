#include "meshDamageDetector.h"
#include "vtkCellData.h"
#include "vtkCellArray.h"
#include "vtkSmartPointer.h"
#include "vtkPolygon.h"
#include "vtkVector.h"
#include "vtkDoubleArray.h"

using namespace boost::container;


inline void normalize3DVectorInPlace(double vector[3])
{
	double invLength = 1.0 / sqrt(vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2]);
	vector[0] = vector[0] * invLength; vector[1] = vector[1] * invLength; vector[2] = vector[2] * invLength;
}

inline double dotProduct(double v1[3], double v2[3])
{
	return v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2];
}

/// <summary>
/// Computes the normals (and normalizes them) for a given vtkPolyData mesh and add them as cell data array "Normals" (accessible by getNormals())
/// Strangely enough, there is apparently no such functionality inside vtk (vtkPolyDataNormals creates a new polydata instance
/// and does a lot of other useless things we do not care about).
/// If anybody feels like you can use it and want to move this function to some more easily accesible location, feel free to do so.
/// </summary>
/// <param name="mesh">The mesh for which to compute normals without altering anything about it (except for adding the normals ;))</param>
void computeNormalizedNormalsInPlace(vtkPolyData *mesh)
{
	vtkSmartPointer<vtkDoubleArray> normals = vtkSmartPointer<vtkDoubleArray>::New();
	normals->SetNumberOfComponents(3); // x,y,z for each normal
	normals->SetNumberOfTuples(mesh->GetNumberOfPolys()); // normal for each element
	vtkIdType *pts;
	double normal[3];
	vtkIdType npts;
	vtkCellArray *meshPolys = mesh->GetPolys();
	meshPolys->InitTraversal(); // init so that we can use GetNextCell safely to get all cells
	for (vtkIdType i = 0; i < mesh->GetNumberOfPolys(); i++)
	{
		meshPolys->GetNextCell(npts, pts);
		vtkPolygon::ComputeNormal(mesh->GetPoints(), npts, pts, normal);
		normalize3DVectorInPlace(normal);
		normals->InsertNextTuple(normal);
	}
	mesh->GetCellData()->SetNormals(normals);
}


namespace piper {
	namespace meshoptimizer {

		meshDamageDetector::meshDamageDetector() : meshQualityAbstract()
		{
			original = nullptr;
			deformed = nullptr;
		}

		meshDamageDetector::meshDamageDetector(vtkPolyData *original, vtkPolyData *deformed, double dihedralAngleDifThreshold, double damagedClusterSizeDef)
		{
			this->original = original;
			this->deformed = deformed;
			this->dihedralAngleDifThreshold = dihedralAngleDifThreshold;
			this->damagedClusterSizeDef = damagedClusterSizeDef;
		}


		meshDamageDetector::~meshDamageDetector()
		{
		}

		void meshDamageDetector::reset()
		{
			original = nullptr;
			deformed = nullptr;
			clusters.clear();
			damagedClusters.clear();
		}

		inline void meshDamageDetector::setOriginalModel(vtkPolyData *original) { this->original = original; }
		inline void meshDamageDetector::setDeformedModel(vtkPolyData *deformed) { this->deformed = deformed; }
		inline vtkPolyData *meshDamageDetector::getOriginalModel() { return this->original; }
		inline vtkPolyData *meshDamageDetector::getDeformedModel() { return this->deformed; }

		inline void meshDamageDetector::setDihedralAngleDifThreshold(double threshold) { this->dihedralAngleDifThreshold = threshold; }
		inline void meshDamageDetector::setDamageSizeDef(double damagedClusterSizeDef) { this->damagedClusterSizeDef = damagedClusterSizeDef; }

		vector<vector<int>> meshDamageDetector::getClusters() { return this->clusters; }
		vector<int> meshDamageDetector::getDamagedClustersIDs() { return this->damagedClusters; }

		void meshDamageDetector::computeQuality()
		{
			if (original == nullptr || deformed == nullptr)	return;
			GenerateClusters();
			IdentifyDamagedClusters();
		}

		/// <summary>
		/// Traverse the mesh and assigns each element into exactly one cluster.
		/// The clusters are stored in the "clusters" vector; each is a vector of element IDs.
		/// Also adds a cell data array named "is_on_cluster_boundary_meshDamageDetector" that contains
		/// -1 for each element that is not on a boundary of its cluster and element ID of the neighbor
		/// if it is on a boundary.
		/// </summary>
		void meshDamageDetector::GenerateClusters()
		{
			// check if models have normals, if not, compute them
			if (original->GetCellData()->GetNormals() == nullptr)
				computeNormalizedNormalsInPlace(original);
			if (deformed->GetCellData()->GetNormals() == nullptr)
				computeNormalizedNormalsInPlace(deformed);

			vtkCellArray *origPolys = original->GetPolys();
			vtkCellArray *defPolys = deformed->GetPolys();
			vtkDataArray *origNormals = original->GetCellData()->GetNormals();
			vtkDataArray *defNormals = deformed->GetCellData()->GetNormals();
			int noOfElem = deformed->GetNumberOfPolys();

			// build adjacency information
			deformed->BuildLinks();
			original->BuildLinks();

			vtkSmartPointer<vtkIntArray> isBoundary = vtkSmartPointer<vtkIntArray>::New(); // map of elements on the boundary of their clusters
			isBoundary->SetNumberOfValues(noOfElem); // for each element, -1 if is not, ID of the neighbor element if it is
			isBoundary->SetName(IS_ON_CLUSTER_BOUND);
			for (int i = 0; i < noOfElem; i++)	isBoundary->SetValue(i, -1); // init each elem as non-boundary

			clusters.clear(); // resets the clusters array
			vtkIdType *pts, npts;
			vector<int> newCluster;
			newCluster.push_back(0); // put the first element into the first cluster - a starting point
			clusters.push_back(newCluster);

			// map of processed elements - used if there are more components in the mesh and need to restart the process from unprocessed element
			bool *processedEleMap = new bool[noOfElem]; // map of processed elements
			for (int i = 0; i < noOfElem; i++) processedEleMap[i] = false;
			processedEleMap[0] = true;
			int lastSeed = 0; // a pointer to the last element from which the clustering was started

			vtkSmartPointer<vtkIdList> neighborIDs = vtkSmartPointer<vtkIdList>::New();
			// put all triangles into clusters
			for (int noOfProcessedElem = 0, currClusterID = 0, currClusterEnd = 0; noOfProcessedElem < noOfElem; noOfProcessedElem++, currClusterEnd++)
			{
				if (currClusterEnd >= clusters[currClusterID].size()) // move to next cluster if all elem have been processed from the current one
				{
					currClusterEnd = 0;
					currClusterID++; // next cluster will contain an item, or all ele have been processed, or there are more components in the mesh
					while (true) // iterate until we find a suitable cluster with which to continue processing
					{
						// new cluster will always have exactly one or none element
						// if none, it means there are more components, create a new cluster based on one so far unprocessed element
						if (clusters[currClusterID].empty())
						{
							while (processedEleMap[lastSeed]) lastSeed++; // finds the first unprocessed element
							newCluster.clear();
							newCluster.push_back(lastSeed); // and sets it as a beggining of the empty cluster
							clusters.push_back(newCluster);
							break; // process this cluster
						}
						else if (processedEleMap[clusters[currClusterID][0]]) // else its ok, but we need to check if the element has not been already added to other cluster
						{ //if the element has already been processed, it means it has already been assigned to a different cluster - remove this cluster
							// (this can happen when the same triangles is met from two different ones and each of them put it in a new cluster before it is processed - 
							// then it gets processed from one of the clusters and then we meet it again)
							clusters.erase(clusters.begin() + currClusterID);
						}
						else break; // the cluster has an element and it has not been processed yet, process it
					}
				}

				int currCellID = clusters[currClusterID][currClusterEnd];

				processedEleMap[currCellID] = true;
				defPolys->GetCell(currCellID, npts, pts); // pts and npts containt the current element now
				// get the neighbors of the element - for each edge, get the edge neighbor
				neighborIDs->Reset();
				for (int i = 0, neiID = 0; i < npts - 1; i++) // we will check edges i and i+1, so cycle until npts-1, not npts!
				{
					// it will always add only 1 neighbor assuming there are no boundaries and mesh is manifold (so max 2 faces per edge)
					deformed->GetCellEdgeNeighbors(currCellID, pts[i], pts[i + 1], neighborIDs);
					if (neiID >= neighborIDs->GetNumberOfIds()) // in case there are boundaries so no neighbour was found
						continue; // and do not increase neiID

					//process the neighbours

					// if this element was already processed, no point in processing it again 
					// (this will happen when two neighbours on the boundary of two clusters meet)
					if (!processedEleMap[neighborIDs->GetId(neiID)])
					{ // if it was not proceesed yet, do it
						double *n1 = defNormals->GetTuple3(currCellID);
						double *n2 = defNormals->GetTuple3(neighborIDs->GetId(neiID));
						double origDihedralAngle = dotProduct(n1, n2); //cosine of dihedral angle

						n1 = origNormals->GetTuple3(currCellID);
						n2 = origNormals->GetTuple3(neighborIDs->GetId(neiID));
						double defDihedralAngle = dotProduct(n1, n2); //cosine of dihedral angle

						if (abs((acos(origDihedralAngle) - acos(defDihedralAngle))) > dihedralAngleDifThreshold)
						{ // difference is bigger than tolerated, put it new cluster
							newCluster.clear();
							newCluster.push_back(neighborIDs->GetId(neiID));
							clusters.push_back(newCluster);
							// mark both elements as boundary - set the ID of the neighbor
							isBoundary->SetValue(currCellID, neighborIDs->GetId(neiID));
							isBoundary->SetValue(neighborIDs->GetId(neiID), currCellID);
						}
						else
						{ // difference is acceptable, put it in this cluster
							clusters[currClusterID].push_back(neighborIDs->GetId(neiID));
						}
					}
					neiID++;
				}
			}

			delete[]processedEleMap;
			return;
		}

		/// <summary>
		/// Analyzes the generated clusters and selects those that are damaged based on the damagedClusterSizeDef parameter.
		/// The IDs of damaged clusters are stored in the damagedClusters vector.
		/// </summary>
		void meshDamageDetector::IdentifyDamagedClusters()
		{
			vtkIntArray *isBoundary = (vtkIntArray *)deformed->GetCellData()->GetArray(IS_ON_CLUSTER_BOUND);
			for (int i = 0; i < clusters.size(); i++)
			{
				int noOfBoundaryEle = 0;
				for (int j = 0; j < clusters[i].size(); j++)
				{
					// -1 marks internal elements, positive marks the neighbor elem ID. if the information is not used anywhere, maybe change it to bool for faster processing
					if (isBoundary->GetValue(clusters[i][j]) > -1) noOfBoundaryEle++;
				}
				if (((double)noOfBoundaryEle / clusters[i].size()) > damagedClusterSizeDef) // more than allowed percentage of elements is on the boundary
					damagedClusters.push_back(i); // store the cluster ID
			}
		}
	}
}