/*******************************************************************************
* Copyright (C) 2017 CEESAR, FITT, INRIA, UCBL-Ifsttar                         *
* This file is part of the PIPER Framework.                                    *
* Version: 1.0.0                                                               *
*                                                                              *
* The PIPER Framework is free software: you can redistribute it and/or modify  *
* it under the terms of the GNU General Public License as published by the     *
* Free Software Foundation, either version 2 of the License, or (at your       *
* option) any later version.                                                   *
*                                                                              *
* The PIPER Framework is distributed in the hope that it will be useful, but   *
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY   *
* or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License     *
* for more details. You should have received a copy of the GNU General Public  *
* License along with the PIPER Framework.                                      *
* If not, see <http://www.gnu.org/licenses/>.                                  *
*                                                                              *
* Contributors include Erwan Jolivet (CEESAR); Aditya Chhabra, Sachiv          *
* Paruchuri, Dhruv Kaushik, Sukhraj Singh, Kshitij Mishra, Anoop Chawla        *
* (FITT); Thomas Lemaire (INRIA); Tomas Janak, Thomas Dupeux, Matthieu Mear    *
* (UCBL-Ifsttar)                                                               *
*                                                                              *
* This work has received funding from the European Union Seventh Framework     *
* Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).     *
*                                                                              *
*******************************************************************************/
#include "VtkSelectionTools.h"

#include <vtkObjectFactory.h>
#include <vtkPointData.h>
#include <vtkMath.h>
#include <vtkPolygon.h>
#include <vtkExtractSelectedIds.h>
#include <vtkInformation.h>
#include <vtkInformationVector.h>
#include <vtkCamera.h>
#include <vtkPlane.h>
#include <vtkUnstructuredGrid.h>
#include <vtkRenderer.h>
#include <vtkSelectionNode.h>
#include <vtkSelection.h>
#include <vtkDataSetSurfaceFilter.h>

using namespace boost::container;

namespace piper {

    namespace hbm {

        vtkStandardNewMacro(vtkSelectionTools);

        vtkSelectionTools::vtkSelectionTools()
        {
            Reset();
            output = vtkSmartPointer<vtkExtractSelection>::New();
        }

        vtkSelectionTools::~vtkSelectionTools()
        {
        }

        /// <summary>
        /// Clears all the selection results.
        /// </summary>
        /// <param name="alsoResetInData">If set to <c>true</c>, all the data connected to 
        /// all the previous selection querries will be have their "selected" flags reset,
        /// i.e. all nodes and elements will be marked as not selected. False by default.</param>
        void vtkSelectionTools::ResetResults(bool alsoResetData)
        {
            // TODO - TEST IF IT ACTUALLY WORKS
            if (alsoResetData)
            {
                for (int curr_con = 0; GetNumberOfInputConnections(0); curr_con++) // port 0 is for data, port 1 for selectionNodes
                {
                    vtkDataObject *input = GetInputDataObject(0, curr_con);
                    if (input->IsA("vtkPointSet")) // if it is not a point set, do not do anything...but it should always be a pointset
                    {
                        vtkPointSet *data = vtkPointSet::SafeDownCast(input);
                        if (data)
                        {
                            vtkSmartPointer<vtkBitArray> scalarArray = vtkBitArray::SafeDownCast(data->GetPointData()->GetArray(SELECTED_PRIMITIVES));
                            if (scalarArray)
                            {
                                for (int i = 0; i < scalarArray->GetNumberOfTuples(); i++)
                                    scalarArray->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
                            }
                            scalarArray = vtkBitArray::SafeDownCast(data->GetCellData()->GetArray(SELECTED_PRIMITIVES));
                            if (scalarArray)
                            {
                                for (int i = 0; i < scalarArray->GetNumberOfTuples(); i++)
                                    scalarArray->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
                            }
                        }
                    }
                }
            }
            output->Delete();
            output = vtkSmartPointer<vtkExtractSelection>::New();
        }

        void vtkSelectionTools::Reset()
        {
            p_blankSelected = false;
            p_inverseSelection = false;
            p_keepPoints = false;
            targetType = (unsigned int) SELECTION_TARGET::NONE;
            currentTool = SELECTION_TOOL::NONE;
        }

        int vtkSelectionTools::RequestData(vtkInformation* request, vtkInformationVector** inputVector, vtkInformationVector* outputVector)
        {
            // get the info objects
            vtkInformation *inInfo = inputVector[0]->GetInformationObject(0);
            vtkInformation *outInfo = outputVector->GetInformationObject(0);

            // get the input and output
            vtkDataSet *input = vtkDataSet::SafeDownCast(
                inInfo->Get(vtkDataObject::DATA_OBJECT()));
            vtkUnstructuredGrid *output = vtkUnstructuredGrid::SafeDownCast(
                outInfo->Get(vtkDataObject::DATA_OBJECT()));

            // based on the selected tool, run the appropriate algorithm
            switch (currentTool)
            {
                case SELECTION_TOOL::OBB:
                {
                    selectByOrientedBox();
                    break;
                }
                case SELECTION_TOOL::PLANE:
                {
                    selectByPlane();
                    break;
                }
            }
            if (p_blankSelected)
            {
                if (p_keepPoints)
                    blankSelectedKeepPoints(output);
                else
                    blankSelected(output);
            }
            return 1;
        }


        void vtkSelectionTools::UseSelectByOrientedBox(double origin[3], double axes[3][3])
        {
            // copy input values
            for (int i = 0; i < 3; i++) // for each axis
            {
                this->OBBOrigin[i] = origin[i];
                for (int j = 0; j < 3; j++) // for x, y, z component
                    this->OBBAxes[i][j] = axes[i][j];
            }
            currentTool = SELECTION_TOOL::OBB;
            this->Modified();
        }

        void vtkSelectionTools::UseSelectByPlane(double pointInPlane[3], double planeNormal[3])
        {
            // copy input values
            for (int i = 0; i < 3; i++) // for each axis
            {
                this->pointInPlane[i] = pointInPlane[i];
                this->planeNormal[i] = planeNormal[i];
            }
            currentTool = SELECTION_TOOL::PLANE;
            this->Modified();
        }

