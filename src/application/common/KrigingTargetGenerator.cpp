#include "KrigingTargetGenerator.h"

#include "common/logging.h"
#include "common/OctaveProcess.h"
#include "common/Context.h"

namespace piper {



    void KrigingTargetGenerator::compute(piper::OctaveProcess* op, QString ScriptPath, QString ControlPointSet, double age, double ageTarget, QString ageUnit, QString inputCPFile, QString outputCPFile)
    {
        op->setScriptPath(ScriptPath);
        op->setScriptArguments(QStringList() << ControlPointSet << QString::number(age) << QString::number(ageTarget) << ageUnit << inputCPFile << outputCPFile);
        pInfo() << START << "Compute Target Control Points";
        try {
            op->executeScript();
        }
        catch (std::exception const& e) {
            pCritical() << "Kriging Target Control Points: " << e.what();
        }
        pInfo() << DONE;
    }

    void KrigingTargetGenerator::compute(QString ScriptPath, QString ControlPointSet, double age, double ageTarget, QString ageUnit, QString inputCPFile, QString outputCPFile) {
        compute(Context::instance().octaveProcessPtr(), ScriptPath, ControlPointSet, age, ageTarget, ageUnit, inputCPFile, outputCPFile);
    }

}
