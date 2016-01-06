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


        class HBM_EXPORT vtkUnstructuredGridPIPER   {
        public:
            vtkUnstructuredGridPIPER();
			vtkUnstructuredGridPIPER(FEModel& femodel);
			static vtkUnstructuredGridPIPER* New();

            vtkUnstructuredGrid* getVTKMesh() {
                return m_mesh;
            };

            void setMesh(FEModel& femodel);
            void read(std::string const& filename);
            void write(std::string const& filename) const;

            void updateFEmodelNode(FEModel& femodel);
            void updateFEmodelElement(FEModel& femodel);

        private:
            vtkSmartPointer<vtkUnstructuredGrid> m_mesh;
        };

    }
}

#endif // PIPER_HBM_MESHLOADERVTK_H