        /// <summary>
        /// Creates a visualizable representation of a bounding box.
        /// More or less copy-pasted from vtkOBBTree "GeneratePolygons".
        /// </summary>
        /// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
        /// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
        /// <param name="output">The polydata that will containt the box' geometry.</param>
        void vtkSelectionTools::GeneratePolygonOBBRepresentation(double origin[3], double axes[3][3], vtkSmartPointer<vtkPolyData> output)
        {
            double x[3];
            vtkIdType cubeIds[8];
            vtkIdType ptIds[4];
            vtkPoints *pts = output->GetPoints();

            x[0] = origin[0];
            x[1] = origin[1];
            x[2] = origin[2];
            cubeIds[0] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[0][0];
            x[1] = origin[1] + axes[0][1];
            x[2] = origin[2] + axes[0][2];
            cubeIds[1] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[1][0];
            x[1] = origin[1] + axes[1][1];
            x[2] = origin[2] + axes[1][2];
            cubeIds[2] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[0][0] + axes[1][0];
            x[1] = origin[1] + axes[0][1] + axes[1][1];
            x[2] = origin[2] + axes[0][2] + axes[1][2];
            cubeIds[3] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[2][0];
            x[1] = origin[1] + axes[2][1];
            x[2] = origin[2] + axes[2][2];
            cubeIds[4] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[0][0] + axes[2][0];
            x[1] = origin[1] + axes[0][1] + axes[2][1];
            x[2] = origin[2] + axes[0][2] + axes[2][2];
            cubeIds[5] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[1][0] + axes[2][0];
            x[1] = origin[1] + axes[1][1] + axes[2][1];
            x[2] = origin[2] + axes[1][2] + axes[2][2];
            cubeIds[6] = pts->InsertNextPoint(x);

            x[0] = origin[0] + axes[0][0] + axes[1][0]
                + axes[2][0];
            x[1] = origin[1] + axes[0][1] + axes[1][1]
                + axes[2][1];
            x[2] = origin[2] + axes[0][2] + axes[1][2]
                + axes[2][2];
            cubeIds[7] = pts->InsertNextPoint(x);


            ptIds[0] = cubeIds[0]; ptIds[1] = cubeIds[2];
            ptIds[2] = cubeIds[3]; ptIds[3] = cubeIds[1];
            output->InsertNextCell(VTK_QUAD, 4, ptIds);

            ptIds[0] = cubeIds[0]; ptIds[1] = cubeIds[1];
            ptIds[2] = cubeIds[5]; ptIds[3] = cubeIds[4];
            output->InsertNextCell(VTK_QUAD, 4, ptIds);

            ptIds[0] = cubeIds[0]; ptIds[1] = cubeIds[4];
            ptIds[2] = cubeIds[6]; ptIds[3] = cubeIds[2];
            output->InsertNextCell(VTK_QUAD, 4, ptIds);

            ptIds[0] = cubeIds[1]; ptIds[1] = cubeIds[3];
            ptIds[2] = cubeIds[7]; ptIds[3] = cubeIds[5];
            output->InsertNextCell(VTK_QUAD, 4, ptIds);

            ptIds[0] = cubeIds[4]; ptIds[1] = cubeIds[5];
            ptIds[2] = cubeIds[7]; ptIds[3] = cubeIds[6];
            output->InsertNextCell(VTK_QUAD, 4, ptIds);

            ptIds[0] = cubeIds[2]; ptIds[1] = cubeIds[6];
            ptIds[2] = cubeIds[7]; ptIds[3] = cubeIds[3];
            output->InsertNextCell(VTK_QUAD, 4, ptIds);
        }
        
        vector<vtkSmartPointer<vtkPoints>> vtkSelectionTools::CreateSpatialClusters(vtkSmartPointer<vtkPoints> points, 
            double splitDistanceRatio, int minClusterSize)
        {
            vector<vtkSmartPointer<vtkPoints>> ret;
            if (points->GetNumberOfPoints() == 0)
                return ret;
            if (points->GetNumberOfPoints() > minClusterSize) // to have some corner case break condition
            {
                double size[3];
                vtkOBBNodePtr parent = std::make_shared<vtkOBBNodeWNeighbors>();
                vtkOBBTree::ComputeOBB(points, parent->Corner, parent->Axes[0], parent->Axes[1], parent->Axes[2], size);
                // attempt split along any axes
                double secondChildEnpoint[3];
                for (int i = 0; i < 3; i++)
                {
                    for (int j = 0; j < 3; j++)
                        secondChildEnpoint[j] = parent->Corner[j] + parent->Axes[i][j] * 0.5; // this is a point in the second half's splitting plane - 0.5 = exactly in half

                    // get point IDs in both halves of the splitted box
                    vtkSmartPointer<vtkPoints> firstChildPoints = vtkSmartPointer<vtkPoints>::New();
                    vtkSmartPointer<vtkPoints> secondChildPoints = vtkSmartPointer<vtkPoints>::New();
                    firstChildPoints->Initialize();
                    secondChildPoints->Initialize();
                    // look for the points that are closest to the splitting plane from each side
                    double closestNegativeDist = VTK_DOUBLE_MAX, closestPositiveDist = VTK_DOUBLE_MAX;
                    vtkIdType closestNegID = 0, closestPosID = 0;
                    double currPoint[3];
                    double currPointToPlanePoint[3];
                    double normal[3] = { parent->Axes[i][0], parent->Axes[i][1], parent->Axes[i][2] };
                    vtkMath::Normalize(normal);
                    for (vtkIdType j = 0; j < points->GetNumberOfPoints(); j++)
                    {
                        // check the direction it has in regard to the plane
                        points->GetPoint(j, currPoint);
                        vtkMath::Subtract(currPoint, secondChildEnpoint, currPointToPlanePoint); // currPointToPlanePoint = currPoint - pointInPlane
                        // if the angle between the normal and point-to-plane vector is higher than 90 deg (cos < 0), it is on negative side of the plane
                        double dot = vtkMath::Dot(currPointToPlanePoint, normal);
                        if (dot < 0)
                        {
                            dot = -dot; // absolute value of the distance
                            if (dot < closestNegativeDist)
                            {
                                closestNegativeDist = dot;
                                closestNegID = j;
                            }
                            firstChildPoints->InsertNextPoint(points->GetPoint(j));
                        }
                        else // it is on positive side of the plane
                        {
                            if (dot < closestPositiveDist)
                            {
                                closestPositiveDist = dot;
                                closestPosID = j;
                            }
                            secondChildPoints->InsertNextPoint(points->GetPoint(j));
                        }
                    }
                    if (firstChildPoints->GetNumberOfPoints() == 0 || secondChildPoints->GetNumberOfPoints() == 0) // shouldn't really happen, but if it does, it would make infinite recursion
                        continue;
                    // if the extreme points on both sides of the splitting plane are significantly distant from each other, register the split
                    if ((closestNegativeDist + closestPositiveDist) * (closestNegativeDist + closestPositiveDist) // test square of the distance
                            > vtkMath::Dot(parent->Axes[i], parent->Axes[i]) * splitDistanceRatio) // against 0.2 of square length of the splitting axes
                    {
                        vector<vtkSmartPointer<vtkPoints>> clusterFirstChild = CreateSpatialClusters(firstChildPoints, splitDistanceRatio);
                        vector<vtkSmartPointer<vtkPoints>> clusterSecondChild = CreateSpatialClusters(secondChildPoints, splitDistanceRatio);
                        if (clusterFirstChild.size() > 0)
                            ret.insert(ret.end(), clusterFirstChild.begin(), clusterFirstChild.end());
                        if (clusterSecondChild.size() > 0)
                            ret.insert(ret.end(), clusterSecondChild.begin(), clusterSecondChild.end());
                        return ret; // split was already made, no point in testing the other axes
                    }
                }
            }
            ret.push_back(points); // if no split was made, return the original points
            return ret;
            /*
             tried using k-means, but it does not work very well in my tests
            // Get the points into the format needed for KMeans
            vtkSmartPointer<vtkTable> inputData =
                vtkSmartPointer<vtkTable>::New();

            // put coordinates to separate bins for each axis
            for (int c = 0; c < 3; ++c)
            {
                std::stringstream colName;
                colName << "coord " << c;
                vtkSmartPointer<vtkDoubleArray> doubleArray = vtkSmartPointer<vtkDoubleArray>::New();
                doubleArray->SetNumberOfComponents(1);
                doubleArray->SetName(colName.str().c_str());
                doubleArray->SetNumberOfTuples(points->GetNumberOfPoints());

                for (int r = 0; r < points->GetNumberOfPoints(); ++r)
                {
                    double p[3];
                    points->GetPoint(r, p);

                    doubleArray->SetValue(r, p[c]);
                }

                inputData->AddColumn(doubleArray);
            }


            vtkSmartPointer<vtkKMeansStatistics> kMeansStatistics = vtkSmartPointer<vtkKMeansStatistics>::New();

            kMeansStatistics->SetInputData(vtkStatisticsAlgorithm::INPUT_DATA, inputData);
            kMeansStatistics->SetColumnStatus(inputData->GetColumnName(0), 1);
            kMeansStatistics->SetColumnStatus(inputData->GetColumnName(1), 1);
            kMeansStatistics->SetColumnStatus(inputData->GetColumnName(2), 1);
            std::cout << kMeansStatistics->GetMaxNumIterations() << std::endl;
            kMeansStatistics->SetMaxNumIterations(200);
            kMeansStatistics->RequestSelectedColumns();
            kMeansStatistics->SetLearnOption(true);
            kMeansStatistics->SetAssessOption(true);
            kMeansStatistics->Update();

            vtkTable* outputTable = vtkTable::SafeDownCast(
                vtkMultiBlockDataSet::SafeDownCast(kMeansStatistics->GetOutputDataObject(vtkStatisticsAlgorithm::OUTPUT_MODEL))->GetBlock(0));

            unsigned int totalNumberOfClusters = outputTable->GetNumberOfRows();
            std::cout << "total number of clusters: " << totalNumberOfClusters << std::endl;
            boost::container::vector<vtkSmartPointer<vtkPoints>> ret;

            for (unsigned int i = 0; i < totalNumberOfClusters; i++)
                ret.push_back(vtkSmartPointer<vtkPoints>::New());
            std::cout << "cluster arrays prepared" << std::endl;
            for (vtkIdType r = 0; r < kMeansStatistics->GetOutput()->GetNumberOfRows(); r++)
            {
                vtkVariant v = kMeansStatistics->GetOutput()->GetValue(r, kMeansStatistics->GetOutput()->GetNumberOfColumns() - 1);
               // std::cout << "Point " << r << " is in cluster " << v.ToInt() << std::endl;
                if (v.ToInt() >= totalNumberOfClusters)
                    std::cout << v.ToInt() << std::endl;
                else
                    ret[v.ToInt()]->InsertNextPoint(points->GetPoint(r));
            }
            std::cout << "clustering finished" << std::endl;
            return ret;*/
        }

