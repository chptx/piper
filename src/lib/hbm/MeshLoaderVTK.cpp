#include "MeshLoaderVTK.h"

#include "vtkFloatArray.h"
#include "vtkPoints.h"
#include "vtkCellType.h"
#include "vtkIdTypeArray.h"
#include "vtkCellArray.h"
#include "vtkXMLUnstructuredGridWriter.h"
#include "vtkXMLUnstructuredGridReader.h"
#include "vtkIntArray.h"
#include "vtkCellData.h"
#include "vtkPointData.h"
#include "vtkPoints.h"
#include "vtkCell.h"


#include <vector>

namespace piper {
    namespace hbm {
        vtkUnstructuredGridPIPER::vtkUnstructuredGridPIPER() : m_mesh(vtkSmartPointer<vtkUnstructuredGrid>::New()) {
            m_mesh->Allocate();
        }

        vtkUnstructuredGridPIPER::vtkUnstructuredGridPIPER(FEModel& femodel) : m_mesh(vtkSmartPointer<vtkUnstructuredGrid>::New()) {
            m_mesh->Allocate();
            setMesh(femodel);
 
        }

        void vtkUnstructuredGridPIPER::read(std::string const& filename) {
            vtkSmartPointer<vtkXMLUnstructuredGridReader> reader =
                vtkSmartPointer<vtkXMLUnstructuredGridReader>::New();
            reader->SetFileName(filename.c_str());
            reader->Update();
            m_mesh->Initialize();
            m_mesh = reader->GetOutput();
            //

        }

        void vtkUnstructuredGridPIPER::write(std::string const& filename) const {
            vtkSmartPointer<vtkXMLUnstructuredGridWriter> writer =
                vtkSmartPointer<vtkXMLUnstructuredGridWriter>::New();
            writer->SetFileName(filename.c_str());
            writer->SetInputData(m_mesh);
            writer->Write();
        }

		vtkPolyData *vtkUnstructuredGridPIPER::get2DElements() {
			if (m_2DElementMesh == nullptr) { // if it wasnt created yet, create it
				m_2DElementMesh = vtkSmartPointer<vtkPolyData>::New();
				m_2DElementMesh->Allocate();
				// copy pointers to vertex data (the arrays are shared for both polydata and unstrgrid, not copied)
				m_2DElementMesh->SetPoints(m_mesh->GetPoints());
				m_2DElementMesh->GetPointData()->SetScalars(m_mesh->GetPointData()->GetScalars("nid"));
				m_2DElementMesh->GetPointData()->SetScalars(m_mesh->GetPointData()->GetScalars("eid"));

				// copy connectivity - extract only 2D elements from the cell data
				for (int i = 0; i < m_mesh->GetNumberOfCells(); i++) {
					vtkCell *curCell = m_mesh->GetCell(i);
					if (curCell->GetCellType() == VTK_TRIANGLE || curCell->GetCellType() == VTK_QUAD)
						m_2DElementMesh->InsertNextCell(curCell->GetCellType(), curCell->GetPointIds());
				}				
			}
			
			return m_2DElementMesh;
		}

		static int count = 0;

		void vtkUnstructuredGridPIPER::updateFEmodelNodes(FEModel& femodel) {
			int nb = m_mesh->GetNumberOfPoints();
			
			for (int i = 0; i < nb; i++) {
				Id curid = m_mesh->GetPointData()->GetArray("nid")->GetComponent(i, 0);
				double coord[3];
				m_mesh->GetPoint(i, coord);

				femodel.getNodes().getContainer().at(curid)->setCoord(coord[0], coord[1], coord[2]);				
			}
		}

        void vtkUnstructuredGridPIPER::generateFEmodelNodes(FEModel& femodel) {
            int nb = m_mesh->GetNumberOfPoints();
            for (int i = 0; i < nb; i++) {
				Id curid = m_mesh->GetPointData()->GetArray("nid")->GetTuple1(i);// GetComponent(i, 0);
                double coord[3];
                m_mesh->GetPoint(i, coord);

				Node* curnode = new Node(curid);
				curnode->setCoord(coord[0], coord[1], coord[2]);
				femodel.set(curnode);
            }
        }

