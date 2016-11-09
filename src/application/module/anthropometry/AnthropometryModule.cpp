#include "AnthropometryModule.h"

#include <QStringList>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QList>

#include <common/helper.h>
#include <common/logging.h>
#include <common/Context.h>
#include <common/OctaveProcess.h>
#include <QtConcurrent/QtConcurrent>

#include <iostream>
#include <string>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <sstream>
using namespace std;
    namespace piper {

        AnthropometryModule::AnthropometryModule()
            : m_testOctaveComputeResult(0)
        {}

        QList<QVariant> AnthropometryModule::getDataBaseMemberList(QString dbName)
        {
            QFile file;
            //the output list
            QList<QVariant> list;
            //The user selected ANSUR Database
            if (dbName == "ANSUR")
            {
                //Open the corresponding database file
                file.setFileName(piper::octaveScriptDirectoryPath() + "/anthropoPerso/dataBase/Dataset_Ansur_1989/Reference_ansur_withBMI.csv");
            }
            else if (dbName == "SNYDER")
            {
                file.setFileName(piper::octaveScriptDirectoryPath() + "/anthropoPerso/dataBase/Dataset_Snyder_1977/Reference_snyder_withBMI.csv");
            }
            if (!file.open(QIODevice::ReadOnly)) {
                pInfo() << file.errorString();
            }
            //Go through the database file
            while (!file.atEnd()) 
            {
                //Read the current line
                QByteArray line = file.readLine();

                QString firstOfLine = QString::fromStdString(line.split(',').first().toStdString());
                QString lastOfLine = QString::fromStdString(line.split(',').last().toStdString());

                if (lastOfLine.contains("Numeric"))
                {
                    list.append(firstOfLine);
                }
            }
            
            return list;
        }

        //Transforms a list of QVariants in a list of QStrings and get rid of the empty elements
        QList<QString> AnthropometryModule::getSelectedDataBaseMemberInAList(QList<QVariant> selectedElementsArray)
        {
            QList<QString> result;
            for (int j = 0; j < selectedElementsArray.size(); j++)
            {   
                if (selectedElementsArray[j].toString() != "")
                {
                    result.append(selectedElementsArray.at(j).toString());
                }
            }
            return result;
        }

        void AnthropometryModule::CreateTargets(QStringList userInputArray)
        {
            Context::instance().performAsynchronousOperation(std::bind(&AnthropometryModule::doCreateTargets, this, userInputArray), false, false, false, false, false);
        }

        //Read all data sent from qml user interface, and write it into a csv file as an input for anthropo personalization script
        void AnthropometryModule::doCreateTargets(QStringList userInputArray)
        {
            pInfo() << START << "Generating temporary CSV input file " << (piper::tempDirectoryPath() + "/anthropoPersoUserInput.csv") << " based on the specified input...";
            //nes of inputArray are paths, and we want to get rid of the "" at the begining of these paths    
            QStringList currentLine;
            //Stream declaration to write in a csv file
            ofstream myfile;
            //create the csv input file in the piper temp folder
            myfile.open(piper::tempDirectoryPath() + "/anthropoPersoUserInput.csv", ios::trunc);

            //Go through the array containing user input
            for (int j = 0; j < userInputArray.size(); j++)
            {  
                //split the line regarding commas
                currentLine = userInputArray.at(j).split(",");

                //If the last part of the current line contains a Path, we need to get rid of the "file:///" at the begining of the string paths
                if (currentLine.last().contains("file:/"))
                {
                    //Create a QUrl with the path (located after last comma on current line)
                    QUrl url(currentLine.last());
                    //Remove unwanted old path from custom list
                    currentLine.removeLast();
                    //Add the new wanted path in the place of the old one
                    currentLine += url.toLocalFile() + ",,,,,,,,,";
                    //Replace the entire old current line with a line containing the new path 
                    userInputArray[j] = currentLine.join(",");
                }
                //write current line into the csv input file
                myfile << userInputArray.at(j).toStdString() + '\n';

            }
            myfile.close();
            pInfo() << DONE;
            // input csv generated, now generate the targets
            generateTargetFileFromCsvFile();
        }
        
        void AnthropometryModule::generateTargetFileFromCsvFile()
        {
            QFileInfo inputFromUserCsv = QString::fromStdString(tempDirectoryPath() + "/anthropoPersoUserInput.csv");
            pInfo() << START << "Generating target file from " << inputFromUserCsv.absoluteFilePath().toStdString();
            if (inputFromUserCsv.exists())
            {
                OctaveProcess & op = Context::instance().octaveProcess();
                op.setMatlabCompatibleMode(false);
                op.setScriptPath("/AnthropoPerso/script/ToolsWP3/launchPersoAnthropoFromWP3.m");

                //Octave console output 
                op.setStandardOutputFile(QString::fromStdString(tempDirectoryPath("consoleReturns", true)) + "/standardOctaveConsoleOutput.dat", QIODevice::WriteOnly);

                //First argument of the script: path to the csv input file, then: the path to the anthropometric scripts folder
                op.setScriptArguments(QStringList() << QString::fromStdString(tempDirectoryPath() + "/anthropoPersoUserInput.csv")/*"D:/mear/Desktop/exampleInputC.csv"*/ << piper::octaveScriptDirectoryPath() + "/AnthropoPerso/script");
               // op.setScriptArguments(QStringList() << "D:/mear/Documents/ARCHIVHE/anthropoPersoUserInputSNYDER.csv" << piper::octaveScriptDirectoryPath() + "/AnthropoPerso/script");
                try {
                    if (!op.executeScript())
                        pInfo() << WARNING << "The Octave script took over " << (MAX_SCRIPT_RUNTIME / 60000.0) << " minutes and still has not finished. It is still running, but it might be faulty. If you know that such long runtime is normal, please wait for the output.";
                }
                catch (std::exception const& e) {
                                                                             
                    pCritical() << e.what();
                    return;
                }
            }
            else{
                pWarning()  << "The input file was not found, no files generated!";
            }            
            pInfo() << DONE;
        }

        //Check if the result folder and his subfolders (/sample & /regression) exists in the anthropoPerso folder
        //If not it creates these folders
        void AnthropometryModule::checkIfResultFolderExists(QString folderPath)
        {
            QFileInfo folderPathFI(folderPath);

            QString resultFolderPath = folderPathFI.absoluteFilePath();
            QString sampleFolderPath = resultFolderPath + "/sample";
            QString regressionFolderPath = resultFolderPath + "/regression";

            if (QDir(resultFolderPath).exists() == false)
                QDir().mkdir(resultFolderPath);

            if (QDir(sampleFolderPath).exists() == false)
                QDir().mkdir(sampleFolderPath);

            if (QDir(regressionFolderPath).exists() == false)
                QDir().mkdir(regressionFolderPath);
        }

        void AnthropometryModule::extractPredictorsFromRegressionFile(QUrl pathToRegressionFile)
        {
            pInfo() << START << "Extracting Predictors from regression file";
            QFileInfo inputRegressionFile(pathToRegressionFile.toLocalFile());

           // pInfo() << START << "Generating target file from " << inputFromUserCsv.absoluteFilePath().toStdString();
            if (inputRegressionFile.exists() && inputRegressionFile.isFile())
            {
                OctaveProcess & op = Context::instance().octaveProcess();
                op.setMatlabCompatibleMode(false);
                op.setScriptPath("/AnthropoPerso/script/ToolsWP3/infoRegression.m");

                //Octave console output 
                op.setStandardOutputFile(QString::fromStdString(tempDirectoryPath("consoleReturns", true)) + "/standardOctaveConsoleOutput.dat", QIODevice::WriteOnly);

                //First argument of the script: path to the regression file, then: the path to the output csvfile that will be created
                op.setScriptArguments(QStringList() << inputRegressionFile.absoluteFilePath() << QString::fromStdString(tempDirectoryPath() + "/extractedPredictors.csv"));
                try {
                    if (!op.executeScript())
                        pInfo() << WARNING << "The Octave script took over " << (MAX_SCRIPT_RUNTIME / 60000.0) << " minutes and still has not finished. It is still running, but it might be faulty. If you know that such long runtime is normal, please wait for the output.";
                }
                catch (std::exception const& e) {

                    pCritical() << e.what();
                    return;
                }
            }
            else{
                pWarning() << "The input regression file was not found!";
            }
            pInfo() << DONE;
        }


        QList<QVariant> AnthropometryModule::getPredictorListFromCSV()
        {
            QList<QVariant> result;
            //Open the corresponding database file
            QFile file(QString::fromStdString(tempDirectoryPath() + "/extractedPredictors.csv"));
            if (!file.open(QIODevice::ReadOnly)) 
            {
                pInfo() << file.errorString();
            }
            //the output list
            QList<QVariant> list;
            //Go through the database file
            while (!file.atEnd())
            {
                //Read the current line
                QByteArray line = file.readLine();
                result.append(QString::fromStdString(line.toStdString()).simplified());
            }
            return result;
        }

        QString AnthropometryModule::getAbsoluteRegressionPath()
        {
            QFileInfo folderPathFI2(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/result/regression");
            return folderPathFI2.absoluteFilePath();
        }

        QString AnthropometryModule::getAbsoluteSamplePath()
        {
            QFileInfo folderPathFI2(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/result/sample");
            return folderPathFI2.absoluteFilePath();
        }

}
