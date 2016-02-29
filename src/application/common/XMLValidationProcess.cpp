#include "XMLValidationProcess.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>

namespace piper {

XMLValidationProcess::XMLValidationProcess()
{
    setProcessChannelMode(QProcess::MergedChannels);
    if (QFileInfo(QCoreApplication::applicationDirPath() + "/" +validationProgram()).exists())
        setProgram(QCoreApplication::applicationDirPath() + "/" +validationProgram());
    else
        setProgram(validationProgram());
}

void XMLValidationProcess::setInput(QString const& file, QString const& fileDTD)
{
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