		void vtkUnstructuredGridPIPER::generateFEmodelElements(FEModel& femodel) {
            int nb = m_mesh->GetNumberOfPoints();
            VId vnid;
            for (int i = 0; i < nb; i++) {
                Id curid = m_mesh->GetPointData()->GetArray("nid")->GetComponent(i, 0);
                vnid.push_back(curid);
            }
            nb = m_mesh->GetNumberOfCells();
            vtkSmartPointer<vtkIdList> pointids = vtkSmartPointer<vtkIdList>::New();
            ElemDef elemdef;
            for (int i = 0; i < nb; i++) {
                elemdef.clear();
                Id curid = m_mesh->GetCellData()->GetArray("eid")->GetComponent(i, 0);
                int type = m_mesh->GetCellType(i);
                vtkCell *cell = m_mesh->GetCell(i);
                pointids = cell->GetPointIds();
                //cell->Delete();
                for (size_t n = 0; n < pointids->GetNumberOfIds(); n++)
                    elemdef.push_back(vnid[pointids->GetId(n)]);
                if (type == VTK_LINE) {//1D
                        Element1D* elem = new Element1D(curid);
                        elem->setElemDef(elemdef);
                        femodel.set(elem);
                }
                else if ((type == VTK_TRIANGLE) || (type == VTK_QUAD)) {//2D
                        Element2D* elem = new Element2D(curid);
                        elem->setElemDef(elemdef);
                        femodel.set(elem);
                }
                else { //3D
                        Element3D* elem = new Element3D(curid);
                        elem->setElemDef(elemdef);
                        femodel.set(elem);
                }
 
            }
        }

        void vtkUnstructuredGridPIPER::setMesh(FEModel& femodel) {
            femodel.setMeshDef_INDEX();
            std::vector< Id> vid = femodel.getListNid();

            // insert Points coordinates
            vtkSmartPointer<vtkFloatArray> coords = vtkSmartPointer<vtkFloatArray>::New();
            coords->SetNumberOfComponents(3);
            coords->SetNumberOfTuples(femodel.getNbNode());

            for (auto i = 0; i < femodel.getNbNode(); i++) {
                double coord[3];
                coord[0] = femodel.getNode(i).getCoordX();
                coord[1] = femodel.getNode(i).getCoordY();
                coord[2] = femodel.getNode(i).getCoordZ();
                coords->SetTuple(i, coord);
            }
            vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
            points->SetData(coords);
            m_mesh->SetPoints(points);


            vtkIdType list[8];
            VId veid;
            // insert elements 1D
            const Elements1D& elem1D = femodel.getElements1D();
            for (Elements1D::const_iterator ite = elem1D.begin(); ite != elem1D.end(); ++ite) {
                ElemDef curelem = elem1D.curDef(ite)->get();
                veid.push_back(elem1D.curId(ite));
                for (auto n = 0; n < curelem.size(); ++n)
                    list[n] = curelem[n];
                m_mesh->InsertNextCell(VTK_LINE, 2, list);
            }

            // insert elements 2D
            const Elements2D& elem2D = femodel.getElements2D();
            for (Elements2D::const_iterator ite = elem2D.begin(); ite != elem2D.end(); ++ite) {
                ElemDef curelem = elem2D.curDef(ite)->get();
                veid.push_back(elem2D.curId(ite));
                for (auto n = 0; n<curelem.size(); ++n)
                    list[n] = curelem[n];
                if ((elem2D.curDef(ite)->getType() == ELT_TRI) || (elem2D.curDef(ite)->getType() == ELT_TRI_THICK))
                    m_mesh->InsertNextCell(VTK_TRIANGLE, 3, list);
                else
                    m_mesh->InsertNextCell(VTK_QUAD, curelem.size(), list);
            }

            // insert elements 3D
            const Elements3D& elem3D = femodel.getElements3D();
            for (Elements3D::const_iterator ite = elem3D.begin(); ite != elem3D.end(); ++ite) {
                ElemDef curelem = elem3D.curDef(ite)->get();
                veid.push_back(elem3D.curId(ite));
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


            // insert nid as pointdata
            vtkIntArray *nid = vtkIntArray::New();
            nid->SetNumberOfComponents(1);
            nid->SetNumberOfTuples(femodel.getNbNode());
            nid->SetName("nid");
            int *ptrnid;
            ptrnid = nid->GetPointer(0);
            for (VId::const_iterator it = vid.begin(); it != vid.end(); ++it)
                *ptrnid++ = *it;
            m_mesh->GetPointData()->AddArray(nid);
            if (!m_mesh->GetPointData()->GetScalars())
            {
                m_mesh->GetPointData()->SetScalars(nid);
            }
            nid->Delete();

            // insert eid as celldata
            vtkIntArray *eid = vtkIntArray::New();
            eid->SetNumberOfComponents(1);
            eid->SetNumberOfTuples(m_mesh->GetNumberOfCells());
            eid->SetName("eid");
            int *ptreid;
            ptreid = eid->GetPointer(0);
            for (VId::const_iterator it = veid.begin(); it != veid.end(); ++it)
                *ptreid++ = *it;
            m_mesh->GetCellData()->AddArray(eid);
            if (!m_mesh->GetCellData()->GetScalars())
            {
                m_mesh->GetCellData()->SetScalars(eid);
            }
            eid->Delete();

            femodel.setMeshDef_NID();
        }



    } //hbm
} //piper