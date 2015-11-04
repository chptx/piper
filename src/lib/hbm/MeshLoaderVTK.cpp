#include "MeshLoaderVTK.h"

#include "vtkFloatArray.h"
#include "vtkPoints.h"
#include "vtkCellType.h"
#include "vtkIdTypeArray.h"
#include "vtkCellArray.h"

namespace piper {
    namespace hbm {
        vtkUnstructuredGridPIPER::vtkUnstructuredGridPIPER(FEModel& femodel) : m_mesh(vtkSmartPointer<vtkUnstructuredGrid>::New()) {
            m_mesh->Allocate();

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

            vtkIdType list[8];
            // insert elements 1D
            for (Elements1D::const_iterator ite = elem1D.begin(); ite != elem1D.end(); ++ite) {
                ElemDef curelem = elem1D.curDef(ite)->get();
                for (auto n = 0; n < curelem.size(); ++n)
                    list[n] = curelem[n];
                m_mesh->InsertNextCell(VTK_LINE, 2, list);
            }


            // insert elements 2D
            for (Elements2D::const_iterator ite = elem2D.begin(); ite != elem2D.end(); ++ite) {
                ElemDef curelem = elem2D.curDef(ite)->get();
                for (auto n = 0; n<curelem.size(); ++n)
                    list[n] = curelem[n];
                if ((elem2D.curDef(ite)->getType() == ELT_TRI) || (elem2D.curDef(ite)->getType() == ELT_TRI_THICK))
                    m_mesh->InsertNextCell(VTK_TRIANGLE, 3, list);
                else
                    m_mesh->InsertNextCell(VTK_QUAD, curelem.size(), list);
            }

            // insert elements 3D
            for (Elements3D::const_iterator ite = elem3D.begin(); ite != elem3D.end(); ++ite) {
                ElemDef curelem = elem3D.curDef(ite)->get();
                for (auto n = 0; n<curelem.size(); ++n)
                    list[n] = curelem[n];
                if (elem3D.curDef(ite)->getType() == ELT_HEXA)
                    m_mesh->InsertNextCell(VTK_HEXAHEDRON, curelem.size(), list);
                else if (elem3D.curDef(ite)->getType() == ELT_PENTA)
                    m_mesh->InsertNextCell(VTK_WEDGE, curelem.size(), list);
                else if (elem3D.curDef(ite)->getType() == ELT_TETRA)
                    m_mesh->InsertNextCell(VTK_TETRA, curelem.size(), list);
                else if (elem3D.curDef(ite)->getType() == ELT_PYRA)
                    m_mesh->InsertNextCell(VTK_PYRAMID, curelem.size(), list);
            }
            femodel.setMeshDef_NID();
        }


    } //hbm
} //piper