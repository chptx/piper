#include "XMLValidationProcess.h"

#include <QCoreApplication>
#include <QDebug>

namespace piper {

XMLValidationProcess::XMLValidationProcess(QString const& file, QString const& fileDTD)
{
    setProgram(validationProgram());
    QStringList args;
    args << "--noout";
    args << "--dtdvalid" << QCoreApplication::applicationDirPath() + "/" + fileDTD;
    args << file;
    setArguments(args);
}

bool XMLValidationProcess::canBeStarted()
{
    if (QProcess::Running != state())
        start();
    return waitForStarted();
}

bool XMLValidationProcess::isValid()
{
    if (QProcess::Running != state())
        start();
    if (waitForStarted()) {
        waitForFinished();
        return exitStatus()==QProcess::NormalExit && exitCode()==0;
    }
    else
        return false;

}

}
