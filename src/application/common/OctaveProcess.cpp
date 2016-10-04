#include "OctaveProcess.h"

#include <QCoreApplication>
#include <QProcessEnvironment>
#include <QFileInfo>
#include <QDebug>

#include <iostream>

#include "common/logging.h"
#include "common/helper.h"

namespace piper
{

    //Default constructor
    OctaveProcess::OctaveProcess()
        : m_matlabCompatibleMode(false)
        , m_persist(false)
    {
        setProcessChannelMode(QProcess::MergedChannels);

        //If piper have been regulary installed on a computer 
        if (QProcessEnvironment::systemEnvironment().contains("OCTAVE_ROOT")) {
            // If the user/dev specified an octave installation, use it
            setProgram(QProcessEnvironment::systemEnvironment().value("OCTAVE_ROOT") + "/bin/octave-cli");
        }
        else {
            // Look for Octave in the application folder
            QString octavePath = QCoreApplication::applicationDirPath() + "/octave/bin/octave-cli";
            if (QFileInfo(octavePath).exists())
                setProgram(octavePath);
            else
                // if not found try to use the system wide installed octave
                setProgram("octave-cli");
        }
    }

    void OctaveProcess::setScriptPath(QString script)
    {
        QFileInfo scriptFileInfo(piper::octaveScriptDirectoryPath() + "/" + script);
        if (!scriptFileInfo.exists())
            throw std::runtime_error("Octave script not found: "+script.toStdString());
        m_scriptPath = script;
    }

    void OctaveProcess::setScriptArguments(QStringList scriptArguments)
    {
        m_scriptArguments = scriptArguments;
    }

    void OctaveProcess::prepareOctaveProcess()
    {
        QFileInfo scriptFileInfo(piper::octaveScriptDirectoryPath() + "/" + m_scriptPath);
        setWorkingDirectory(scriptFileInfo.absolutePath());

        QStringList args;
        args << "--silent";
        if (m_matlabCompatibleMode)
            args << "--traditional";
    if (m_persist)
        args << "--persist";
        args << scriptFileInfo.fileName();
        args << m_scriptArguments;
        setArguments(args);
    }

    void OctaveProcess::executeScript()
    {
        prepareOctaveProcess();
        if (QProcess::Running != state())
            start();
        if (waitForStarted()) {
            waitForFinished();
            if (exitStatus()!=QProcess::NormalExit || exitCode()!=0) {
                QString message = "Octave script execution error \n"
                        + readAllStandardOutput() + "\n"
                        + readAllStandardError();
                throw std::runtime_error(message.toStdString());
            }
        }
        else
            throw std::runtime_error("Octave process cannot be started");
    }

    //Start the octave QProcess
    bool OctaveProcess::canBeStarted()
    {
        setArguments(QStringList() << "--version");
        if (QProcess::Running != state())
            start();
        if (waitForStarted()) {
            waitForFinished();
            return true;
        }
        return false;
    }

    QString OctaveProcess::version()
    {
        QString version;
        setArguments(QStringList() << "--version");
        start();
        if (waitForStarted()) {
            waitForFinished();
            version = QString(readAllStandardOutput()).split("\n").at(0);
        }
        else {
            throw std::runtime_error("Octave process cannot be started");
        }
        return version;
    }

    //Set the file where standard console output is printed
    //Located in the piper temporary file
    void OctaveProcess::setOutput()
    {
        //Define name of output file
        QString output = QString::fromStdString(tempDirectoryPath("consoleReturns", true)) + "/standardOctaveConsoleOutput.dat";
        setStandardOutputFile(output, QIODevice::ReadWrite);
    }
}
