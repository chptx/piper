#include "OctaveProcess.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>
#include <qfile.h>
#include <iostream>

#include "common/logging.h"
#include "common/helper.h"

namespace piper
{

    //Default constructor
    OctaveProcess::OctaveProcess()
    {
        setProcessChannelMode(QProcess::MergedChannels);

        //If piper have been regulary installed on a computer 
        if (getenv("OCTAVE_ROOT") == NULL)
        {
            //Go get Octave in the realese folder
            QFile octaveExe(QCoreApplication::applicationDirPath() + "/octave/bin" + validationProgram());
            if (octaveExe.exists())
            {
                //Link this version of octave with our QProcess
                setProgram(octaveExe.fileName());
            }
            else{
                pInfo() << WARNING << "We cannot execute the octave script, because Octave.exe is not accessible from the environment variable or the Realese folder";
            }
        }
        //Piper is under developpement, so go get Octave with help of environement variables
        else
        {
                setProgram("octave-cli");
            //begining of string = octave path from environment variable (OCTAVE_ROOT)
            pathOctave.append(getenv("OCTAVE_ROOT"));
            //The rest of the string is the executable name
            pathOctave.append(validationProgram());
            //Link this version of octave with our QProcess
            setProgram(pathOctave);
        }
    }

    //Set input file to execute
    bool OctaveProcess::setInput(QString inputScriptParams)
    {
        //This string will containt the command "cd path_of_script_to_execute";
        QString scriptPath = "cd ";
        //name of the script to execute + parameters if needed
        QString scriptFileCall;
        //An array containing inputScriptParams string, splitted by " "
        QStringList scriptParamsArray;

        //If the input string is not empty
        if (!inputScriptParams.isEmpty())
        {
            //Split input string in an array, delimited by spaces
            scriptParamsArray = inputScriptParams.split(" ");

            //Initiate a Qfile with full path of the input script (1st thing to give in inputScriptParams)
            QFile inputScript(scriptParamsArray.at(0));
            //Initiate QFileInfo from it
            QFileInfo fileInfoScript(inputScript);
           

            //If this file actualy exists, and his file extension is ".m"
            if (inputScript.exists() && fileInfoScript.suffix().toStdString() == "m")
            {

                //update scriptPath string with the path of the input script + ;
                scriptPath += fileInfoScript.absolutePath() + ";";

                //We recover the script name in a string to be able to call it
                scriptFileCall = fileInfoScript.baseName();

                //Inform the OctaveProcess the name and path of the input script file
                inputScriptFileNameAndPath = inputScript.fileName();

                //If the script is called with parameters, we need to recover them
                if (scriptParamsArray.size() > 1)
                {
                    //Write the oppening parenthesis
                    scriptFileCall += "(";
                    //For each parameters of the script
                    for (int y = 1; y < scriptParamsArray.size(); y++)
                    {
                        //Write the parameter
                        scriptFileCall += scriptParamsArray.at(y);// .toStdString();
                        //Write a coma between each parameters if needed
                        if (y < scriptParamsArray.size() - 1)
                        {
                            scriptFileCall += ",";
                        }
                    }
                    //Write the closing parenthesis
                    scriptFileCall += ")";
                }

                //Creation of the final string containing the command that will be executed by octave
                QStringList finalCommandString;

                finalCommandString << "--silent";     //We dont want octave to print stuff about copyrights and etc...     
                finalCommandString << "--interactive";
                finalCommandString << "--eval"; //execute folowing code
                finalCommandString << scriptPath; //Change working directory to the script directory
                finalCommandString << "--eval"; //execute folowing code
                finalCommandString << scriptFileCall; //Call the script with eventual parameters.

                //Set the OctaveProcess with the String we want him to execute
                setArguments(finalCommandString);
                return true;
            }
            else
            {
                pInfo() << WARNING << "The input string doesn't contain the path of a valid octave script file with a '.m' extension.";
                return false;
            }
        }
        else
        {
            pInfo() << WARNING << "The provided input string for the OctaveProcessAndScriptLaucher is empty!";
            return false;
        }
    }

  
    //Set the file where standard console output is printed
    //Located in the piper temporary file
    void OctaveProcess::setOutput()
    {
        //Define name of output file
        QString output = QString::fromStdString(piper::tempDirectoryPath() + "/standardOctaveConsoleOutput.xml");
        setStandardOutputFile(output, QIODevice::ReadWrite);
        //keep a track of the output file
        QFile *out = new QFile(output);
        outputFileGenerated = out;
    }

    //Start the octave QProcess
    bool OctaveProcess::canBeStarted()
    {
        if (QProcess::Running != state())
            start();
        return waitForStarted();
    }

    //Return true if the output file have been created
    bool OctaveProcess::isOutputFileCreated()
    {
        //Inform the user that the script file have been executed
        if (OctaveProcess::inputScriptFileNameAndPath != NULL)
        {
            pInfo() << INFO << "The script located in :" << OctaveProcess::inputScriptFileNameAndPath  << " has been executed";
        }
        
        //Inform the user that the output file have been generated  
        if (OctaveProcess::outputFileGenerated->exists()){
            pInfo() << INFO << "The output file of the octave script has been generated at: " + OctaveProcess::outputFileGenerated->fileName().toStdString();
            return true;
        }
        else
        {
            pInfo() << WARNING << "The output file of the octave script hasn't been generated";
            return false;
        }
        
    }
}
