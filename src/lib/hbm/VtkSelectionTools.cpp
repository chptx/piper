#include "VtkSelectionTools.h"
#include "vtkObjectFactory.h"
#include "vtkSelectionNode.h"
#include "vtkCompositeDataSet.h"
#include "vtkCompositeDataIterator.h"
#include "vtkDataSet.h"
#include "vtkPointData.h"
#include "vtkCellData.h"
#include "vtkCellArray.h"
#include "vtkMath.h"
#include "vtkPolygon.h"
#include "vtkOBBTree.h"
#include "vtkThreshold.h"
#include "vtkInformation.h"
#include "vtkInformationVector.h"
#include <vtkCamera.h>
#include <vtkPlane.h>
#include <vtkPointSet.h>
#include <vtkUnstructuredGrid.h>
#include <vtkPolyData.h>

using namespace boost::container;

namespace piper {
    namespace hbm {

        vtkStandardNewMacro(vtkSelectionTools);

        vtkSelectionTools::vtkSelectionTools()
        {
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
                case SELECTION_TOOL::SECTION:
                {
                    selectBySection(output);
                    break;
                }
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

        void vtkSelectionTools::UseSelectBySection(double pointInPlane[3], double planeNormal[3])
        {
            // copy input values
            for (int i = 0; i < 3; i++) // for each axis
            {
                this->pointInPlane[i] = pointInPlane[i];
                this->planeNormal[i] = planeNormal[i];
            }
            currentTool = SELECTION_TOOL::SECTION;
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

        vector<vtkOBBNode *> vtkSelectionTools::GenerateOBBs(vector<vtkSmartPointer<vtkUnstructuredGrid>> meshes,
            bool mergeOverlapping)
        {
            int k = 0;
            double size[3];
            vector<vtkOBBNode *> OBBNodes;
            for (auto it = meshes.begin(); it != meshes.end(); it++, k++)
            {
                vtkOBBNode *node = new vtkOBBNode();
                vtkOBBTree::ComputeOBB((*it)->GetPoints(), node->Corner, node->Axes[0], node->Axes[1], node->Axes[2], size);

                OBBNodes.push_back(node); // pointer to the thirst item = pointer to the beggining of the array
            }
            if (mergeOverlapping)
                MergeOverlappingBoxes(OBBNodes);
            return OBBNodes;
        }

        void vtkSelectionTools::MergeOverlappingBoxes(vector<vtkOBBNode *> &OBBNodes)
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
            vtkOBBTree *tree = vtkOBBTree::New();
            double size[3]; // not used
            for (int i = 0; i < OBBNodes.size(); i++) // for each OBB
            {
                vtkOBBNode *node1 = OBBNodes[i];

                for (int k = i + 1; k < OBBNodes.size(); k++) // test against each other OBB for intersection
                {
                    vtkOBBNode *node2 = OBBNodes[k];
                    if (!tree->DisjointOBBNodes(node1, node2, 0)) // if they are not disjoint (returns 0 if they are overlapping)
                    {
                        // insert all points of the second OBB to the first polydata 
                        OBBs[i]->GetPoints()->InsertPoints(OBBs[i]->GetPoints()->GetNumberOfPoints(),
                            OBBs[k]->GetPoints()->GetNumberOfPoints(), 0, OBBs[k]->GetPoints());
                        // recompute the OBB and erase the second one
                        vtkOBBTree::ComputeOBB(OBBs[i]->GetPoints(), node1->Corner, node1->Axes[0], node1->Axes[1], node1->Axes[2], size);
                        delete OBBNodes[k];
                        OBBNodes.erase(OBBNodes.begin() + k);
                        OBBs.erase(OBBs.begin() + k);
                        // reset the loops - a bit inefficient but should be ok
                        i = -1;
                        break;
                    }
                }
            }
        }

        /// <summary>
        /// Splits the specified OBB recursively until none of the newly created OBBs have more than the specified amount of points inside of it.
        /// </summary>
        /// <param name="OBB">The initial OBB to split.</param>
        /// <param name="data">The data containing the points this OBB is build upon.</param>
        /// <param name="pointIndicesAndLimits">Indices into the data's points array of points that are inside this OBB together
        /// with a number of maximum points from this set of points to allow inside a box. There can be multiple such sets, hence
        /// the usage of vector, but in general, most often there will be only one entry in the vector.</param>
        /// <param name="overlap">A percentage (0-0.5) by which the boxes should overlap after splitting. E.g. setting it to 0.25
        /// will make the split in the middle, but then add 25% of edge length beyond the splitplane to each of the two newly created boxes,
        /// making them share 50% of the total size of the original box (and remaining 25% of each end of the box goes to one of the new boxes).
        /// So for 0.5, it will add half of the length to each box, effectively making each of the splitting boxes just as big as the original one.</param>
        /// <returns>A list of new OBBs together with the list of indices of points that are inside that OBB for each of the sets defined in pointIndicesAndLimits.</returns>
        boost::container::vector<std::pair<vtkOBBNode *, vector<vtkSmartPointer<vtkIntArray>>>> vtkSelectionTools::SplitOBBRecursivelyByPoints
            (vtkOBBNode *OBB, vtkSmartPointer<vtkPoints> data, vector<std::pair<vtkSmartPointer<vtkIntArray>, int>> pointIndicesAndLimits, double overlap)
        {
            vector<std::pair<vtkOBBNode *, vector<vtkSmartPointer<vtkIntArray>>>> ret;
            vector<vtkSmartPointer<vtkIntArray>> limitIntArrays;
            for (auto it = pointIndicesAndLimits.begin(); it != pointIndicesAndLimits.end(); it++)
            {
                if ((*it).first->GetNumberOfTuples() < (*it).second) // if there is no need to subdivide the box based on this criteria, store it
                    limitIntArrays.push_back(((*it).first));
            }
            if (limitIntArrays.size() == pointIndicesAndLimits.size()) // if all criteria has been satisfied, return
            {
                ret.push_back(std::pair<vtkOBBNode *, vector<vtkSmartPointer<vtkIntArray>>>(OBB, limitIntArrays));
                return ret;
            }
            // the inverse normal for the splitting plane - for culling on the other direction
            double normalReversed[3];
            double secondHalfEnpoint[3];
            // split the longest side - it is the one on index zero, create the two bounding boxes
            vtkOBBNode *firstHalf = new vtkOBBNode();
            vtkOBBNode *secondHalf = new vtkOBBNode();
            for (int i = 0; i < 3; i++)
            {
                normalReversed[i] = -OBB->Axes[0][i];

                // create bounding boxes - they are the same boxes only with different corners
                firstHalf->Axes[0][i] = OBB->Axes[0][i] * (0.5 + overlap);
                firstHalf->Axes[1][i] = OBB->Axes[1][i];
                firstHalf->Axes[2][i] = OBB->Axes[2][i];
                firstHalf->Corner[i] = OBB->Corner[i] + (OBB->Axes[0][i] * (0.5 - overlap)); // split the box in the middle of longest side - overlap

                // the second one only needs to halve the first axis, otherwise its the remnants of the original box
                secondHalf->Axes[0][i] = firstHalf->Axes[0][i];
                secondHalf->Axes[1][i] = firstHalf->Axes[1][i];
                secondHalf->Axes[2][i] = firstHalf->Axes[2][i];
                secondHalf->Corner[i] = OBB->Corner[i];

                secondHalfEnpoint[i] = secondHalf->Corner[i] + secondHalf->Axes[0][i]; // this is a point in the second half's splitting plane
            }
            // reorder axes lengths so that 0 is longest, 2 is shortest for both boxes
            for (int i = 1; i < 3; i++)
            {
                if (vtkMath::Dot(firstHalf->Axes[i - 1], firstHalf->Axes[i - 1]) < vtkMath::Dot(firstHalf->Axes[i], firstHalf->Axes[i]))
                {
                    for (int j = 0; j < 3; j++)
                    {
                        double temp = firstHalf->Axes[i - 1][j];
                        firstHalf->Axes[i - 1][j] = firstHalf->Axes[i][j];
                        firstHalf->Axes[i][j] = temp;
                    }
                }
                if (vtkMath::Dot(secondHalf->Axes[i - 1], secondHalf->Axes[i - 1]) < vtkMath::Dot(secondHalf->Axes[i], secondHalf->Axes[i]))
                {
                    for (int j = 0; j < 3; j++)
                    {
                        double temp = secondHalf->Axes[i - 1][j];
                        secondHalf->Axes[i - 1][j] = secondHalf->Axes[i][j];
                        secondHalf->Axes[i][j] = temp;
                    }
                }
            }
            vector<std::pair<vtkSmartPointer<vtkIntArray>, int >> firstHalfPointsIndc;
            vector<std::pair<vtkSmartPointer<vtkIntArray>, int >> secondHalfPointsIndc;
            // for each limit array and both halves, do the culling
            for (auto it = pointIndicesAndLimits.begin(); it != pointIndicesAndLimits.end(); it++)
            {
                // the first half is the one with the new corner - cull everything that is behind this new corner
                firstHalfPointsIndc.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>
                    (CullPointsByClipPlane(normalReversed, firstHalf->Corner, data, (*it).first), (*it).second));
                // the second half is the one with original corner - cull everything after the endpoint along the main axis
                secondHalfPointsIndc.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>
                    (CullPointsByClipPlane(OBB->Axes[0], secondHalfEnpoint, data, (*it).first), (*it).second));
            }

