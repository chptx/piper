#include "AnthropometryModule.h"

#include <QStringList>
#include <QFile>
#include <QTextStream>

#include <common/helper.h>
#include <common/logging.h>
#include <common/Context.h>
#include <common/OctaveProcess.h>

namespace piper {

AnthropometryModule::AnthropometryModule()
    : m_testOctaveComputeResult(0)
{}

void AnthropometryModule::testOctaveCompute(QString a, QString b)
{
    pInfo() << START << "testOctaveCompute";
    OctaveProcess & op = Context::instance().octaveProcess();
    op.setMatlabCompatibleMode(false);
    //op.setScriptPath("test/test_octave_script_02.m");
	op.setScriptPath("test/octave_positionning_tool/mlab/CreateReconstitutionListXmlFiles.m");
	//op.setScriptPath("D:/pacquaut/Documents/octave_positionning_tool/mlab/RepositionSkeletonByDK.m");
	op.setScriptPath("test/octave_positionning_tool/mlab/RepositionSkeletonByIK.m");
	//op.setScriptPath("test/hello.m");
    QString outputFilePath = QString::fromStdString(tempDirectoryPath("anthropometry", true))+"/testOctaveCompute.dat";
    //op.setScriptArguments(QStringList() << outputFilePath << a << b);
	op.setScriptArguments(QStringList() << outputFilePath);
    try {
		op.setOutput();
        op.executeScript();
    }
    catch (std::exception const& e) {
        pCritical() << e.what();
        return;
    }
    QFile outputFile(outputFilePath);
    outputFile.open(QIODevice::ReadWrite | QIODevice::Text);
    QTextStream(&outputFile) >> m_testOctaveComputeResult;
    emit testOctaveComputeResultChanged(m_testOctaveComputeResult);
    pInfo() << DONE;
}

}
