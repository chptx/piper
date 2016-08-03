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
    op.setScriptPath("test/test_octave_script_02.m");
    QString outputFilePath = QString::fromStdString(tempDirectoryPath("anthropometry", true))+"/testOctaveCompute.dat";
    op.setScriptArguments(QStringList() << outputFilePath << a << b);
    try {
        op.executeScript();
    }
    catch (std::exception const& e) {
        pCritical() << e.what();
        return;
    }
    QFile outputFile(outputFilePath);
    outputFile.open(QIODevice::ReadOnly | QIODevice::Text);
    QTextStream(&outputFile) >> m_testOctaveComputeResult;
    emit testOctaveComputeResultChanged(m_testOctaveComputeResult);
    pInfo() << DONE;
}

}
