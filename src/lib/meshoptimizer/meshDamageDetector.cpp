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
		vtkPolygon::ComputeNormal(mesh->GetPoints(), npts, pts, normal); // computes normalized normal
		normals->SetTuple3(i, normal[0], normal[1], normal[2]);
	}
	mesh->GetCellData()->SetNormals(normals);
}


namespace piper {
	namespace meshoptimizer {

		meshDamageDetector::meshDamageDetector(double dihedralAngleDifThreshold, double damagedClusterSizeDef) : meshQualityAbstract()
		{
			original = nullptr;
			deformed = nullptr;
			this->dihedralAngleDifThreshold = dihedralAngleDifThreshold;
			this->damagedClusterSizeDef = damagedClusterSizeDef;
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
		inline vtkPolyData *meshDamageDetector::getOriginalModelPolys() { return this->original; }
		inline vtkPolyData *meshDamageDetector::getDeformedModelPolys() { return this->deformed; }
		inline piper::hbm::vtkUnstructuredGridPIPER *meshDamageDetector::getOriginalModel() { return &(this->m_modelOrig); }
		inline piper::hbm::vtkUnstructuredGridPIPER *meshDamageDetector::getDeformedModel() { return &(this->m_model); }

		inline void meshDamageDetector::setDihedralAngleDifThreshold(double threshold) { this->dihedralAngleDifThreshold = threshold; }
		inline void meshDamageDetector::setDamageSizeDef(double damagedClusterSizeDef) { this->damagedClusterSizeDef = damagedClusterSizeDef; }

		vector<vector<int>> meshDamageDetector::getClusters() { return this->clusters; }
		vector<int> meshDamageDetector::getDamagedClustersIDs() { return this->damagedClusters; }

		void meshDamageDetector::computeQuality()
		{
			std::cout << "in damage detection" << endl;
			if (m_fem == nullptr || m_fem_Orig == nullptr)	return;
			// create geometrical representation of the fem meshes
			if (original == nullptr || deformed == nullptr)
			{
				m_modelOrig = piper::hbm::vtkUnstructuredGridPIPER(*m_fem_Orig);
				m_model = piper::hbm::vtkUnstructuredGridPIPER(*m_fem);
				original = m_modelOrig.get2DElements();
				deformed = m_model.get2DElements();
			}

			std::cout << "params - diheAngle: " << dihedralAngleDifThreshold << "clusterSize: " << damagedClusterSizeDef << endl;
			std::cout << "generating clusters" << endl;
			GenerateClusters();
			std::cout << "identifying clusters" << endl;
			IdentifyDamagedClusters();
			std::cout << "identified " << damagedClusters.size() << "clusters" << endl;
		}

		/// <summary>
		/// Traverse the mesh and assigns each element into exactly one cluster.
		/// The clusters are stored in the "clusters" vector; each is a vector of element IDs.
		/// Also adds a cell data array named "is_on_cluster_boundary_meshDamageDetector" to the deformed model that contains
		/// -1 for each element that is not on a boundary of its cluster and element ID of the neighbor
		/// if it is on a boundary.
		/// </summary>
		void meshDamageDetector::GenerateClusters()
		{
			// check if models have normals, if not, compute them
			//if (original->GetCellData()->GetNormals() == nullptr)
				computeNormalizedNormalsInPlace(original);
			//if (deformed->GetCellData()->GetNormals() == nullptr)
				computeNormalizedNormalsInPlace(deformed);

				vtkDoubleArray *origNormals = (vtkDoubleArray *)original->GetCellData()->GetNormals();
				vtkDoubleArray *defNormals = (vtkDoubleArray *)deformed->GetCellData()->GetNormals();
			int noOfElem = deformed->GetNumberOfPolys();

			// build adjacency information
			deformed->BuildLinks();
			original->BuildLinks();

			vtkSmartPointer<vtkIntArray> isBoundary = vtkSmartPointer<vtkIntArray>::New(); // map of elements on the boundary of their clusters
			isBoundary->SetNumberOfValues(noOfElem); // for each element, -1 if is not, ID of the neighbor element if it is
			isBoundary->SetName(IS_ON_CLUSTER_BOUND);
			for (int i = 0; i < noOfElem; i++)	isBoundary->SetValue(i, -1); // init each elem as non-boundary

			clusters.clear(); // resets the clusters array

			vector<int> newCluster;
			newCluster.push_back(0); // put the first element into the first cluster - a starting point
			clusters.push_back(newCluster);

			// map of processed elements - used if there are more components in the mesh and need to restart the process from unprocessed element
			bool *processedEleMap = new bool[noOfElem]; // map of processed elements
			for (int i = 0; i < noOfElem; i++) processedEleMap[i] = false;
			int lastSeed = 0; // a pointer to the last element from which the clustering was started

			// map of element that have been definately assigned to some cluster, even though they might have not been "processed" yet
			// processed means that the neighbors of that element were checked against that element
			// this is to prevent the same element being added to the same cluster multiple times (it can be visited from more elements)
			// note that this flag is not set to true for elements that are being used to create new clusters (because the dihedral angle check failed)
			// because the new clusters may not be definite - they can be merged with other new clusters. so set this only 
			// when the element is being added due to the dihedral angle check being positive (less than threshold)
			bool *assignedEleMap = new bool[noOfElem]; // map of processed elements
			for (int i = 0; i < noOfElem; i++) assignedEleMap[i] = false;
				assignedEleMap[0] = true; // first element will not move from the first cluster

			vtkSmartPointer<vtkIdList> neighborIDs = vtkSmartPointer<vtkIdList>::New();
			bool flag = false;
			// put all elements into clusters. noOfProcessedElem should always be equal to amout of true values in processedEleMap
			for (int noOfProcessedElem = 0, currClusterID = 0, currClusterEnd = 0; noOfProcessedElem < noOfElem; )
			{
			//	std::cout << "processing element " << noOfProcessedElem << " ";
				if (currClusterEnd >= clusters[currClusterID].size()) // move to next cluster if all elem have been processed from the current one
				{
				//	std::cout << "if activated by currClusterEnd" << currClusterEnd << " ";
					currClusterEnd = 0;
					currClusterID++; // next cluster will contain an item, or all ele have been processed, or there are more components in the mesh

					while (true) // iterate until we find a suitable cluster with which to continue processing
					{
						// new cluster will always have one element or be nonexistent
						// if they dont exist, it means there are more components, create a new cluster based on one so far unprocessed element
						if (currClusterID >= clusters.size())
						{
						//	std::cout << "need to create new cluster ";
							while (processedEleMap[lastSeed]) lastSeed++; // finds the first unprocessed element
							newCluster.clear();
							newCluster.push_back(lastSeed); // and sets it as a beggining of the empty cluster
							clusters.push_back(newCluster);
							flag = true;
					//		std::cout << "; done, cluster size now: " << clusters.size() << " ";
							break; // process this cluster
						}
						else if (processedEleMap[clusters[currClusterID][0]]) // else there is an element, but we need to check if the element has not been already added to other cluster
						{ //if the element has already been processed, it means it has already been assigned to a different cluster - remove this cluster
							// (this can happen when the same triangle is met from two different ones and each of them put it in a new cluster before it is processed - 
							// then it gets processed from one of the clusters and then we meet it again)
							clusters.erase(clusters.begin() + currClusterID);
							//std::cout << "erased cluster, size: " << clusters[currClusterID].size();
						}
						else {
							flag = false;
							break;
						} // the cluster has an element and it has not been processed yet, process it
					}
				}

				int currCellID = clusters[currClusterID][currClusterEnd];
				if (processedEleMap[currCellID]) // should not ever happen because we have assignedEleMap to ensure no duplicities
				{// it was already processed (cell can be visited from multiple other cells so it can be pushed into the list more times before it is processed)
					clusters[currClusterID].erase(clusters[currClusterID].begin() + currClusterEnd); // remove it 
					std::cout << "if you see this message there is something wrong";
					// currClusterEnd must not be incremented so that it points to the following item in the list
				}
				else
				{
//					std::cout << "processing cell " << currCellID << " ";

					vtkCell *currCell = deformed->GetCell(currCellID); // pts and npts contain the current element now

					double n1[3], n2[3];
					// get the neighbors of the element - for each edge, get the edge neighbor
					for (int i = 0; i < currCell->GetNumberOfEdges(); i++) 
					{
						// it will always add at least 1 neighbor assuming there are no boundaries
						deformed->GetCellEdgeNeighbors(currCellID, currCell->GetEdge(i)->GetPointId(0), currCell->GetEdge(i)->GetPointId(1), neighborIDs);

						//process the neighbours, in case there is a boundary, noOfNei == 0, so just continue
						for (int j = 0; j < neighborIDs->GetNumberOfIds(); j++) // the mesh does not have to be manifold - more than one neighbor is possible
						{
							int neiID = neighborIDs->GetId(j);

							// if this element was already processed or assigned to the same cluster, no point in processing it again 
							// (this will happen when two neighbours on the boundary of two clusters meet)
							if (!processedEleMap[neiID] && !assignedEleMap[neiID])
							{ // if it was not proceesed yet, do it
								defNormals->GetTupleValue(currCellID, n1);
								defNormals->GetTupleValue(neiID, n2);

					//			std::cout << n1[0] << " " << n1[1] << " " << n1[2] << "; " << n2[0] << " " << n2[1] << " " << n2[2] << " " << endl;
								double origDihedralAngle = dotProduct(n1, n2); //cosine of dihedral angle

								origNormals->GetTupleValue(currCellID, n1);
								origNormals->GetTupleValue(neiID, n2);
								double defDihedralAngle = dotProduct(n1, n2); //cosine of dihedral angle
								
								if (abs((acos(origDihedralAngle) - acos(defDihedralAngle))) > dihedralAngleDifThreshold)
								{ // difference is bigger than tolerated, put it new cluster
								//	std::cout << dihedralAngleDifThreshold << " " << abs(acos(origDihedralAngle) - acos(defDihedralAngle)) << " " << origDihedralAngle << " " << acos(origDihedralAngle) << " " << defDihedralAngle << " " << acos(defDihedralAngle) << endl;
									newCluster.clear();
									newCluster.push_back(neiID);
									clusters.push_back(newCluster);
									// mark both elements as boundary - set the ID of the neighbor
									isBoundary->SetValue(currCellID, neiID);
									isBoundary->SetValue(neiID, currCellID);
							//		std::cout << "added new cluster, total clusters now : " << clusters.size() << std::endl;
								}
								else
								{ // difference is acceptable, put it in this cluster
									assignedEleMap[neiID] = true; // mark that this element already has a cluster it belongs to that will definately not change
									clusters[currClusterID].push_back(neiID);
								//	std::cout << "added cell " << neiID << " to current cluster";
								}
							}
						//	else if (flag) std::cout << "cell " << neiID << " already processed, skipping ";
						}
					}
					processedEleMap[currCellID] = true;
					noOfProcessedElem++;
					currClusterEnd++; // move to the next element in the list
				}
			//	std::cout << endl;
			}

			delete[]processedEleMap;
			delete[]assignedEleMap;
			deformed->GetCellData()->AddArray(isBoundary);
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
			//	std::cout << i << ": noOfele: " << clusters[i].size() << ", boundary: " << noOfBoundaryEle << std::endl;
				if (((double)noOfBoundaryEle / clusters[i].size()) > damagedClusterSizeDef) // more than allowed percentage of elements is on the boundary
					damagedClusters.push_back(i); // store the cluster ID
			}
		}
	}
}