#ifndef PIPER_HBM_MESHLOADERVTK_H
#define PIPER_HBM_MESHLOADERVTK_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "FEModel.h"
#include "vtkUnstructuredGrid.h"
#include "vtkSmartPointer.h"

namespace piper {
    namespace hbm {


        class HBM_EXPORT vtkUnstructuredGridPIPER  {
        public:
            vtkUnstructuredGridPIPER(FEModel& femodel);

            vtkUnstructuredGrid* getVTKMesh() {
                return m_mesh;
            };

        private:
            vtkSmartPointer<vtkUnstructuredGrid> m_mesh;

            //vtkUnstructuredGridPIPER() {
            //    m_mesh = vtkSmartPointer<vtkUnstructuredGrid>::New();
            //};
            //~vtkUnstructuredGridPIPER() {};
        };

    }
}

#endif // PIPER_HBM_MESHLOADERVTK_H