        vector<vtkOBBNodePtr> vtkSelectionTools::GenerateOBBs(vector<vtkSmartPointer<vtkUnstructuredGrid>> meshes,
            bool mergeOverlapping)
        {
            int k = 0;
            double size[3];
            vector<vtkOBBNodePtr> OBBNodes;
            for (auto it = meshes.begin(); it != meshes.end(); it++, k++)
            {
                vtkOBBNodePtr node = std::make_shared<vtkOBBNodeWNeighbors>();
                vtkOBBTree::ComputeOBB((*it)->GetPoints(), node->Corner, node->Axes[0], node->Axes[1], node->Axes[2], size);

                OBBNodes.push_back(node); // pointer to the thirst item = pointer to the beggining of the array
            }
            if (mergeOverlapping)
                MergeOverlappingBoxes(OBBNodes);
            return OBBNodes;
        }

        void vtkSelectionTools::MergeOverlappingBoxes(vector<vtkOBBNodePtr> &OBBNodes)
        {
            vector<vtkSmartPointer<vtkPolyData>> OBBs;
            // first create a polydata representation for the boxes
            for (int i = 0; i < OBBNodes.size(); i++) // for each OBB
            {
                vtkSmartPointer<vtkPolyData> OBB = vtkSmartPointer<vtkPolyData>::New();
                OBB->Allocate();
                vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();
                pts->Initialize();
                OBB->SetPoints(pts);
                vtkSelectionTools::GeneratePolygonOBBRepresentation(OBBNodes[i]->Corner, OBBNodes[i]->Axes, OBB);
                OBBs.push_back(OBB);
            }
            // merge overlapping bounding boxes					
            vtkSmartPointer<vtkOBBTree> tree = vtkSmartPointer<vtkOBBTree>::New();
            double size[3]; // not used
            for (int i = 0; i < OBBNodes.size(); i++) // for each OBB
            {
                vtkOBBNode *node1 = OBBNodes[i].get();

                for (int k = i + 1; k < OBBNodes.size(); k++) // test against each other OBB for intersection
                {
                    vtkOBBNode *node2 = OBBNodes[k].get();
                    if (!tree->DisjointOBBNodes(node1, node2, 0)) // if they are not disjoint (returns 0 if they are overlapping)
                    {
                        // insert all points of the second OBB to the first polydata 
                        OBBs[i]->GetPoints()->InsertPoints(OBBs[i]->GetPoints()->GetNumberOfPoints(),
                            OBBs[k]->GetPoints()->GetNumberOfPoints(), 0, OBBs[k]->GetPoints());
                        // recompute the OBB and erase the second one
                        vtkOBBTree::ComputeOBB(OBBs[i]->GetPoints(), node1->Corner, node1->Axes[0], node1->Axes[1], node1->Axes[2], size);
                        OBBNodes.erase(OBBNodes.begin() + k);
                        OBBs.erase(OBBs.begin() + k);
                        // reset the loops - a bit inefficient but should be ok
                        i = -1;
                        break;
                    }
                }
            }
        }

        boost::container::vector<std::pair<vtkOBBNodePtr, vector<vtkSmartPointer<vtkIntArray>>>> vtkSelectionTools::SplitOBBRecursivelyByPoints
            (vtkOBBNodePtr OBB, vtkSmartPointer<vtkPoints> data, vector<std::pair<vtkSmartPointer<vtkIntArray>, int>> pointIndicesAndLimits, double overlap)
        {
            vector<std::pair<vtkOBBNodePtr, vector<vtkSmartPointer<vtkIntArray>>>> ret;
            vector<vtkSmartPointer<vtkIntArray>> limitIntArrays;
            for (auto it = pointIndicesAndLimits.begin(); it != pointIndicesAndLimits.end(); it++)
            {
                if (it->first->GetNumberOfTuples() < it->second) // if there is no need to subdivide the box based on this criteria, store it
                    limitIntArrays.push_back(it->first);
            }
            if (limitIntArrays.size() == pointIndicesAndLimits.size()) // if all criteria has been satisfied, return
            {
                ret.push_back(std::pair<vtkOBBNodePtr, vector<vtkSmartPointer<vtkIntArray>>>(OBB, limitIntArrays));
                return ret;
            }

            // split the longest side - it is the one on index zero, create the two bounding boxes
            vtkOBBNodePtr firstChild = std::make_shared<vtkOBBNodeWNeighbors>();
            vtkOBBNodePtr secondChild = std::make_shared<vtkOBBNodeWNeighbors>();

            int splitAxisAfterReorder = SplitOBB(0, OBB, firstChild, secondChild, overlap);

            vector<std::pair<vtkSmartPointer<vtkIntArray>, int >> firstChildPointsIndc;
            vector<std::pair<vtkSmartPointer<vtkIntArray>, int >> secondChildPointsIndc;
            // the inverse normal for the splitting plane - for culling on the other direction
            double normalReversed[3];
            double secondChildEnpoint[3];
            for (int i = 0; i < 3; i++)
            {
                normalReversed[i] = -OBB->Axes[0][i];
                secondChildEnpoint[i] = secondChild->Corner[i] + secondChild->Axes[splitAxisAfterReorder][i]; // this is a point in the second half's splitting plane
            }
            // for each limit array and both halves, do the culling
            for (auto it = pointIndicesAndLimits.begin(); it != pointIndicesAndLimits.end(); it++)
            {
                // the first half is the one with the new corner - cull everything that is behind this new corner
                firstChildPointsIndc.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>
                    (CullPointsByClipPlane(normalReversed, firstChild->Corner, data, (*it).first), (*it).second));
                // the second half is the one with original corner - cull everything after the endpoint along the main axis
                secondChildPointsIndc.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>
                    (CullPointsByClipPlane(OBB->Axes[0], secondChildEnpoint, data, (*it).first), (*it).second));
            }

