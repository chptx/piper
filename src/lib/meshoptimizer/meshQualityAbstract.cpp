#include "meshQualityAbstract.h"

#include "meshOptimizer.h"

namespace piper {
    namespace meshoptimizer {


        boost::container::vector<vtkOBBNodePtr> meshQualityAbstract::generateSelectionBoxes(bool) { return boost::container::vector<vtkOBBNodePtr>(); };

        meshQualityAbstract::meshQualityAbstract() : m_dim(DIM::ALL), m_fem(nullptr) {};
        bool meshQualityAbstract::isValidMetrics(QualityMetrics const& metric) const {
            return (m_validmetrics.find(metric) != m_validmetrics.end());
        }
    }
}
