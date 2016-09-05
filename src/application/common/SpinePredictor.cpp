#include "SpinePredictor.h"

#include <common/logging.h>

namespace piper {


QStringList SpinePredictor::postureNames() const
{
    return QStringList() << "Standing erect" << "Standing slouch" << "Seating erect" << "Supine" << "Forward flexed" << "Seating driving";
}

void SpinePredictor::compute(QString sourcePosture, QString targetPosture, double postureValue)
{
    pDebug() << "SpinePredictor::compute " << sourcePosture << " " << targetPosture << " " << postureValue;
}

}
