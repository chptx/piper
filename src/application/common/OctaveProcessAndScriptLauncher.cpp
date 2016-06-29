#include "OctaveProcessAndScriptLauncher.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>
#include <iostream>

namespace piper {

 OctaveProcessAndScriptLauncher::OctaveProcessAndScriptLauncher()
{
    const QString dd();
    setProcessChannelMode(QProcess::MergedChannels);
    QFile  octaveExe("C:/Lib/octave-4.0.2/bin/octave-gui.exe");//
    if (QFileInfo(octaveExe).exists())
    {
        setProgram(octaveExe.fileName());
    }
    else
    {
        setProgram(validationProgram());
        QString *s = new QString(QCoreApplication::applicationDirPath() + "/" + validationProgram());
    }
}

 void OctaveProcessAndScriptLauncher::setInput(QString const& inputScript)
{
    QStringList args;
    args << "--silent";                 
    args << "--interactive"; 
    args << inputScript;
    args << "file";
    setArguments(args);
}
 
 void OctaveProcessAndScriptLauncher::setOutput(QString const& outputResultFile)
 {
     //QFile file("D:/mear/build/bin/Release/prout.m");
     
     setStandardOutputFile(outputResultFile);
 }
 

 bool OctaveProcessAndScriptLauncher::canBeStarted()
{
    if (QProcess::Running != state())
        start();
    return waitForStarted();
}

 bool OctaveProcessAndScriptLauncher::isValid()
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
