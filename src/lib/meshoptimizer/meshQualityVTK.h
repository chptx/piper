#ifndef MESHQUALITYVTK_PIPER_H
#define MESHQUALITYVTK_PIPER_H

#include "meshQualityAbstract.h"

#include <Eigen/Dense>
#include <Eigen/Sparse>

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

using namespace Eigen;

namespace piper {
    namespace hbm {
        class vtkUnstructuredGridPIPER;
    }
    namespace meshoptimizer {



        class MESHOPTIMIZER_EXPORT meshQualityVTK: public meshQualityAbstract {
        public:


            meshQualityVTK();
            ~meshQualityVTK();

            void reset();
            void setMesh(hbm::FEModel& fem);
            void computeQuality();
            void writeQualityResults(std::string const& filename);
            bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const;
            bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const;
            bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const;
            bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const;
            bool getQualityMetrics_2D(QualityMetrics const& metric, std::vector<double>& metricvalue) const;
            bool getQualityMetrics_3D(QualityMetrics const& metric, std::vector<double>& metricvalue) const;
            double getMaxValueMetric3D(QualityMetrics const& metric) const;
            double getMinValueMetric3D(QualityMetrics const& metric) const;

			/// Finds all 3D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			bool findmetrics_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation)  const;

			/// Finds all 2D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			bool findmetrics_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation)  const {
				return false;
			};


        private:
            std::map<QualityMetrics, int> m_metrics;
            MatrixXd m_meshquality2D;
            MatrixXd m_meshquality3D;
            piper::hbm::vtkUnstructuredGridPIPER* m_mesh;
        };



    }//meshoptimizer
}//piper



#endif