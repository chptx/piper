#ifndef MESHQUALITYMESQUITE_PIPER_H
#define MESHQUALITYMESQUITE_PIPER_H

#include "meshQualityAbstract.h"
#include "meshOptimizer.h"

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
    namespace meshoptimizer {
        class meshOptimizer;



        class MESHOPTIMIZER_EXPORT meshQualityMesquite : public meshQualityAbstract {
        public:

            meshQualityMesquite();
            ~meshQualityMesquite();

            //implemente pure vitual function
            void reset();
            void setMesh(hbm::FEModel& fem);
            void computeQuality();
            void writeQualityResults(std::string const& filename);
            bool getQualityMetrics_2D(QualityMetrics const metric, hbm::Id& id, double& metricvalue) const { return false; };
            bool getQualityMetrics_3D(QualityMetrics const metric, hbm::Id& id, double& metricvalue) const;
            bool getQualityMetrics_2D(QualityMetrics const metric, hbm::VId& id, std::vector<double>& metricvalue) const { return false; };
            bool getQualityMetrics_3D(QualityMetrics const metric, hbm::VId& id, std::vector<double>& metricvalue) const;
            hbm::VId findmetricsbelow_3D(QualityMetrics metric, double const& threshold) const;
            hbm::VId findmetricsabove_3D(QualityMetrics metric, double const& threshold) const;


        private:
            std::map<QualityMetrics, std::string> m_metrics;
            meshOptimizer* m_mesh;
        };



    }//meshoptimizer
}//piper



#endif