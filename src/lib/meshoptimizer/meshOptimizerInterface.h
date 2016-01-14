#ifndef MESHOPTIMIZER_PIPER_INTERFACE_H
#define MESHOPTIMIZER_PIPER_INTERFACE_H

#include "hbm/FEModel.h"
#include "meshQualityAbstract.h"
#include "meshDamageDetector.h"

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define MESHOPTIMIZER_EXPORT
#endif

namespace piper {
    namespace meshoptimizer {
        enum class METRIC_TYPE {
            VTK=0,
            MESQUITE,
			SURFSMOOTH,
            SIZE,
        };

        class MESHOPTIMIZER_EXPORT meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            ~meshOptimizerInterface();

            void reset();
			// allows to write threshold values into the meshQuality objects
			void meshOptimizerInterface::updateThresholds(std::map<meshoptimizer::QualityMetrics, double>& thresholds);
            void setMetric(METRIC_TYPE metric);
            void setOptimized(bool truefalse);
			void setIsQualityComputed(bool truefalse);
            METRIC_TYPE getMetric() const;

            void initialize(piper::hbm::FEModel& hbm);			
			/// <summary>
			/// Sets the model in the state before deformation. Use this before invoking mesh damage detection.
			/// </summary>
			/// <param name="hbm">The HBM model.</param>
			void setModelBeforeDeformation(piper::hbm::FEModel& hbm);
            void computeMeshQuality();		
            void identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold, std::vector<hbm::Id>& Vid, std::vector<std::vector<int>>& numbelem, hbm::VId & vid_ignore);

            void optimizeMeshQuality();
            //void optimizeMeshQuality(std::vector<hbm::ElemDef>& elemdef, hbm::Nodes& nd);
			void smoothMeshSurface(hbm::Id const id);
            void optimizeMeshQuality(hbm::Id const id);
            void optimizeMeshQuality(hbm::Id const id, hbm::VId const& vidSkin, std::vector<meshoptimizer::QualityMetrics> const& metrics);

            double getMaxValueMetric3D(meshoptimizer::QualityMetrics const& metric) const;
            double getMinValueMetric3D(meshoptimizer::QualityMetrics const& metric) const;
			
			/// returns the object that computed the quality
			/// temporary, should not be needed once all mesh quality modules return output in the same format. TJ
			meshQualityAbstract* getMeshQualityComputer() { return m_quality; };

            bool isOptimized() const {return m_isOptimized; };
            bool isQualityComputed() const { return m_isQualityComputed; };

            void exportQuality(std::string const& filename) const;

        private:
            piper::hbm::FEModel* m_fem;
            meshQualityAbstract* m_quality;
            bool m_isOptimized;
            bool m_isQualityComputed;
            hbm::VId m_groupToOptimize;
            METRIC_TYPE m_metricType;
            std::map<hbm::Id, std::map<meshoptimizer::QualityMetrics,hbm::VId>> m_lowQualityElements;
            hbm::VId m_skinnodeid;
        };

    }//meshoptimizer
}//piper



#endif