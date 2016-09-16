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
            pInfo() << START << "testOctaveCompute";
            OctaveProcess & op = Context::instance().octaveProcess();
            op.setMatlabCompatibleMode(false);
            op.setScriptPath("test/test_octave_script_02.m");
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
                QFile file(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/dataBase/Reference_ansur_withBMI.csv");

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

        void AnthropometryModule::checkSelection(QList<QString> liste){

            std::cout << "list.size : " << liste.size() << std::endl;
            
            for (int i = 0; i < liste.length(); i++)
            {
                if (liste.at(i) != NULL)
                    std::cout << "n°"<< i << " item : " << liste.at(i).toStdString() << std::endl;
            }

            //std::cout << "DAns foncution: " << tailleListe.size() << std::endl;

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


            //3 1st lines of inputArray are paths, and we want to get rid of the "file:///" at the begining of these paths            
            QStringList firstLines;
            //For 3 first lines of userInputArray
            for (int i = 0; i <= 2; i++)
            {
                //split the line regarding commas
                firstLines = userInputArray.at(i).split(",");
                //Create a QUrl with the path (located after last comma on current line)
                QUrl url(firstLines.last());
                //Remove unwanted old path from custom list
                firstLines.removeLast();
                //Add the new wanted path in the place of the old one
                firstLines+=url.toLocalFile();
                //Replace the old current line with a line containing the new path 
                userInputArray[i] = firstLines.join(",");
            }

            ofstream myfile; ///../bin/share/octave/anthropoPerso/result/
            //QString motherScriptFileName = QString::fromStdString(piper::tempDirectoryPath() + "/motherScript.m");
            myfile.open(piper::tempDirectoryPath() + "/anthropoPersoUserInput.csv");
            //myfile.open("anthropoPersoUserInput.csv");

            //Go through the user input array
            for (int j = 0; j < userInputArray.size(); j++)
            {  
                myfile << userInputArray.at(j).toStdString() + '\n';
            }


             //   std::cout << "lastPart: " << firstLines.last().toStdString() << std::endl;
              //  firstLines.removeLast();
               // firstLines+=url.toLocalFile();
            
                //userInputArray.at(i).split(",").removeLast();
                //userInputArray.at(i).append(resultFolderPath.t)
                //QUrl urk().
               // QUrl * url = new QUrl();
               // url->fromLocalFile(userInputArray.at(0).split(",").last());
               // userInputArray.at(i).split(",").removeLast();
              //  for (int j = 0; j < firstLines.size(); j++)
              //  {
                // QString ko = firstLines.join(",");
                //const char* c = firstLines.join(",").toStdString().c_str();
                
                
                
                //userInputArray.at(i).append("kjzhadoazjlpkajdalzkjdn");
                
                // = firstLines.join(",");
                //firstLines.join(",");
                
                //std::cout << "path" << /*resultFolderPath.toStdString() firstLines.join(",").toStdString().at(j).toStdString() << std::endl;
               // }
                  
                
                //const QString poop = url.fromLocaltoLocalFile();
                //userInputArray.at(i).append(poop);
                
                    //QUrl pathUrl(userInputArray.at(0).split(",").last());
                    //userInputArray.at(i).append(firstLines.join(",").toStdString());


               // userInputArray.removeAt(i);
                //userInputArray.append(firstLines.join(","));
            //}
            
           
            //std::cout << "resultFolderPath " << /*resultFolderPath.toStdString()*/ url.toLocalFile().toStdString() << std::endl;
            //ist.last()
            
            for (int j = 0; j < userInputArray.size(); j++)
            {
                std::cout << "Bn°" << j << " itemARRAY : " << userInputArray.at(j).toStdString()<< std::endl;
            }
            
        }
 
    
}
