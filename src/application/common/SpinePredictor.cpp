#include "SpinePredictor.h"

#include "common/logging.h"
#include "common/OctaveProcess.h"
#include "common/Context.h"

namespace piper {


QStringList SpinePredictor::postureNames() const
{
    return QStringList() << "Standing erect" << "Standing slouch" << "Seating erect" << "Supine" << "Forward flexed" << "Seating driving";
}

void SpinePredictor::setupOctaveProcess(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, double latFlexTL, double latFlexC, QString outputDir, bool alignOnGravity)
{
    op->setScriptPath("spinePredictor/Scripts_release/spinePredictor.m");
    op->setScriptArguments(QStringList() << inputCSFile << inputGravityFile << QString::number(sourcePosture+1) << QString::number(targetPosture+1) << QString::number(postureValue) << QString::number(latFlexTL) << QString::number(latFlexC) << outputDir << (alignOnGravity ? "1" : "0") );
}

void SpinePredictor::compute(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, double latFlexTL, double latFlexC, QString outputDir, bool alignOnGravity)
{
    setupOctaveProcess(op, inputCSFile, inputGravityFile, sourcePosture, targetPosture, postureValue, latFlexTL, latFlexC, outputDir, alignOnGravity);
    pInfo() << START << "Spine prediction";
    try {
        op->executeScript();
    }
    catch (std::exception const& e) {
        pCritical() << "Spine predictor: " << e.what();
    }
    pInfo() << DONE;
}

void SpinePredictor::startCompute(QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, double latFlexTL, double latFlexC, QString outputDir, bool alignOnGravity) {
    setupOctaveProcess(Context::instance().octaveProcessPtr(), inputCSFile, inputGravityFile, sourcePosture, targetPosture, postureValue, latFlexTL, latFlexC, outputDir, alignOnGravity);
    connect(Context::instance().octaveProcessPtr(), SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(onScriptFinished(int, QProcess::ExitStatus)), Qt::UniqueConnection);
    pInfo() << START << "Spine prediction";
    Context::instance().octaveProcess().startScript();
}

void SpinePredictor::onScriptFinished(int exitCode, QProcess::ExitStatus exitStatus) {
    if (!Context::instance().octaveProcess().isLastExecutionSuccessful()) {
        pCritical() << "Spine predictor: " << Context::instance().octaveProcess().errorMessage();
    }
    else {
        pInfo() << DONE;
        computeFinished();
    }
}

}
