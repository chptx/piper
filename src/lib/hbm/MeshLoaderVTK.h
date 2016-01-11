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


        class HBM_EXPORT vtkUnstructuredGridPIPER   {
        public:
            vtkUnstructuredGridPIPER();
			vtkUnstructuredGridPIPER(FEModel& femodel);
			static vtkUnstructuredGridPIPER* New();

            vtkUnstructuredGrid* getVTKMesh() {
                return m_mesh;
            };

			vtkUnstructuredGrid* getVTKEntityMesh() {
				return m_entitymesh;
			};

            void setMesh(FEModel& femodel);


			/// <summary>
			/// Set the Entity based Mesh
			/// </summary>
			/// <see also cref="setMesh" />
			void setEntityMesh(Entity entity, FEModel& m_fem);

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
			/// vertex position data is shared between the returned object and this vtkUnstructuredGridPIPER,
			/// so altering the returned object will alter this one as well. Do not dispose of the returned object, it will be disposed
			/// together with this vtkUnstructuredGridPIPER (make your own copy of the polydata if you want to dispose of the un.grid but keep the polydata).
			/// </returns>
			vtkPolyData *get2DElements();
			
			/// <summary>
			/// Uses vtkDataSetSurfaceFilter to extract the surface "shell" of the given unstructured grid.
			/// NOT IMPLEMENTED YET
			/// </summary>
			/// <seealso cref="get2DElements" />
			/// <returns>A newly created triangular mesh.</returns>
			vtkPolyData *extractSurface();

			
			/// <summary>
			/// Copies node positions from this vtkUnstructuredGridPIPER to the specified FEModel.
			/// </summary>
			/// <param name="femodel">The model that you want to update with new coordinates.</param>
			void updateFEmodelNodes(FEModel& femodel);

			
			/// <summary>
			/// Creates nodes as piper::hbm::Node instances based on the vertices of this vtkUnstructuredGridPIPER
			/// and sets them to the specified model.
			/// </summary>
			/// <param name="femodel">The FE model to which the nodes will be assigned.</param>
			void generateFEmodelElements(FEModel& femodel);


			/// <summary>
			/// Creates elements as piper::hbm::Element instances based on the cells of this vtkUnstructuredGridPIPER
			/// and sets them to the specified model.
			/// </summary>
			/// <param name="femodel">The FE model to which the elements will be assigned.</param>
			void generateFEmodelNodes(FEModel& femodel);

        private:
            vtkSmartPointer<vtkUnstructuredGrid> m_mesh;
			vtkSmartPointer<vtkUnstructuredGrid> m_entitymesh;
			vtkSmartPointer<vtkPolyData> m_2DElementMesh;
        };

    }
}

#endif // PIPER_HBM_MESHLOADERVTK_H
