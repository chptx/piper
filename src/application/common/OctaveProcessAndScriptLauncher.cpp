#include "OctaveProcessAndScriptLauncher.h"
#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>
#include <iostream>
#include "common/logging.h"

namespace piper 
{
    //Initialise an Octave QProcess
    OctaveProcessAndScriptLauncher::OctaveProcessAndScriptLauncher()
    {
        setProcessChannelMode(QProcess::MergedChannels);
        
        //If piper have been regulary installed on a computer 
        if (getenv("OCTAVE_ROOT")== NULL)
        {
            //Go get Octave in the realese folder
            QFile octaveExe(QCoreApplication::applicationDirPath() + "/octave/bin" + validationProgram());
            if (octaveExe.exists())
            {
                //Link this version of octave with our QProcess
                setProgram(octaveExe.fileName());
            }
            else{
                pInfo() << WARNING << "We cannot execute the octave script, cause Octave.exe is not accessible from the environment variable or the Realese folder";
            }
        }
        //Piper is under developpement, so go get Octave with help of environement variables
        else
        {
            QString pathOctave;
            //begining of string = octave path from environment variable (OCTAVE_ROOT)
            pathOctave.append(getenv("OCTAVE_ROOT"));
            //The rest of the string is the executable name
            pathOctave.append(validationProgram());
            //Link this version of octave with our QProcess
            setProgram(pathOctave);
        }
    }

    //Set the input command to launch octave, + set the input script file
    void OctaveProcessAndScriptLauncher::setInput(QString const& inputScript)
    {
        QStringList args;
        args << "--silent";     //We dont want octave to print stuff about copyrights and etc...              
        args << "--interactive"; 
        args << inputScript;    //The path of our input file
        args << "file";
        setArguments(args);
    }
 
    //Set the outputFile
    void OctaveProcessAndScriptLauncher::setOutput(QString const& outputResultFile)
    {     
        setStandardOutputFile(outputResultFile, QIODevice::ReadWrite);
    }
    
    //Start the Octave QProcess
    bool OctaveProcessAndScriptLauncher::canBeStarted()
    {
        if (QProcess::Running != state())
            start();
        return waitForStarted();
    }

    //Make sure the QProcess is valid
    bool OctaveProcessAndScriptLauncher::isValid()
    {
        if (QProcess::Running != state())
            start();
        if (waitForStarted()) 
        {
            waitForFinished();
            return exitStatus()==QProcess::NormalExit && exitCode()==0;
        }
        else
            return false;
    }

}
