#include "SpinePredictor.h"

#include <common/logging.h>

namespace piper {


QStringList SpinePredictor::postureNames() const
{
    return QStringList() << "Standing erect" << "Standing slouch" << "Seating erect" << "Supine" << "Forward flexed" << "Seating driving";
}

void SpinePredictor::compute(int sourcePosture, int targetPosture, double postureValue)
{
    pDebug() << "SpinePredictor::compute " << sourcePosture << " " << targetPosture << " " << postureValue;
}

}
