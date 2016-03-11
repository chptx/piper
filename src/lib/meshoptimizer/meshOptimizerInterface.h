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

	namespace hbm {
		class HumanBodyModel;
	}

    namespace meshoptimizer {
        enum class METRIC_TYPE {
            VTK=0,
            MESQUITE,
			SURFSMOOTH,
            SIZE,
        };
		
		/// <summary>
		/// Algorithms used by the surface smoothing
		/// </summary>
		enum class SURFSMOOTH_ALG {
			LAPLACE,
			TAUBIN_FIR,
			KRIG_BOX,
			ELE_INV_KRIG
		};


        class MESHOPTIMIZER_EXPORT meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            ~meshOptimizerInterface();

            void reset();
			// allows to write threshold values into the meshQuality objects
			void updateThresholds(std::map<meshoptimizer::QualityMetrics, double>& thresholds);
            void setMetric(METRIC_TYPE metric);
            void setOptimized(bool truefalse);
			void setIsQualityComputed(bool truefalse);
            METRIC_TYPE getMetric() const;

            void initialize(piper::hbm::FEModel& hbm);			
			/// <summary>
			/// Sets the model in the state before deformation. Use this before invoking mesh damage detection.
			/// </summary>
			/// <param name="fem">The FE model.</param>
			void setModelBeforeDeformation(piper::hbm::FEModel& fem);
            void computeMeshQuality();		
            void identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold, std::vector<hbm::Id>& Vid, std::vector<std::vector<int>>& numbelem, hbm::VId & vid_ignore);

            void optimizeMeshQuality();
			/// <summary>
			/// Smoothes the mesh based on its surface.
			/// </summary>
			/// <param name="alg">The algorithm to use for the smoothing.</param>
			/// <param name="hbm">The HBM that is being smoothed.</param>
			void smoothMeshSurface(SURFSMOOTH_ALG alg, hbm::HumanBodyModel *hbm);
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
			
			/// <summary>
			/// Returns sets of elements with quality below the selected threshold.
			/// Make sure quality was computed before calling this, otherwise it will be empty.
			/// </summary>
			/// <returns>A pointer to a map of element IDs. Each entry is indexed by the ID of the group to which the elements belong
			/// and each of these entries is itself a map of vectors with element IDs, mapped based on a quality metric.</returns>
			std::map<hbm::Id, std::map<meshoptimizer::QualityMetrics, hbm::VId>> *getLowQualityElements();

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
