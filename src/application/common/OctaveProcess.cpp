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
    {
        setProcessChannelMode(QProcess::MergedChannels);

        //If piper have been regulary installed on a computer 
        if (QProcessEnvironment::systemEnvironment().contains("OCTAVE_ROOT")) {
            // If the user/dev specified an octave installation, use it
            setProgram(QProcessEnvironment::systemEnvironment().value("OCTAVE_ROOT") + "/bin/octave");
        }
        else {
            // Look for Octave in the application folder
            QString octavePath = QCoreApplication::applicationDirPath() + "/octave/bin/octave";
            if (QFileInfo(octavePath).exists())
                setProgram(octavePath);
            else
                // if not found try to use the system wide installed octave
                setProgram("octave");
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
	std::cout << "coucou:" << std::endl;
	std::cout << "path absolute1 :" << piper::octaveScriptDirectoryPath().toStdString() << std::endl;

    QFileInfo scriptFileInfo(piper::octaveScriptDirectoryPath() + "/" + m_scriptPath);
    setWorkingDirectory(scriptFileInfo.absolutePath());


	std::cout << "path absolute2 :" << scriptFileInfo.absolutePath().toStdString() << std::endl;


    QStringList args;
	args << "--silent" << "--interactive" ;
    if (m_matlabCompatibleMode)
		args << "--traditional" ;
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
	QString output = QString::fromStdString(piper::tempDirectoryPath() + "/result.txt");
	setStandardOutputFile(output, QIODevice::ReadWrite);
	//keep a track of the output file
	QFile *out = new QFile(output);
	outputFileGenerated = out;
}

bool OctaveProcess::isOutputFileCreated()
{
	////Inform the user that the script file have been executed
	//if (OctaveProcess::inputScriptFileNameAndPath != NULL)
	//{
	//	pInfo() << INFO << "The script located in :" << OctaveProcess::inputScriptFileNameAndPath << " has been executed";
	//}

	//Inform the user that the output file have been generated  
	if (OctaveProcess::outputFileGenerated->exists()){
		pInfo() << INFO << "The output file of the octave script has been generated at : " + OctaveProcess::outputFileGenerated->fileName().toStdString();
		return true;
	}
	else
	{
		pInfo() << WARNING << "The output file of the octave script hasn't be generated";
		return false;
	}

}


}
