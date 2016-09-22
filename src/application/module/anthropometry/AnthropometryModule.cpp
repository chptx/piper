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

        void AnthropometryModule::testOctaveCompute(QString a, QString b)
        {   
            QFileInfo inputFromUserCsv = QString::fromStdString(tempDirectoryPath() + "/anthropoPersoUserInput.csv");//tempDirectoryPath() + "/anthropoPersoUserInput.csv";
            if (inputFromUserCsv.exists())
            {
                //a = inputFromUserCsv.filePath();
            }
            //QFileInfo inputFromUserCsv(QString path(piper::tempDirectoryPath() + "/anthropoPersoUserInput.csv"));
            pInfo() << START << "testOctaveCompute";
            OctaveProcess & op = Context::instance().octaveProcess();
            op.setMatlabCompatibleMode(false);
            op.setScriptPath("/AnthropoPerso/script/test_octave_script_02.m");
            QString outputFilePath = QString::fromStdString(tempDirectoryPath("anthropometry", true)) + "/testOctaveCompute.dat";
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


        QList<QVariant> AnthropometryModule::getDataBaseMemberList(int index)
        {
            //The user selected ANSUR Database
            if (index == 0)
            {
                //Open the corresponding database file
                QFile file(piper::octaveScriptDirectoryPath() + "/anthropoPerso/dataBase/ANSUR/Reference_ansur_withBMI.csv");

                if (!file.open(QIODevice::ReadOnly)) {
                    pInfo() << file.errorString();
                }
                //the output list
                QList<QVariant> list;
                //Go through the database file
                while (!file.atEnd()) {
                    //Read the current line
                    QByteArray line = file.readLine();
                    //get content of the first column
                    list.append(line.split(',').first());
                }
                //delete first line (it's a label)
                list.removeAt(0);
                return list;
            }
        }

        QList<QString> AnthropometryModule::getSelectedDataBaseMemberInAList(QList<QVariant> selectedElementsArray)
        {
            QList<QString> result;
            for (int j = 0; j < selectedElementsArray.size(); j++)
            {   
                if (selectedElementsArray[j] != "")
                {
                    result.append(selectedElementsArray.at(j).toString());
                }
            }
            return result;
        }

        //Read all data sent from qml user interface, and write it into a csv file as an input for anthropo personalization script
        void AnthropometryModule::generateCsvInputFileFromUserInput(QStringList userInputArray)
        {
            //nes of inputArray are paths, and we want to get rid of the "" at the begining of these paths            
            QStringList currentLine;
            //Stream declaration to write in a csv file
            ofstream myfile;
            //create the csv input file in the piper temp folder
            myfile.open(piper::tempDirectoryPath() + "/anthropoPersoUserInput.csv");

            //Go through the array containing user input
            for (int j = 0; j < userInputArray.size(); j++)
            {  
                //split the line regarding commas
                currentLine = userInputArray.at(j).split(",");

                //If the last part of the current line contains a Path, we need to get rid of the "file:///" at the begining of the string paths
                if (currentLine.last().contains("file:///"))
                {
                    //Create a QUrl with the path (located after last comma on current line)
                    QUrl url(currentLine.last());
                    //Remove unwanted old path from custom list
                    currentLine.removeLast();
                    //Add the new wanted path in the place of the old one
                    currentLine += url.toLocalFile();
                    //Replace the entire old current line with a line containing the new path 
                    userInputArray[j] = currentLine.join(",");
                }
                //write current line into the csv input file
                myfile << userInputArray.at(j).toStdString() + '\n';

            }
            myfile.close();
            int j = 65;
            int b = 65;
            testOctaveCompute((QString)j, (QString)b);
        }
 
    
}
