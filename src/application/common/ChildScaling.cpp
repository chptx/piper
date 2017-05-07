#include "ChildScaling.h"

#include "common/logging.h"
#include "common/OctaveProcess.h"
#include "common/Context.h"
#include "common/helper.h"


namespace piper {


    bool ChildScaling::compute(piper::OctaveProcess* op, double age, double targetAge, QString targetfile, QString inputCPFile, QString outputCPFile)
    {
        ////addXMLPacakage
        //op->setScriptPath("xerces-2_11_0/addXMLPackage.m");
        //QString jar1 = piper::octaveScriptDirectoryPath() + QString::fromStdString("/xerces-2_11_0/xercesImpl.jar");
        //QString jar2 = piper::octaveScriptDirectoryPath() + QString::fromStdString("/xerces-2_11_0/xml-apis.jar");
        //op->setScriptArguments(QStringList() << jar1 << jar2);
        //pInfo() << START << "addXMLPackage";
        //try {
        //    op->executeScript();
        //}
        //catch (std::exception const& e) {
        //    pCritical() << "addXMLPackage: " << e.what();
        //}
        //pInfo() << DONE;


        QString jar1 = piper::octaveScriptDirectoryPath() + QString::fromStdString("/xerces-2_11_0/xercesImpl.jar");
        QString jar2 = piper::octaveScriptDirectoryPath() + QString::fromStdString("/xerces-2_11_0/xml-apis.jar");

        op->setScriptPath("ChildScaling/ChildScaling.m");
        op->setScriptArguments(QStringList() << QString::number(age) << QString::number(targetAge) << targetfile << inputCPFile << outputCPFile << jar1 << jar2);
        pInfo() << START << "Generate Target Points for Child Scaling";
        try {
            op->executeScript();
        }
        catch (std::exception const& e) {
            pCritical() << "Generate Target Points for Child Scaling failed: " << e.what();
            return false;
        }
        pInfo() << DONE;
        return true;
    }

    bool ChildScaling::compute(double age, double targetAge, QString targetfile, QString inputCPFile, QString outputCPFile) {
        return compute(Context::instance().octaveProcessPtr(), age, targetAge, targetfile, inputCPFile, outputCPFile);
    }

}
