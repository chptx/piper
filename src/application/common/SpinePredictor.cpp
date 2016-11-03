#include "SpinePredictor.h"

#include "common/logging.h"
#include "common/OctaveProcess.h"
#include "common/Context.h"

namespace piper {


QStringList SpinePredictor::postureNames() const
{
    return QStringList() << "Standing erect" << "Standing slouch" << "Seating erect" << "Supine" << "Forward flexed" << "Seating driving";
}

void SpinePredictor::compute(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir, bool alignOnGravity)
{
    op->setScriptPath("spinePredictor/Scripts_release/spinePredictor.m");
    op->setScriptArguments(QStringList() << inputCSFile << inputGravityFile << QString::number(sourcePosture+1) << QString::number(targetPosture+1) << QString::number(postureValue) << outputDir << (alignOnGravity ? "1" : "0") );
    pInfo() << START << "Spine prediction";
    try {
        op->executeScript();
    }
    catch (std::exception const& e) {
        pCritical() << "Spine predictor: " << e.what();
    }
    pInfo() << DONE;
}

void SpinePredictor::compute(QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir, bool alignOnGravity) {
    compute(Context::instance().octaveProcessPtr(), inputCSFile, inputGravityFile, sourcePosture, targetPosture, postureValue, outputDir, alignOnGravity);
}

}
