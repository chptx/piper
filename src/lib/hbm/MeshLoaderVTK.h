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
#include "vtkPolyData.h"

namespace piper {
    namespace hbm {


        class HBM_EXPORT vtkUnstructuredGridPIPER  {
        public:
            vtkUnstructuredGridPIPER();
            vtkUnstructuredGridPIPER(FEModel& femodel);

            vtkUnstructuredGrid* getVTKMesh() {
                return m_mesh;
            };

            void setMesh(FEModel& femodel);
            void read(std::string const& filename);
            void write(std::string const& filename) const;
			
			/// <summary>
			/// Extracts 2D elements (triangles and quads) from this instance of the grid and stores
			/// them as a vtkPolyData, including connectivity and scalar attributes.
			/// This in essence converts this vtkUnstructuredGridPIPER to vtkPolyData, assuming there are some 2D elements in the grid.
			/// This does NOT create any new data and does NOT extract surface from 3D element-based model. Use extractSurface for that.
			/// </summary>
			/// <seealso cref="extractSurface" />
			/// <returns>
			/// vtkPolyData representation of the surface of this vtkUnstructuredGridPIPER -
			/// all data (vertices, indices etc.) is shared between the returned object and this vtkUnstructuredGridPIPER.
			/// Altering the returned object will alter this one as well. Do not dispose of the returned object, it will be disposed
			/// together with this vtkUnstructuredGridPIPER (make your own copy of the polydata if you want to dispose of the un.grid but keep the polydata).
			/// </returns>
			vtkPolyData *extract2DElements();
			
			/// <summary>
			/// Uses vtkDataSetSurfaceFilter to extract the surface "shell" of the given unstructured grid.
			/// </summary>
			/// <seealso cref="extract2DElements" />
			/// <returns>A newly created triangular mesh. You are responsible for its disposal.</returns>
			vtkPolyData *extractSurface();

            void updateFEmodelNode(FEModel& femodel);
            void updateFEmodelElement(FEModel& femodel);

        private:
            vtkSmartPointer<vtkUnstructuredGrid> m_mesh;
        };

    }
}

#endif // PIPER_HBM_MESHLOADERVTK_H