            // recursively subdivide both halves and add the results to the return vector
            auto firstHalfResult = SplitOBBRecursivelyByPoints(firstChild, data, firstChildPointsIndc, overlap);
            ret.insert(ret.end(), firstHalfResult.begin(), firstHalfResult.end());
            auto secondHalfResult = SplitOBBRecursivelyByPoints(secondChild, data, secondChildPointsIndc, overlap);
            ret.insert(ret.end(), secondHalfResult.begin(), secondHalfResult.end());
            return ret;
        }

        int vtkSelectionTools::SplitOBB(int splitAxisIndex, vtkOBBNodePtr parent, vtkOBBNodePtr firstChild, vtkOBBNodePtr secondChild, double overlap)
        {
            for (int i = 0; i < 3; i++)
            {
                // create bounding boxes - they are the same boxes only with different corners
                firstChild->Axes[0][i] = parent->Axes[0][i] * (splitAxisIndex == 0 ? (0.5 + overlap) : 1);
                firstChild->Axes[1][i] = parent->Axes[1][i] * (splitAxisIndex == 1 ? (0.5 + overlap) : 1);
                firstChild->Axes[2][i] = parent->Axes[2][i] * (splitAxisIndex == 2 ? (0.5 + overlap) : 1);
                firstChild->Corner[i] = parent->Corner[i] + (parent->Axes[splitAxisIndex][i] * (0.5 - overlap)); // split the box in the middle of longest side - overlap

                // the boxes are the same, only origin in a different corner
                secondChild->Axes[0][i] = firstChild->Axes[0][i];
                secondChild->Axes[1][i] = firstChild->Axes[1][i];
                secondChild->Axes[2][i] = firstChild->Axes[2][i];
                secondChild->Corner[i] = parent->Corner[i];

                for (int againstOrAlong = 0; againstOrAlong < 2; againstOrAlong++)
                {
                    // parent's neighbors now become both child's neighbors - except for the split axis, but that is dealt with below this loop
                    firstChild->faceNeighbors[i * 2 + againstOrAlong].clear();
                    firstChild->faceNeighbors[i * 2 + againstOrAlong].insert(firstChild->faceNeighbors[i * 2 + againstOrAlong].begin(),
                        parent->faceNeighbors[i * 2 + againstOrAlong].begin(), parent->faceNeighbors[i * 2 + againstOrAlong].end());

                    secondChild->faceNeighbors[i * 2 + againstOrAlong].clear();
                    secondChild->faceNeighbors[i * 2 + againstOrAlong].insert(secondChild->faceNeighbors[i * 2 + againstOrAlong].begin(),
                        parent->faceNeighbors[i * 2 + againstOrAlong].begin(), parent->faceNeighbors[i * 2 + againstOrAlong].end());

                    // replace the parent box in it's neighbors by the two children
                    for (vtkOBBNodePtr n : parent->faceNeighbors[i * 2 + againstOrAlong])
                    {
                        bool done = false;
                        for (int k = 0; k < 6 && !done; k++)
                        {
                            for (auto iter = n->faceNeighbors[k].begin(); iter != n->faceNeighbors[k].end(); iter++)
                            {
                                if (*iter == parent)
                                {
                                    n->faceNeighbors[k].erase(iter);
                                    if (i == splitAxisIndex) // if this is a neighbor along the split axis, only one of the children will be adjacent to it
                                    {
                                        if (againstOrAlong == 0) // if the neighbor is along the axis, it will be adjacent to the first child
                                            n->faceNeighbors[k].push_back(firstChild);
                                        else
                                            n->faceNeighbors[k].push_back(secondChild);
                                    }
                                    else // if this is not the split axis, both children will be neighbors of that neighbor
                                    {
                                        n->faceNeighbors[k].push_back(firstChild);
                                        n->faceNeighbors[k].push_back(secondChild);
                                    }
                                    done = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            // each sibling becomes neighbor to each other
            firstChild->faceNeighbors[splitAxisIndex * 2 + 1].clear();
            firstChild->faceNeighbors[splitAxisIndex * 2 + 1].push_back(secondChild);
            secondChild->faceNeighbors[splitAxisIndex * 2].clear();
            secondChild->faceNeighbors[splitAxisIndex * 2].push_back(firstChild);

            int splitAxesAfterReorder = splitAxisIndex;
            // reorder axes lengths so that 0 is longest, 2 is shortest for both boxes
            for (int i = 1; i < 3; i++)
            {
                if (vtkMath::Dot(firstChild->Axes[i - 1], firstChild->Axes[i - 1]) < vtkMath::Dot(firstChild->Axes[i], firstChild->Axes[i]))
                {
                    for (int j = 0; j < 3; j++)
                    {
                        double temp = firstChild->Axes[i - 1][j];
                        firstChild->Axes[i - 1][j] = firstChild->Axes[i][j];
                        secondChild->Axes[i - 1][j] = secondChild->Axes[i][j]; // the second child has the same axes - switch it too
                        firstChild->Axes[i][j] = temp;
                        secondChild->Axes[i][j] = temp;
                    }
                    // swap neighbors
                    firstChild->faceNeighbors[(i - 1) * 2].swap(firstChild->faceNeighbors[i * 2]);
                    secondChild->faceNeighbors[(i - 1) * 2].swap(secondChild->faceNeighbors[i * 2]);
                    firstChild->faceNeighbors[(i - 1) * 2 + 1].swap(firstChild->faceNeighbors[i * 2 + 1]);
                    secondChild->faceNeighbors[(i - 1) * 2 + 1].swap(secondChild->faceNeighbors[i * 2 + 1]);

                    if (i == splitAxesAfterReorder)
                        splitAxesAfterReorder = i - 1;
                    else if (i - 1 == splitAxesAfterReorder)
                        splitAxesAfterReorder = i;
                }
            }
            return splitAxesAfterReorder;
        }

        vtkSmartPointer<vtkBitArray> vtkSelectionTools::ObtainSelectionArrayCells(vtkPointSet *data, bool reset)
        {
            if (!data) return NULL;
            vtkSmartPointer<vtkBitArray> sel_prim = vtkBitArray::SafeDownCast(data->GetCellData()->GetArray(SELECTED_PRIMITIVES));
            if (!sel_prim || sel_prim->GetNumberOfTuples() != data->GetNumberOfCells()) // if it does not have anything selected, initialize the selection array
            {
                sel_prim = vtkSmartPointer<vtkBitArray>::New();
                sel_prim->SetNumberOfValues(data->GetNumberOfCells());
                sel_prim->SetName(SELECTED_PRIMITIVES);
                sel_prim->FillComponent(0, IS_NOT_PRIMITIVE_SELECTED);
                data->GetCellData()->AddArray(sel_prim);
            }
            else if (reset)
                sel_prim->FillComponent(0, IS_NOT_PRIMITIVE_SELECTED);
            return sel_prim;
        }

        vtkSmartPointer<vtkBitArray> vtkSelectionTools::ObtainSelectionArrayPoints(vtkPointSet *data, bool reset)
        {
            if (!data) return NULL;
            vtkSmartPointer<vtkBitArray> sel_prim = vtkBitArray::SafeDownCast(data->GetPointData()->GetArray(SELECTED_PRIMITIVES));
            if (!sel_prim || sel_prim->GetNumberOfTuples() != data->GetNumberOfPoints()) // if it does not have anything selected, or is wrong size initialize the selection array
            {
                sel_prim = vtkSmartPointer<vtkBitArray>::New();
                sel_prim->SetNumberOfValues(data->GetNumberOfPoints());
                sel_prim->SetName(SELECTED_PRIMITIVES);
                sel_prim->FillComponent(0, IS_NOT_PRIMITIVE_SELECTED);
                data->GetPointData()->AddArray(sel_prim);
            }
            else if (reset)
                sel_prim->FillComponent(0, IS_NOT_PRIMITIVE_SELECTED);
            return sel_prim;
        }

        vtkSmartPointer<vtkIntArray> vtkSelectionTools::ObtainCellPixelHitArray(vtkPointSet *data, bool reset)
        {
            if (!data) return NULL;
            vtkSmartPointer<vtkIntArray> sel_prim = vtkIntArray::SafeDownCast(data->GetCellData()->GetArray(HIT_PIXEL_COUNT));
            if (!sel_prim || sel_prim->GetNumberOfTuples() != data->GetNumberOfCells()) // if it does not have anything selected, initialize the selection array
            {
                sel_prim = vtkSmartPointer<vtkIntArray>::New();
                sel_prim->SetNumberOfValues(data->GetNumberOfCells());
                sel_prim->SetName(HIT_PIXEL_COUNT);
                sel_prim->FillComponent(0, 0);
                data->GetCellData()->AddArray(sel_prim);
            }
            else if (reset)
                sel_prim->FillComponent(0, 0);
            return sel_prim;
        }

        vtkSmartPointer<vtkBitArray> vtkSelectionTools::ObtainArrayHighlightedGroupOfPoints(vtkPointSet *data, bool reset)
        {
            if (!data) return NULL;
            vtkSmartPointer<vtkBitArray> sel_prim = vtkBitArray::SafeDownCast(data->GetPointData()->GetArray(SELECTED_POINT_GROUPS));
            if (!sel_prim || sel_prim->GetNumberOfTuples() != data->GetNumberOfPoints()) // if it does not have anything selected, initialize the selection array
            {
                sel_prim = vtkSmartPointer<vtkBitArray>::New();
                sel_prim->SetNumberOfValues(data->GetNumberOfPoints());
                sel_prim->SetName(SELECTED_POINT_GROUPS);
                sel_prim->FillComponent(0, IS_NOT_PRIMITIVE_SELECTED);
                data->GetPointData()->AddArray(sel_prim);
            }
            else if (reset)
                sel_prim->FillComponent(0, IS_NOT_PRIMITIVE_SELECTED);

            return sel_prim;
        }

        void vtkSelectionTools::selectByOrientedBox()
        {
            // create a representation of the box as six planes for convenience
            double planePoints[6][3];
            double planeNormals[6][3];
            for (int i = 0; i < 3; i++) // for each axis
            {
                for (int j = 0; j < 3; j++) // for x, y, z component
                {
                    // first three planes can use the origin, the other three can use the endpoints of the axes, one for each remaining plane
                    // order the planes so that opposite ones are next to each other - should make culling more efficient 
                    // (first cull by one plane, then by the opposite one, by then most primitives should be culled)
                    planePoints[i * 2][j] = OBBOrigin[j];
                    planePoints[i * 2 + 1][j] = OBBOrigin[j] + OBBAxes[i][j];
                    // for the three planes using the axes endpoints, normals are equal to the axes
                    planeNormals[i * 2 + 1][j] = OBBAxes[i][j];
                    // for the planes using the origin, normals are opposite to the axes. the order is arbitrary
                    planeNormals[i * 2][j] = -OBBAxes[i][j];
                }
            }

            // now select for every input dataset
            for (int currConn = 0; currConn < GetNumberOfInputConnections(0); currConn++)
            {
                vtkPointSet *data = vtkPointSet::SafeDownCast(this->GetInputDataObject(0, currConn));
                if (data)
                {
                    if ((targetType & SELECTION_TARGET::NODES) != 0) // if we wanted to select nodes, we just need to mark them, they are already found
                    {
                        vtkPoints *dataPoints = data->GetPoints();
                        vtkSmartPointer<vtkIntArray>ret = 0;
                        // select all points by checking them against all planes of the box, using the clipMask to reduce the number of tested points in each iteration
                        for (int i = 0; i < 6; i++)
                            ret = CullPointsByClipPlane(planeNormals[i], planePoints[i], dataPoints, ret);
                        markPointsAsSelected(data, ret);
                    }
                    if ((targetType & SELECTION_TARGET::ELEMENTS) != 0 || (targetType & SELECTION_TARGET::FACES) != 0)
                    {
                        // first cull only cells that have all vertices outside any of the plane
                        // that leaves us only with cells that are inside or in a close vicinity of the box
                        vtkSmartPointer<vtkIntArray>ret = 0;
                        for (int i = 0; i < 6; i++)
                            ret = CullCellsByClipPlane(planeNormals[i], planePoints[i], data, ret);
                        // now check the points of the remaining cells, if at least one is inside all six planes, the cell is within the box
                        vtkSmartPointer<vtkIntArray> isDefinetelyInside = vtkSmartPointer<vtkIntArray>::New();
                        vtkSmartPointer<vtkIntArray> needToCheckEdges = vtkSmartPointer<vtkIntArray>::New();
                        isDefinetelyInside->Initialize();
                        isDefinetelyInside->SetNumberOfComponents(1);
                        needToCheckEdges->Initialize();
                        needToCheckEdges->SetNumberOfComponents(1);
                        double currPoint[3];
                        double currPointToPlanePoint[3];
                        for (int i = 0; i < ret->GetNumberOfTuples(); i++) // for each remaining cell
                        {
                            vtkCell *currCell = data->GetCell(ret->GetValue(i));
                            int j = 0;
                            for (; j < currCell->GetNumberOfPoints(); j++) // for each point of that cell
                            {
                                int k = 0;
                                for (; k < 6; k++) // for each plane
                                {
                                    data->GetPoint(currCell->GetPointId(j), currPoint);
                                    vtkMath::Subtract(currPoint, planePoints[k], currPointToPlanePoint); // currPointToPlanePoint = currPoint - pointInPlane
                                    // if the angle between the normal and point-to-plane vector is lower than 90 deg (cos > 0), the point is outside
                                    if (vtkMath::Dot(currPointToPlanePoint, planeNormals[k]) > 0)
                                        break; // this point is outside, need to check another one
                                }
                                if (k == 6) // k == 6 unless the previous test failed (ended by the break), so this means at least this point is inside the box -> the cell will be selected
                                {
                                    isDefinetelyInside->InsertNextValue(ret->GetValue(i));
                                    break;
                                }
                            }
                            if (j == currCell->GetNumberOfPoints()) // all points have been checked without breaking -> none of them is inside the box, have to run the next test for this cell
                                needToCheckEdges->InsertNextValue(ret->GetValue(i));
                        }
                        // lastly, for the remaining cells, check if their edges cross at least one wall of the box, if they dont, cull them
                        // create polygonal representation of the walls of the box
                        vtkSmartPointer<vtkPolyData> OBBpoly = vtkSmartPointer<vtkPolyData>::New();
                        OBBpoly->Allocate();
                        vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();
                        pts->Initialize();
                        OBBpoly->SetPoints(pts);
                        GeneratePolygonOBBRepresentation(OBBOrigin, OBBAxes, OBBpoly);
                        for (int i = 0; i < needToCheckEdges->GetNumberOfTuples(); i++)
                        {
                            if (intersectsCellEdgesWithOBB(data, needToCheckEdges->GetValue(i), OBBpoly))
                                isDefinetelyInside->InsertNextValue(needToCheckEdges->GetValue(i));
                        }
                        // finally, mark the selected cells
                        markCellsAsSelected(data, isDefinetelyInside);
                    }
                }
                // else it is not a pointSet we dont process it, maybe print a warning? should never happen though
            }
        }

        void vtkSelectionTools::selectByPlane()
        {
            // select for only the first data set
            vtkPointSet *data = vtkPointSet::SafeDownCast(this->GetInputDataObject(0, 0));
            if (data)
            {
                if (targetType == SELECTION_TARGET::ELEMENTS || targetType == SELECTION_TARGET::FACES)
                {
                    vtkSmartPointer<vtkIntArray> ret = CullCellsByClipPlane(planeNormal, pointInPlane, data); // find the cells on the negative side of the plane
                    markCellsAsSelected(data, ret); // marke them in the selection array
                }
                if (targetType == SELECTION_TARGET::NODES)
                {
                    vtkSmartPointer<vtkIntArray> ret = CullPointsByClipPlane(planeNormal, pointInPlane, data->GetPoints());
                    markPointsAsSelected(data, ret);
                }
            }
        }

        /// <summary>
        /// Culls all points that are "above" a given plane (i.e. normal points "inside" the culled points).
        /// </summary>
        /// <param name="normal">The normal of the plane.</param>
        /// <param name="pointInPlane">Any point in the plane.</param>
        /// <param name="data">The points on which to perform the culling.</param>
        /// <param name="clipMask">An array of indices that should be checked for culling. Useful for reentrant culling by more cliplanes
        /// - you can set clipMask = to the result of the previous cullPointsByClipPlane call. If you are clipping by only one plane,
        /// leave clipMask at the default value = 0, this way all points in "data" will be checked for culling.</param>
        /// <returns>Vector of point IDs that are NOT culled.</returns>
        vtkSmartPointer<vtkIntArray> vtkSelectionTools::CullPointsByClipPlane(double normal[3], double pointInPlane[3], vtkPoints *data, vtkSmartPointer<vtkIntArray> clipMask)
        {
            vtkSmartPointer<vtkIntArray> selected = vtkSmartPointer<vtkIntArray>::New();
            selected->Initialize();
            selected->SetNumberOfComponents(1);
            double currPoint[3];
            double currPointToPlanePoint[3];
            bool isMaskOff = clipMask == 0;
            int size = isMaskOff ? data->GetNumberOfPoints() : clipMask->GetNumberOfTuples();
            for (int i = 0; i < size; i++) // for each point
            {
                // check the direction it has in regard to the plane
                int currPointID = isMaskOff ? i : clipMask->GetValue(i);// I assume the compiler will optimize this to not check it in every iteration, otherwise two different loops might be better
                data->GetPoint(currPointID, currPoint);
                vtkMath::Subtract(currPoint, pointInPlane, currPointToPlanePoint); // currPointToPlanePoint = currPoint - pointInPlane
                // if the angle between the normal and point-to-plane vector is higher than 90 deg (cos < 0), select the point, otherwise it will be culled
                if (vtkMath::Dot(currPointToPlanePoint, normal) < 0)
                    selected->InsertNextValue(currPointID);
            }
            return selected;
        }

        /// <summary>
        /// NOT AN EXACT CLIPPING.
        /// Only culls all cells that have ALL vertices "above" a given plane (i.e. normal points in the direction of the points that create the cell).
        /// </summary>
        /// <param name="normal">The normal of the clipping plane.</param>
        /// <param name="pointInPlane">Any point in the plane.</param>
        /// <param name="data">The data.</param>
        /// <param name="clipMask">An array of indices that should be checked for culling. Useful for reentrant culling by more cliplanes
        /// - you can set clipMask = to the result of the previous cullCellsByClipPlane call. If you are clipping by only one plane,
        /// leave clipMask at the default value = 0, this way all points in "data" will be checked for culling.</param>
        /// <returns>Vector of cell IDs that are NOT culled.</returns>
        vtkSmartPointer<vtkIntArray> vtkSelectionTools::CullCellsByClipPlane(double normal[3], double pointInPlane[3], vtkPointSet *data, vtkSmartPointer<vtkIntArray> clipMask)
        {
            vtkSmartPointer<vtkIntArray> selected = vtkSmartPointer<vtkIntArray>::New();
            selected->Initialize();
            selected->SetNumberOfComponents(1);
            double currPoint[3];
            double currPointToPlanePoint[3];
            bool isMaskOff = clipMask == 0;
            int size = isMaskOff ? data->GetNumberOfCells() : (clipMask->GetNumberOfTuples());
            for (int i = 0; i < size; i++) // for each cell
            {
                int currCellID = isMaskOff ? i : clipMask->GetValue(i);
                vtkCell *currCell = data->GetCell(currCellID);
                for (int j = 0; j < currCell->GetNumberOfPoints(); j++) // for each point of the cell
                {
                    data->GetPoint(currCell->GetPointId(j), currPoint);
                    // check the direction it has in regard to the plane
                    vtkMath::Subtract(currPoint, pointInPlane, currPointToPlanePoint); // currPointToPlanePoint = currPoint - pointInPlane
                    // if the angle between the normal and point-to-plane vector is higher than 90 deg (cos < 0),
                    // at least this point is on the non-culling side of the plane, so do not cull this cell
                    if (vtkMath::Dot(currPointToPlanePoint, normal) < 0)
                    {
                        selected->InsertNextValue(currCellID); // store the cell as not-culled
                        break; // there is no need to continue, we know we wont be culling this one
                    }
                }
            }
            return selected;
        }

        void vtkSelectionTools::SelectPointsByCells(vtkSmartPointer<vtkPointSet> data, bool inverse)
        {
            vtkSmartPointer<vtkBitArray> sel_cells = ObtainSelectionArrayCells(data, false);
            vtkSmartPointer<vtkBitArray> sel_points = ObtainSelectionArrayPoints(data, false);
            for (int i = 0; i < sel_cells->GetNumberOfTuples(); i++) // for each cell
            {
                if (sel_cells->GetValue(i) == IS_PRIMITIVE_SELECTED) // if it is selected
                {
                    vtkCell *curCell = data->GetCell(i);
                    vtkIdList *points = curCell->GetPointIds();
                    for (int j = 0; j < points->GetNumberOfIds(); j++) // for each point, select the point
                        sel_points->SetValue(points->GetId(j), inverse ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED);
                }
            }
            sel_points->Modified();
            data->Modified();
        }

        void vtkSelectionTools::SelectCellsByPoints(vtkSmartPointer<vtkPointSet> data)
        {
            vtkSmartPointer<vtkBitArray> sel_cells = ObtainSelectionArrayCells(data, false);
            vtkSmartPointer<vtkBitArray> sel_points = ObtainSelectionArrayPoints(data, false);
            vtkSmartPointer<vtkIdList> cellIds = vtkSmartPointer<vtkIdList>::New();
            for (int i = 0; i < sel_points->GetNumberOfTuples(); i++) // for each point
            {
                if (sel_points->GetValue(i) == IS_PRIMITIVE_SELECTED)
                {                    
                    data->GetPointCells(i, cellIds);
                    for (int j = 0; j < cellIds->GetNumberOfIds(); j++)
                        sel_cells->SetValue(cellIds->GetId(j), IS_PRIMITIVE_SELECTED);
                    cellIds->Reset();
                }
            }
            sel_cells->Modified();
            data->Modified();
        }

        void vtkSelectionTools::SelectCellsByScalars(vtkSmartPointer<vtkPointSet> data, std::string scalarArrayName,
            boost::container::vector <std::pair<double, double>> *selectionRanges, bool reset)
        {
            vtkSmartPointer<vtkDataArray> scalars = data->GetCellData()->GetArray(scalarArrayName.data());
            if (scalars)
            {
                vtkSmartPointer<vtkBitArray> sel_prim = ObtainSelectionArrayCells(data, reset);
                for (int i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                {
                    double val = scalars->GetTuple1(i);
                    for (int j = 0; j < selectionRanges->size(); j++)
                    {
                        if (val >= (*selectionRanges)[j].first && val <= (*selectionRanges)[j].second)
                            sel_prim->SetValue(i, IS_PRIMITIVE_SELECTED);
                    }
                }
                sel_prim->Modified();
            }
        }

        bool vtkSelectionTools::ComputePointInScreenRay(double selectionX, double selectionY, bool useParallelProjection,
            vtkRenderer *renderer, double ray1World[3], double ray2World[3])
        {
            int i;
            vtkCamera *camera;
            double cameraPos[4], cameraFP[4];
            double worldCoords[4];
            double *clipRange;
            double ray[3], rayLength;
            double tF, tB;
            double cameraDOP[3];
            double PickPosition[3];

            if (renderer == NULL)
                return false;

            // Get camera focal point and position. Convert to display (screen)
            // coordinates. We need a depth value for z-buffer.
            camera = renderer->GetActiveCamera();
            camera->GetPosition(cameraPos);
            cameraPos[3] = 1.0;
            camera->GetFocalPoint(cameraFP);
            cameraFP[3] = 1.0;

            renderer->SetWorldPoint(cameraFP[0], cameraFP[1], cameraFP[2], cameraFP[3]);
            renderer->WorldToDisplay();
            double selectionZ = renderer->GetDisplayPoint()[2];


            // Convert the selection point into world coordinates.
            renderer->SetDisplayPoint(selectionX, selectionY, selectionZ);
            renderer->DisplayToWorld();
            renderer->GetWorldPoint(worldCoords);

            if (worldCoords[3] == 0.0)
                return false;

            for (i = 0; i < 3; i++)
            {
                PickPosition[i] = worldCoords[i] / worldCoords[3];
            }

            //  Compute the ray endpoints.  The ray is along the line running from
            //  the camera position to the selection point, starting where this line
            //  intersects the front clipping plane, and terminating where this
            //  line intersects the back clipping plane.
            for (i = 0; i < 3; i++)
            {
                ray[i] = PickPosition[i] - cameraPos[i];
            }
            for (i = 0; i < 3; i++)
            {
                cameraDOP[i] = cameraFP[i] - cameraPos[i];
            }

            vtkMath::Normalize(cameraDOP);

            if ((rayLength = vtkMath::Dot(cameraDOP, ray)) == 0.0)
                return false;

            clipRange = camera->GetClippingRange();

            if (useParallelProjection)
            {
                tF = clipRange[0] + renderer->GetNearClippingPlaneTolerance() - rayLength;
                tB = clipRange[1] - renderer->GetNearClippingPlaneTolerance() - rayLength;
                for (i = 0; i < 3; i++)
                {
                    ray1World[i] = PickPosition[i] + tF*cameraDOP[i];
                    ray2World[i] = PickPosition[i] + tB*cameraDOP[i];
                }
            }
            else
            {
                tF = clipRange[0] / rayLength;
                tB = clipRange[1] / rayLength;
                for (i = 0; i < 3; i++)
                {
                    ray1World[i] = cameraPos[i] + tF*ray[i];
                    ray2World[i] = cameraPos[i] + tB*ray[i];
                }
            }
            return true;
        }

        bool vtkSelectionTools::ComputeCellRayIntersection(vtkPointSet *data, vtkIdType cellID, double ray1World[3], double ray2World[3], double intersection[3])
        {
            vtkCell *cell = data->GetCell(cellID);
            // process the cell only if it is planar...this condition in its current form might not be exhaustive...
            if (cell->GetNumberOfPoints() < 3 || (cell->GetCellType() != VTKCellType::VTK_TRIANGLE
                && cell->GetCellType() != VTKCellType::VTK_QUAD && cell->GetCellType() != VTKCellType::VTK_POLYGON))
                return false;
            //compute intersection of the ray and the plane in which the cell lies
            double pointInPlane[3];
            double normal[3];
            double cellEdge1[3];
            double cellEdge2[3];
            data->GetPoint(cell->GetPointId(0), pointInPlane); // choose an arbitrary point of the cell as the point in plane
            vtkMath::Subtract(pointInPlane, data->GetPoint(cell->GetPointId(1)), cellEdge1);
            vtkMath::Subtract(pointInPlane, data->GetPoint(cell->GetPointId(2)), cellEdge2);
            vtkMath::Cross(cellEdge1, cellEdge2, normal);
            // compute the intersection
            double t = 0; // we don't care about it, just to shut up compiler warnings about uninitialized variable
            vtkPlane::IntersectWithLine(ray1World, ray2World, normal, pointInPlane, t, intersection);
            return true;
        }

        vtkIdType vtkSelectionTools::FindClosestCellPointToPoint(vtkPointSet *data, vtkIdType cellID, double searchPoint[3])
        {
            // finally, find the closest point of the cell to the intersection
            double minDistance = VTK_DOUBLE_MAX;
            vtkCell *cell = data->GetCell(cellID);
            vtkIdType closestPointID = 0;
            for (vtkIdType i = 0; i < cell->GetNumberOfPoints(); i++)
            {
                double distance = vtkMath::Distance2BetweenPoints(searchPoint, data->GetPoint(cell->GetPointId(i)));
                if (distance < minDistance)
                {
                    minDistance = distance;
                    closestPointID = cell->GetPointId(i);
                }
            }
            return closestPointID;
        }

        void vtkSelectionTools::markPointsAsSelected(vtkPointSet *data, vtkIntArray *indices)
        {
            vtkSmartPointer<vtkBitArray> selected_primitives = ObtainSelectionArrayPoints(data, false);
            for (int i = 0; i < indices->GetNumberOfTuples(); i++)
            {
                int index = indices->GetValue(i);
                if (index >= 0 && index < data->GetNumberOfPoints()) // only select it if it actually is actually an index of a point...maybe unnecessary to check for this?
                    selected_primitives->SetValue(index, p_inverseSelection ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED);
            }
        }

        void vtkSelectionTools::markCellsAsSelected(vtkPointSet *data, vtkIntArray *indices)
        {
            vtkSmartPointer<vtkBitArray> selected_primitives = ObtainSelectionArrayCells(data, false);
            for (int i = 0; i < indices->GetNumberOfTuples(); i++)
            {
                int index = indices->GetValue(i);
                if (index >= 0 && index < data->GetNumberOfCells()) // only select it if it actually is actually an index of a cell...maybe unnecessary to check for this?
                    selected_primitives->SetValue(index, p_inverseSelection ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED);
            }
        }

        void vtkSelectionTools::blankSelectedKeepPoints(vtkSmartPointer<vtkUnstructuredGrid> output)
        {
            // select for only the first data set
            vtkPointSet *data = vtkPointSet::SafeDownCast(this->GetInputDataObject(0, 0));
            vtkSmartPointer<vtkDataSetSurfaceFilter> dummy = vtkSmartPointer<vtkDataSetSurfaceFilter>::New(); // just for the name of original cells is array
                // copy cells that are selected and create pedigree cell ID array
            vtkSmartPointer<vtkIdTypeArray> origCellsMap = vtkSmartPointer<vtkIdTypeArray>::New();
            origCellsMap->SetName(dummy->GetOriginalCellIdsName());
            // use the original points array for the blanked actor, so when the originalDataSet gets updated, so does the blanked
            output->Initialize();
            output->Allocate();
            output->SetPoints(data->GetPoints()); // share the points
            for (int i = 0; i < data->GetPointData()->GetNumberOfArrays(); i++)
                output->GetPointData()->AddArray(data->GetPointData()->GetArray(i)); // and share all pointData arrays as well
            if (targetType == SELECTION_TARGET::ELEMENTS || targetType == SELECTION_TARGET::FACES)
            {
                vtkSmartPointer<vtkBitArray> sel_primitives = ObtainSelectionArrayCells(data, false);
                sel_primitives->Modified(); // to make sure it is updated
                for (vtkIdType i = 0; i < sel_primitives->GetNumberOfTuples(); i++)
                {
                    if (sel_primitives->GetValue(i) == IS_NOT_PRIMITIVE_SELECTED)
                    {
                        vtkCell *curCell = data->GetCell(i);
                        output->InsertNextCell(curCell->GetCellType(), curCell->GetPointIds());
                        origCellsMap->InsertNextValue(i);
                    }
                }
            }
            else if (targetType == SELECTION_TARGET::NODES)
            {
                vtkSmartPointer<vtkBitArray> sel_primitives = ObtainSelectionArrayPoints(data, false);
                sel_primitives->Modified(); // to make sure it is updated
                for (vtkIdType i = 0; i < data->GetNumberOfCells(); i++)
                {
                    vtkCell *curCell = data->GetCell(i);
                    bool keep = true;
                    for (vtkIdType j = 0; j < curCell->GetNumberOfPoints(); j++) // go through the cell, if at least one point is selected, it has to be removed -> remove the cell as well
                    {
                        if (sel_primitives->GetValue(curCell->GetPointId(j)) == IS_PRIMITIVE_SELECTED)
                        {
                            keep = false;
                            break;
                        }
                    }
                    if (keep)
                    {
                        output->InsertNextCell(curCell->GetCellType(), curCell->GetPointIds());
                        origCellsMap->InsertNextValue(i);
                    }
                }
            }
            output->GetCellData()->AddArray(origCellsMap);
        }

        void vtkSelectionTools::blankSelected(vtkSmartPointer<vtkUnstructuredGrid> output)
        {
            // select for only the first data set
            vtkPointSet *data = vtkPointSet::SafeDownCast(this->GetInputDataObject(0, 0));
            // threshold filter for removing the cells / points that are not selected in order to create the new output unstructured grid
            vtkSmartPointer<vtkExtractSelectedIds> threshold = vtkSmartPointer<vtkExtractSelectedIds>::New();
            threshold->PreserveTopologyOff(); // to generate the pedigree IDs arrays
            vtkSmartPointer<vtkSelection> sel = vtkSmartPointer<vtkSelection>::New();
            vtkSmartPointer<vtkSelectionNode> selectionNode =
                vtkSmartPointer<vtkSelectionNode>::New();
            selectionNode->SetContentType(vtkSelectionNode::INDICES);
            selectionNode->GetProperties()->Set(vtkSelectionNode::INVERSE(), p_inverseSelection ? 0 : 1);
            sel->AddNode(selectionNode);
            vtkSmartPointer<vtkIdTypeArray> ids = vtkSmartPointer<vtkIdTypeArray>::New();
            ids->SetNumberOfComponents(1);
            if (targetType == SELECTION_TARGET::ELEMENTS || targetType == SELECTION_TARGET::FACES)
            {
                vtkSmartPointer<vtkBitArray> sel_prim = ObtainSelectionArrayCells(data, false);
                // Set values
                for (unsigned int i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                {
                    if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                        ids->InsertNextValue(i);
                }
                selectionNode->SetSelectionList(ids);
                selectionNode->SetFieldType(vtkSelectionNode::CELL);
                // create the sectioned mesh
                threshold->SetInputDataObject(0, data);
                threshold->SetInputDataObject(1, sel);
                threshold->Update();
                // write it to the output
                output->DeepCopy(threshold->GetOutput());
            }
            else if (targetType == SELECTION_TARGET::NODES)
            {
                vtkSmartPointer<vtkBitArray> sel_prim = ObtainSelectionArrayPoints(data, false);
                // Set values
                for (unsigned int i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                {
                    if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                        ids->InsertNextValue(i);
                }
                selectionNode->SetSelectionList(ids);
                selectionNode->SetFieldType(vtkSelectionNode::POINT);
                // create the sectioned mesh
                threshold->SetInputDataObject(0, data);
                threshold->SetInputDataObject(1, sel);
                threshold->Update();
                // write it to the output
                output->DeepCopy(threshold->GetOutput());
            }
        }

        bool vtkSelectionTools::intersectsCellEdgesWithOBB(vtkPointSet *data, int cellID, vtkPolyData *OBB)
        {
            vtkCell *cell = data->GetCell(cellID);
            vtkSmartPointer<vtkPolygon> polygon = vtkSmartPointer<vtkPolygon>::New(); // a polygon to represent the sides of the box
            polygon->GetPoints()->ShallowCopy(OBB->GetPoints()); // use the points from the OBB
            polygon->GetPointIds()->SetNumberOfIds(4);
            double t; // the intersection parameter - we dont really care about it
            double x[3]; // the intersection point - also dont care
            double pcoords[3]; // more useless sub-results
            int subId; // dont know, dont care
            for (int i = 0; i < OBB->GetNumberOfPolys(); i++) // number of polys should always be 6 but juuust in case
            {
                vtkCell *currBoxSide = OBB->GetCell(i);
                // fill in the indices of the current box side to the polygon instance
                polygon->GetPointIds()->SetId(0, currBoxSide->GetPointId(0));
                polygon->GetPointIds()->SetId(1, currBoxSide->GetPointId(1));
                polygon->GetPointIds()->SetId(2, currBoxSide->GetPointId(2));
                polygon->GetPointIds()->SetId(3, currBoxSide->GetPointId(3));
                for (int j = 0; j < cell->GetNumberOfEdges(); j++) // for each edge, check for intersection with the current box side
                {
                    // 0 in case of no intersection, something else otherwise
                    if (polygon->IntersectWithLine(data->GetPoint(cell->GetEdge(j)->GetPointId(0)), data->GetPoint(cell->GetEdge(j)->GetPointId(0)),
                        0.001, t, x, pcoords, subId)) // tolerance = 0.001						
                        return true;	// if there is an intersection, this cell should be selected, we can end

                }
            }
            return false;
        }
    }
}
