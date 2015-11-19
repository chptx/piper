#ifndef MESHQUALITYABSTRACT_PIPER_H
#define MESHQUALITYABSTRACT_PIPER_H

#include "hbm/HumanBodyModel.h"
#include "hbm/MeshLoaderVTK.h"

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

namespace piper {
    namespace meshoptimizer {

        enum class QualityMetrics;
        class MESHOPTIMIZER_EXPORT meshQualityAbstract {
        public:
            meshQualityAbstract() {};
            virtual ~meshQualityAbstract() {};

            virtual void reset()=0;
            virtual void setMesh(hbm::FEModel& fem)=0;
            virtual void computeQuality()=0;
            virtual void writeQualityResults(std::string const& filename)=0;
            virtual bool getQualityMetrics_2D(QualityMetrics metric, hbm::Id& id, double& metricvalue) const=0;
            virtual bool getQualityMetrics_3D(QualityMetrics metric, hbm::Id& id, double& metricvalue) const=0;
            virtual hbm::VId findmetricsbelow_3D(QualityMetrics metric, double const& threshold)=0;

        };



    }//meshoptimizer
}//piper



#endif