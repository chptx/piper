#include "SpinePredictor.h"

#include "common/logging.h"
#include "common/OctaveProcess.h"

namespace piper {


QStringList SpinePredictor::postureNames() const
{
    return QStringList() << "Standing erect" << "Standing slouch" << "Seating erect" << "Supine" << "Forward flexed" << "Seating driving";
}

void SpinePredictor::compute(OctaveProcess * op, QString inputCSFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir)
{
    pDebug() << "SpinePredictor::compute " << sourcePosture << " " << targetPosture << " " << postureValue;
    op->setScriptPath("spinePredictor/Scripts_release/spinePredictor.m");
    op->setScriptArguments(QStringList() << inputCSFile << QString::number(sourcePosture) << QString::number(targetPosture) << QString::number(postureValue) << outputDir);
    try {
        op->executeScript();
    }
    catch (std::exception const& e) {
        pCritical() << "Spine predictor: " << e.what();
    }
}

}
