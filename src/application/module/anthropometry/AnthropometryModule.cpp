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
                QFile file("D:/mear/piper/src/application/module/anthropometry/database/Reference_ansur_withBMI.csv");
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
            //std::cout << "taille ARRAY" << selectedElementsArray.size() << std::endl;
            for (int j = 0; j < selectedElementsArray.size(); j++)
            {   
                //std::cout << "n°" << j << " itemARRAY : " << selectedElementsArray.at(j).toString().toStdString() << std::endl;
                if (selectedElementsArray[j] != "")
                {
                    result.append(selectedElementsArray.at(j).toString());
                }
            }
            return result;
        }

        void AnthropometryModule::generateCsvInputFileFromUserInput(QList<QVariant> userInputArray)
        {
            for (int j = 0; j < userInputArray.size(); j++)
            {
                std::cout << "n°" << j << " itemARRAY : " << userInputArray.at(j).toString().toStdString() << std::endl;
            }
        }

    
}