            // recursively subdivide both halves and add the results to the return vector
            auto firstHalfResult = SplitOBBRecursivelyByPoints(firstHalf, data, firstHalfPointsIndc, overlap);
            ret.insert(ret.end(), firstHalfResult.begin(), firstHalfResult.end());
            auto secondHalfResult = SplitOBBRecursivelyByPoints(secondHalf, data, secondHalfPointsIndc, overlap);
            ret.insert(ret.end(), secondHalfResult.begin(), secondHalfResult.end());
            return ret;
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

        /// <summary>
        /// For a specified dataset, obtains the selection array (SELECTED_PRIMITIVES) of points.
        /// If the dataset does not have such array, it will be created, initialized (all points not selected),
        /// assigned to the data set and the pointer will be returned.
        /// </summary>
        /// <param name="data">The dataset for which to get the array.</param>
        /// <param name="reset">If true, the array will be reset for all primitives to be not selected. 
        /// Note that if the array does not exist, it will always be reset on initialization to not-selected for all primitives.</param>
        /// <returns>A pointer to the array. Unless the data is NULL, this array will always be
        /// initialized and have the proper size and name and will be linked to the dataset.</returns>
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

        void vtkSelectionTools::selectBySection(vtkSmartPointer<vtkUnstructuredGrid> output)
        {
            // threshold filter for removing the cells / points that are not selected in order to create the new output unstructured grid
            vtkSmartPointer<vtkThreshold> threshold = vtkSmartPointer<vtkThreshold>::New();
            // threshold by what is not selected because the culling method finds primitives on the negative side of the plane -> we need inverse selection
            threshold->ThresholdByLower(inverseSelection ? IS_PRIMITIVE_SELECTED : IS_NOT_PRIMITIVE_SELECTED);
            // select for only the first data set
            vtkPointSet *data = vtkPointSet::SafeDownCast(this->GetInputDataObject(0, 0));
            if (data)
            {
                if (targetType == SELECTION_TARGET::ELEMENTS || targetType == SELECTION_TARGET::FACES)
                {
                    vtkSmartPointer<vtkIntArray> ret = CullCellsByClipPlane(planeNormal, pointInPlane, data); // find the cells on the negative side of the plane
                    markCellsAsSelected(data, ret); // marke them in the selection array
                    // create the sectioned mesh
                    threshold->SetInputData(data);
                    threshold->SetInputArrayToProcess(0, 0, 0, vtkDataObject::FIELD_ASSOCIATION_CELLS, SELECTED_PRIMITIVES);
                    threshold->Update();
                    // write it to the output
                    output->DeepCopy(threshold->GetOutput());
                }
                if (targetType == SELECTION_TARGET::NODES)
                {
                    vtkSmartPointer<vtkIntArray> ret = CullPointsByClipPlane(planeNormal, pointInPlane, data->GetPoints());
                    markPointsAsSelected(data, ret);

                    threshold->SetInputData(data);
                    threshold->SetInputArrayToProcess(0, 0, 0, vtkDataObject::FIELD_ASSOCIATION_POINTS, SELECTED_PRIMITIVES);
                    threshold->Update();
                    // write it to the output
                    output->DeepCopy(threshold->GetOutput());
                }
                else return;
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


        vtkIdType vtkSelectionTools::FindClosestCellPointToRay(vtkPointSet *data, vtkIdType cellID, double ray1World[3], double ray2World[3])
        {
            vtkCell *cell = data->GetCell(cellID);
            // process the cell only if it is planar...this condition in its current form might not be exhaustive...
            if (cell->GetNumberOfPoints() < 3 || (cell->GetCellType() != VTKCellType::VTK_TRIANGLE
                && cell->GetCellType() != VTKCellType::VTK_QUAD && cell->GetCellType() != VTKCellType::VTK_POLYGON))
                return -1;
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
            double intersection[3];
            double t = 0; // we don't care about it, just to shut up compiler warnings about uninitialized variable
            vtkPlane::IntersectWithLine(ray1World, ray2World, normal, pointInPlane, t, intersection);

            // finally, find the closest point of the cell to the intersection
            double minDistance = VTK_DOUBLE_MAX;
            vtkIdType closestPointID = 0;
            for (vtkIdType i = 0; i < cell->GetNumberOfPoints(); i++)
            {
                double distance = vtkMath::Distance2BetweenPoints(intersection, data->GetPoint(cell->GetPointId(i)));
                if (distance < minDistance)
                {
                    minDistance = distance;
                    closestPointID = cell->GetPointId(i);
                }
            }
            return closestPointID;
        }

        /// <summary>
        /// Fills the SELECTED_PRIMITIVES point data array according to the indices array.
        /// All points with IDs listed in the indices array will be marked as selected.
        /// If the SELECTED_PRIMITIVES point data array is not created, this method creates it.
        /// </summary>
        /// <param name="data">The dataset which has the points to be selected.</param>
        /// <param name="indices">The indices of the selected points that should be marked.</param>
        void vtkSelectionTools::markPointsAsSelected(vtkPointSet *data, vtkIntArray *indices)
        {
            vtkSmartPointer<vtkBitArray> selected_primitives = ObtainSelectionArrayPoints(data, false);
            for (int i = 0; i < indices->GetNumberOfTuples(); i++)
            {
                int index = indices->GetValue(i);
                if (index >= 0 && index < data->GetNumberOfPoints()) // only select it if it actually is actually an index of a point...maybe unnecessary to check for this?
                    selected_primitives->SetValue(index, inverseSelection ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED);
            }
        }

        /// <summary>
        /// Fills the SELECTED_PRIMITIVES cell data array according to the indices array.
        /// All cells with IDs listed in the indices array will be marked as selected.
        /// If the SELECTED_PRIMITIVES cell data array is not created, this method creates it.
        /// </summary>
        /// <param name="data">The dataset which has the cells to be selected.</param>
        /// <param name="indices">The indices of the selected cells that should be marked.</param>
        void vtkSelectionTools::markCellsAsSelected(vtkPointSet *data, vtkIntArray *indices)
        {
            vtkSmartPointer<vtkBitArray> selected_primitives = ObtainSelectionArrayCells(data, false);
            for (int i = 0; i < indices->GetNumberOfTuples(); i++)
            {
                int index = indices->GetValue(i);
                if (index >= 0 && index < data->GetNumberOfCells()) // only select it if it actually is actually an index of a cell...maybe unnecessary to check for this?
                    selected_primitives->SetValue(index, inverseSelection ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED);
            }
        }

        /// <summary>
        /// Check each edge of a given cell for intersection with a given OBB.
        /// </summary>
        /// <param name="data">The dataset containing the cell.</param>
        /// <param name="cellID">The cell identifier.</param>
        /// <param name="OBB">The oriented bounding box against which to check for intersection. The OBB MUST be 
        /// made of six VTK_QUAD cells, otherwise expect a crash.</param>
        /// <returns>True in case of intersection, false in case of no intersection</returns>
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