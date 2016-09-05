#include "SpinePredictor.h"

#include <common/logging.h>

namespace piper {


QStringList SpinePredictor::postureNames() const
{
    return QStringList() << "standing" << "seating" << "forward_flexed";
}

void SpinePredictor::compute(QString sourcePosture, QString targetPosture, double postureValue)
{
    pDebug() << "SpinePredictor::compute " << sourcePosture << " " << targetPosture << " " << postureValue;
}

}
