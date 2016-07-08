#include "OctaveProcessAndScriptLauncher.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>
#include <qfile.h>
#include <iostream>

#include "common/logging.h"
#include "common/helper.h"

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
        setArguments(args);
    }
 

    //Set the outputFile (will contain results of the script execution + console output from octave)
    void OctaveProcessAndScriptLauncher::setOutput(QString const& outputResultFile)
    {     
        setStandardOutputFile(outputResultFile, QIODevice::ReadWrite);
        //keep a track of the output file
        QFile *out = new QFile(outputResultFile);
        outputFileGenerated = out;
    }
    

    //Start the Octave QProcess
    bool OctaveProcessAndScriptLauncher::canBeStarted()
    {
        if(!argArray.isEmpty())
        {
            if (QProcess::Running != state())
                start();
            return waitForStarted();
        }
        else
        {
            pInfo() << ERRORMSG << "There is no valid script to given in parameters, Octave QProcess won't start !";
        }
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


    //Adding a new list of parameters to the QProcess (filename of script to exe in 1st position, followed by possible params)
    //Check if the script file(s) exists, and ignore it if it doesn't exists
    void OctaveProcessAndScriptLauncher::setArgsArray(QList<QVariant> inputParams)
    {
        //make a QFile out of the script name (1st element of inputParams)
        QFile inputScript(inputParams.at(0).toString());   

        //If this file exists
        if (inputScript.exists())
        {
            QFileInfo inputScriptFileInfo(inputScript.fileName());

            //We need "m" file extension for it to be a valid octave script
            if (inputScriptFileInfo.suffix().toStdString() == "m" )
            {

                argArray.append(inputParams);
            }
            else
            {
                pInfo() << WARNING << "The script :" << inputParams.at(0).toString() << " need a .m extension to be executed";
            }
        }
        else
        {
            pInfo() << WARNING << "The script :" << inputParams.at(0).toString() << " wasn't found, so couldn't be executed";
        }
    }


    //Generate a "mother script" script that call all the scripts defined in argArray with their parameters
    //Return the name and the path of the mother script
    QString OctaveProcessAndScriptLauncher::generateMotherScript()
    {

        //this string will contain the name of the script we want to execute + the arguments if defined
        QString args;

        //Define the path to the motherScript (in temporary folder)
        QString motherScriptFileName = QString::fromStdString(piper::tempDirectoryPath() + "/motherScript.m");
        //Define a file out of this Path
        QFile file(motherScriptFileName);

        //If the argument array is empty, means no valid script to execute
        if (!argArray.isEmpty())
        {
            //Open the mother Script file
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) 
            {
                //Define a stream to write in the motherScript
                QTextStream stream(&file);

                //For each QList in argArray (for each scripts we want to execute)
                for (int x = 0; x < OctaveProcessAndScriptLauncher::argArray.size(); x++)
                {
                    //For each elements in this QList (1st element = filename; then followed by parameters if defined)
                    for (int y = 0; y < OctaveProcessAndScriptLauncher::argArray.at(x).size(); y++)
                    {
                        //For the first element we need to retrieve the path of the script we want to execute
                        if (y == 0)
                        {
                            //put full path of the script we want to execute in a string
                            QString scriptNameTemp = OctaveProcessAndScriptLauncher::argArray.at(x).at(y).toString();

                            //Define a file out of this Path
                            QFile scriptFileTemp(scriptNameTemp);

                            //Generate a fileInfo out of this file
                            QFileInfo fileInfoTemp(scriptNameTemp);

                            //For each script we need first to write "addpath(['path to the dir of the script']);"
                            stream << "addpath(['" + fileInfoTemp.absolutePath() + "']);\n"; 

                            //Then we need to write the name of the file to execute
                            //plus parameters if defined, example: multiply(3,5);
                            if (OctaveProcessAndScriptLauncher::argArray.at(x).size() == 1)
                            {
                                args += fileInfoTemp.baseName() + ";\n"; //if its the only element of this QList, just wrtite script name and skip line
                            }
                            else
                            {
                                args += fileInfoTemp.baseName(); //if its not the only element of this QList, just wrtite script name, because params will follow
                            }
                        }
                        else
                        {
                            //Before wrting the first parameter we want to open the parenthesis for the params who will follow
                            if (y == 1)
                            {
                                args += "(";
                            }

                            //Write the parameter
                            args += OctaveProcessAndScriptLauncher::argArray.at(x).at(y).toString();// .toStdString();

                            //Write a coma between each parameters
                            if (y>=1 && y<OctaveProcessAndScriptLauncher::argArray.at(x).size() - 1)
                            {
                                args += ",";
                            }

                            //If its the last element of the QList, we want to write the closing parenthesis
                            if (y == OctaveProcessAndScriptLauncher::argArray.at(x).size() - 1)
                            {
                                args += ");\n";
                            }
                        }
                        //Write the string of the script name + enventual params
                        stream << args;
                        //Clear the string
                        args.clear();
                    }
                }
                file.close();
            }
        }    
        else
        {
            pInfo() << WARNING << "The parameters passed to the OctaveProcessAndScriptLauncher object, are empty, or not recognized as a valid .m octave/matlab script";
        }
        return motherScriptFileName;    //Return the name of the generated motherscript
    }


    //Check if the output file has been realy created
    bool OctaveProcessAndScriptLauncher::isOutputFileCreated()
    {
        if (outputFileGenerated->exists() && !argArray.isEmpty())
        {
            //Inform the user that the valid scripts have been executed
            for (int x = 0; x < argArray.size(); x++)
            {
                pInfo() << INFO << "The script located in :" << (QString)argArray.at(x).at(0).toString() /*->value()*/ << " has been executed";
            }
            //Inform the user that the output file have been generated
            pInfo() << INFO << "The output file of the octave script has been generated at : " + OctaveProcessAndScriptLauncher::outputFileGenerated->fileName().toStdString();
            return true;
        }
        else
        {
            pInfo() << ERRORMSG << "The output file of the octave script couldn't be generated";
            return false;
        }
    }
}
