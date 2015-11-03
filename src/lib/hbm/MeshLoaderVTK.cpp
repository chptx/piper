#include "MeshLoaderVTK.h"

#include "vtkFloatArray.h"
#include "vtkPoints.h"
#include "vtkCellType.h"
#include "vtkIdTypeArray.h"
#include "vtkCellArray.h"

namespace piper {
    namespace hbm {
        vtkUnstructuredGridPIPER::vtkUnstructuredGridPIPER(FEModel& femodel) : m_mesh(vtkSmartPointer<vtkUnstructuredGrid>::New()) {
            femodel.setMeshDef_INDEX();

            // insert Points coordinates
            vtkFloatArray *coords = vtkFloatArray::New();
            coords->SetNumberOfComponents(3);
            coords->SetNumberOfTuples(femodel.getNbNode());

            float *ptr = coords->GetPointer(0);
            for (auto i = 1; i <= femodel.getNbNode(); i++) {
                ptr[3 * i] = femodel.getNode(i).getCoordX();
                ptr[3 * i + 1] = femodel.getNode(i).getCoordY();
                ptr[3 * i + 2] = femodel.getNode(i).getCoordZ();
            }


            vtkPoints *points = vtkPoints::New();
            points->SetData(coords);
            coords->Delete();

            m_mesh->SetPoints(points);
            points->Delete();


            vtkIdTypeArray *listcells = vtkIdTypeArray::New();
            int count = 0;
            const Elements1D& elem1D = femodel.getElements1D();
            for (auto ite = elem1D.begin(); ite != elem1D.end(); ++ite)
                count += elem1D.curDef(ite)->get().size();
            const Elements2D& elem2D = femodel.getElements2D();
            for (auto ite = elem2D.begin(); ite != elem2D.end(); ++ite)
                count += elem2D.curDef(ite)->get().size();
            const Elements3D& elem3D = femodel.getElements3D();
            for (auto ite = elem3D.begin(); ite != elem3D.end(); ++ite)
                count += elem3D.curDef(ite)->get().size();
            listcells->SetNumberOfValues(count);

            int nbelem = femodel.getNbElement1D() + femodel.getNbElement2D() + femodel.getNbElement3D();
            //vtkIdType *list = listcells->GetPointer(0);
            int *types = new int[nbelem];
            int elemcount = 0;
            listcells->SetDebug(true);

            vtkIdType list[8];
            m_mesh->Allocate();
            // insert elements 1D
           // const Elements1D& elem1D = femodel.getElements1D();
            for (Elements1D::const_iterator ite = elem1D.begin(); ite != elem1D.end(); ++ite) {
                ElemDef curelem = elem1D.curDef(ite)->get();
                //*list++ = curelem.size();
                for (auto n = 0; n < curelem.size(); ++n) {
                    list[n] = curelem[n];

                }
                m_mesh->InsertNextCell(VTK_LINE, 2, list);
            }


            // insert elements 2D
            //const Elements2D& elem2D = femodel.getElements2D();
            for (Elements2D::const_iterator ite = elem2D.begin(); ite != elem2D.end(); ++ite) {
                ElemDef curelem = elem2D.curDef(ite)->get();
                for (auto n = 0; n<curelem.size(); ++n) {
                    list[n] = curelem[n];
                }
                if ((elem2D.curDef(ite)->getType() == ELT_TRI) || (elem2D.curDef(ite)->getType() == ELT_TRI_THICK)) {
                    m_mesh->InsertNextCell(VTK_TRIANGLE, 3, list);
                }
                else
                    m_mesh->InsertNextCell(VTK_QUAD, curelem.size(), list);
            }

            // insert elements 3D
            //const Elements3D& elem3D = femodel.getElements3D();
            for (Elements3D::const_iterator ite = elem3D.begin(); ite != elem3D.end(); ++ite) {
                ElemDef curelem = elem3D.curDef(ite)->get();
                for (auto n = 0; n<curelem.size(); ++n) {
                    list[n] = curelem[n];
                }
                if (elem3D.curDef(ite)->getType() == ELT_HEXA)
                    m_mesh->InsertNextCell(VTK_HEXAHEDRON, curelem.size(), list);
                else if (elem3D.curDef(ite)->getType() == ELT_PENTA)
                    m_mesh->InsertNextCell(VTK_WEDGE, curelem.size(), list);
                else if (elem3D.curDef(ite)->getType() == ELT_TETRA)
                    m_mesh->InsertNextCell(VTK_TETRA, curelem.size(), list);
                else if (elem3D.curDef(ite)->getType() == ELT_PYRA)
                    m_mesh->InsertNextCell(VTK_PYRAMID, curelem.size(), list);
                elemcount++;
            }


            // this array contains a list of NumberOfCells tuples
            // each tuple is 1 integer, i.e. the number of indices following it (N)
            // followed by these N integers

            //listcells->Print(std::cout);


            //vtkCellArray *cells = vtkCellArray::New();
            //cells->SetCells(femodel.getNbElement1D() + femodel.getNbElement2D() + femodel.getNbElement3D(), listcells);
            //listcells->Delete();
            ////std::cout << listcells->GetNumberOfTuples() << std::endl;
            ////std::cout << types[9] << std::endl;
            ////std::cout << types[10] << std::endl;

            //m_mesh->SetCells(types, cells);
            //cells->Delete();
            //delete[] types;

            std::cout << m_mesh->GetNumberOfPoints() << std::endl;
            std::cout << m_mesh->GetNumberOfCells() << std::endl;
            int a = 1;
        }


    } //hbm
} //piper