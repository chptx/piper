#ifndef MESHQUALITYMESQUITE_PIPER_H
#define MESHQUALITYMESQUITE_PIPER_H

#include "meshQualityAbstract.h"

#include <map>
#include <string>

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
        class meshOptimizer;



        class MESHOPTIMIZER_EXPORT meshQualityMesquite : public meshQualityAbstract {
        public:

            meshQualityMesquite();
            ~meshQualityMesquite();

            //implemente pure vitual function
            void reset();
            void setMesh(hbm::FEModel& fem);
            void computeQuality();
            
            /// <summary>
            /// Make each quality value become the difference between it and the quality value of the baseline model.
            /// processBaselineMesh must have been called before this!
            /// </summary>
            /// <param name="curValues">The current quality values.</param>
            /// <param name="metricName">Name of the metric.</param>
            void makeQualityValuesRelative(std::vector<double> *curValues, std::string metricName);

            void writeQualityResults(std::string const& filename);
            virtual bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) override { return false; };
            virtual bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) override { return false; };
            virtual bool getQualityMetrics_2D(QualityMetrics const& metric, std::vector<double>& metricvalue) override { return false; };

            virtual bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) override;
            virtual bool getQualityMetrics_3D(QualityMetrics const& metric, std::vector<double>& metricvalue) override;
			virtual bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) override;
            
            virtual double getMaxValueMetric3D(QualityMetrics const& metric) override;
            virtual double getMinValueMetric3D(QualityMetrics const& metric) override;
            
            /// <summary>
            /// If <c>setQualityUseBaselineModel(<b>true</b>)</c> was called before this call, 
            /// quality of the specified fem will be compute and stored to be later used for comparison with the quality of the current mesh.
            /// </summary>
            /// <param name="fem">The baseline model to use for quality comparison.</param>
            virtual void processBaselineMesh(hbm::FEModel& fem) override;

        protected:
            //std::map<QualityMetrics, std::string> m_metrics;
			meshOptimizer* m_mesh;
            meshOptimizer* m_BaselineMesh;
			/// Finds all 3D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			virtual bool findmetrics_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation) override;

			/// Finds all 2D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
            virtual bool findmetrics_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
                std::function<bool(double, double)> compareOperation) override {
                return false;
            };
        };



    }//meshoptimizer
}//piper



#endif