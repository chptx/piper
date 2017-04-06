#include "AnthropometryModule.h"

#include "hbm/Metadata.h"
#include "kriging/CtrlPtLoader.h"



#include <QStringList>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QList>
#include <QMap>

#include <common/helper.h>
#include <common/logging.h>
#include <common/Context.h>
#include <common/OctaveProcess.h>
#include <QtConcurrent/QtConcurrent>
#include  <common/ChildScaling.h>
#include "common/XMLValidationProcess.h"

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
            , previewDone(false)
            , m_anthropomodel(Context::instance().project().anthropoModel())
        {
            connect(&Context::instance(), &Context::targetChanged, this, &AnthropometryModule::updateTarget);
        }

        void AnthropometryModule::setOperationSignals(bool anthropoModelChanged, bool previewModelChanged, bool targetsUpdated, bool modelDeformed)
        {
            disconnect(&Context::instance(), &Context::operationFinished, 0, 0);
            if (anthropoModelChanged)
                connect(&Context::instance(), &Context::operationFinished, this, &AnthropometryModule::anthropoModelChanged);
            if (previewModelChanged)
                connect(&Context::instance(), &Context::operationFinished, this, &AnthropometryModule::previewModelChanged);
            if (targetsUpdated)
                connect(&Context::instance(), &Context::operationFinished, this, &AnthropometryModule::targetsUpdated);
            if (modelDeformed)
                connect(&Context::instance(), &Context::operationFinished, this, &AnthropometryModule::deformed);
        }

        QList<QVariant> AnthropometryModule::getDataBaseMemberList(QString dbName)
        {
            QFile file;
            //the output list
            QList<QVariant> list;
            QList<QVariant> SnyderlistG1;
            SnyderlistG1.append("Group 1");
            QList<QVariant> SnyderlistG2;
            SnyderlistG2.append("Group 2");
            QList<QVariant> SnyderlistG3;
            SnyderlistG3.append("Group 3");
            QList<QVariant> SnyderlistG4;
            SnyderlistG4.append("Group 4");
            QList<QVariant> SnyderlistG5;
            SnyderlistG5.append("Group 5");
            QList<QVariant> SnyderlistG6;
            SnyderlistG6.append("Group 6");
            bool snyderDb = false;
            QMap<int, QString> row;
            //The user selected ANSUR Database
            if (dbName == "ANSUR")
            {
                //Open the corresponding database file
                file.setFileName(piper::octaveScriptDirectoryPath() + "/anthropoPerso/dataBase/Dataset_Ansur_1989/Reference_ansur_withBMI.csv");
            }
            else if (dbName == "SNYDER")
            {
                file.setFileName(piper::octaveScriptDirectoryPath() + "/anthropoPerso/dataBase/Dataset_Snyder_1977/Reference_snyder_withBMI_withGroup.csv");
                snyderDb = true;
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
                    if (snyderDb == false)
                        list.append(firstOfLine);
                    else
                    {
                        QString groupNumber = QString::fromStdString(line.split(',').at(5).toStdString());
                        if (groupNumber == "1")
                            SnyderlistG1.append(firstOfLine);
                        if (groupNumber == "2")
                            SnyderlistG2.append(firstOfLine);
                        if (groupNumber == "3")
                            SnyderlistG3.append(firstOfLine);
                        if (groupNumber == "4")
                            SnyderlistG4.append(firstOfLine);
                        if (groupNumber == "5")
                            SnyderlistG5.append(firstOfLine);
                        if (groupNumber == "6")
                            SnyderlistG6.append(firstOfLine);
                    }
                }
            }
            if (snyderDb == true)
            {
                list = SnyderlistG1 +SnyderlistG2 + SnyderlistG3 + SnyderlistG4 + SnyderlistG5 + SnyderlistG6;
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
            setOperationSignals(false, false, false, false);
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
            AnthropometryModule::getNumberOfSubject();
        }
        
        void AnthropometryModule::generateTargetFileFromCsvFile()
        {
            QFileInfo inputFromUserCsv = QString::fromStdString(tempDirectoryPath() + "/anthropoPersoUserInput.csv");
            pInfo() << START << "Generating target file from " << inputFromUserCsv.absoluteFilePath().toStdString();
            if (inputFromUserCsv.exists())
            {
                OctaveProcess & op = Context::instance().octaveProcess();
                //connect(&op, &OctaveProcess::waitForFinish, this, &AnthropometryModule::getNumberOfSnyderSubject);
                op.setMatlabCompatibleMode(false);
                op.setScriptPath("/anthropoPerso/script/ToolsWP3/launchPersoAnthropoFromWP3.m");

                //Octave console output 
                op.setStandardOutputFile(QString::fromStdString(tempDirectoryPath("consoleReturns", true)) + "/standardOctaveConsoleOutput.dat");

                //First argument of the script: path to the csv input file, then: the path to the anthropometric scripts folder
                op.setScriptArguments(QStringList() << QString::fromStdString(tempDirectoryPath() + "/anthropoPersoUserInput.csv")/*"D:/mear/Desktop/exampleInputC.csv"*/ << piper::octaveScriptDirectoryPath() + "/anthropoPerso/script");
                //op.setScriptArguments(QStringList() << "D:/mear/Documents/ARCHIVHE/anthropoPersoUserInputSNYDER.csv" << piper::octaveScriptDirectoryPath() + "/AnthropoPerso/script");
                try {
                    if (!op.executeScript())
                        pInfo() << WARNING << "The Octave script took over " << (MAX_SCRIPT_RUNTIME / 60000.0) << " minutes and still has not finished. It is still running, but it might be faulty. If you know that such long runtime is normal, please wait for the output.";
                }
                catch (std::exception const& e) 
                {                                                                             
                    pCritical() << e.what();
                    return;
                }
                //disconnect(&op, &OctaveProcess::waitForFinish, this, &AnthropometryModule::getNumberOfSnyderSubject);
            }
            else{
                pWarning()  << "The input file was not found, no files generated!";
            }            
            pInfo() << DONE;
        }

        //Check if the result folder and his subfolders (/sample & /regression) exists in the anthropoPerso folder
        //If not it creates these folders
        void AnthropometryModule::checkIfResultFolderExists()
        {
            QString resultFolderPath = QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/result" ;
            QFileInfo folderPathFI(resultFolderPath);

            QString resultFolderAbsolutePath = folderPathFI.absoluteFilePath();
            QString sampleFolderPath = resultFolderAbsolutePath + "/sample";
            QString regressionFolderPath = resultFolderAbsolutePath + "/regression";

            if (QDir(resultFolderAbsolutePath).exists() == false)
                QDir().mkdir(resultFolderAbsolutePath);

            if (QDir(sampleFolderPath).exists() == false)
                QDir().mkdir(sampleFolderPath);

            if (QDir(regressionFolderPath).exists() == false)
                QDir().mkdir(regressionFolderPath);
        }

        QString AnthropometryModule::returnFolderPathFromFilePath(QString filePath)
        {
            QString result = "";
            QStringList tempList = filePath.split("/");
            for (int i = 0; i < tempList.size()-1; i++)
            {
                result.append(tempList.at(i));
                result.append("/");
            }
            return result;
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
                op.setScriptPath("/anthropoPerso/script/ToolsWP3/infoRegression.m");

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

        //This function goal is to go through an octave generated output text file in the temp folder, retrieve the desired informations and print them on screen.
        void AnthropometryModule::getNumberOfSubject()
        {
            //Parameters
            QString totalPop;
            QStringList result;
            QList<double> minResults;

            //Path to the output octave file
            QFile octaveConsoleOutput(QString::fromStdString(tempDirectoryPath() + "/consoleReturns/standardOctaveConsoleOutput.dat"));
            bool firstGroup= true;
            bool error = false;
            int minValueOfBins = 0;

            //If the octave file is accessible
            if (octaveConsoleOutput.open(QIODevice::ReadOnly))
            {
                QTextStream in(&octaveConsoleOutput);
                //Read it
                while (!in.atEnd())
                {
                    QString line = in.readLine();   //Line by line
                    if (line.contains("size of bins before upsampling"))
                    {
                        result = line.split(":").at(2).split(QRegExp("\\s+"), QString::SkipEmptyParts);    //Get bin sizes before upsampling
                        
                        if (firstGroup == true)
                        {                            
                            for (int e = 0; e < result.length(); e++)
                            {  
                                //Write them in totalPop
                                totalPop.append(result.at(e));
                                if (e < result.length() - 1)
                                    totalPop.append(", ");
                            }
                            firstGroup = false;
                        }
                        //For the other lines, get the minimal value of size before upsampling
                        else
                        {
                            for (int f = 0; f < result.length(); f++)
                            {
                                if (minValueOfBins >result.at(f).toInt() && minValueOfBins >0)
                                    minValueOfBins = result.at(f).toInt();
                                else if (minValueOfBins ==0)
                                    minValueOfBins = result.at(f).toInt();
                            }
                        }
                    }
                    if (line.contains("The population bins are empty."))
                        error = true;
                }
                //end of file
                octaveConsoleOutput.close();
            }
            //If no error was thrawn
            if (error == false)
            {
                //Get the minimal value of the minResults list
                if (totalPop>0)
                    pInfo() << "Initial number of subjects in each bin of the master regression: " << totalPop << "\n";
                if (minValueOfBins >0)
                    pInfo() << "The minimal subjects number of all bins from every slave regressions: " << minValueOfBins << "\n";
            }
            else
                pWarning() << "Script execution failed, because population bins are empty. Please check the criterias.";
        }

        QString AnthropometryModule::getAbsoluteScriptPath()
        {
            QFileInfo folderPathFI(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/script");
            return folderPathFI.absoluteFilePath();
        }

        QString AnthropometryModule::getAbsoluteDatabasePath()
        {
            QFileInfo folderPathFI(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/dataBase");
            return folderPathFI.absoluteFilePath();
        }

        //Function to remove the "file:///" from a qml file path string
        QString AnthropometryModule::getAbsolutePathFromFile(QString filePath)
        {   
            return filePath.remove(0, 8);
        }

        QString AnthropometryModule::returnBaseNameWithoutExtension(QString basenameWithExtension)
        {
            return basenameWithExtension.split(".", QString::SkipEmptyParts).at(0);
        }

        void AnthropometryModule::loadAnthropoModel(QUrl const& filename) {
            if (Context::instance().hasModel()) {
                setOperationSignals(true, true, true, false);
                void(*loadAnthropoModelWrapper)(piper::AnthropometryModule*, void (piper::AnthropometryModule::*)(std::string const&), std::string const&)
                    = &piper::wrapClassMethodCall < piper::AnthropometryModule, void (piper::AnthropometryModule::*)(std::string const&), std::string const& >;
                Context::instance().performAsynchronousOperation(std::bind(loadAnthropoModelWrapper, this, &piper::AnthropometryModule::doLoadAnthropoModel, filename.toLocalFile().toStdString()),
                    false, false, false, false, false);
            }
            else {
                pCritical() << QStringLiteral("No model is present: can not import a body section file.");
            }
        }

        void AnthropometryModule::doLoadAnthropoModel(std::string const& filename) {
            pInfo() << START << "Read Body Section file";
            validateXml(filename);
            m_anthropomodel.clear();
            m_anthropomodel.setModel(&Context::instance().project().model());
            m_anthropomodel.read(filename);
            std::set<std::string> const& listing = m_anthropomodel.listAnthropoBodySection();
            std::set<std::string> const& listingsegment = m_anthropomodel.listAnthropoBodySegment();
            m_anthropomodel.check();

            std::string msgseg;
            if (listing.size() > 0) {
                for (auto const& cur : listingsegment)
                    msgseg = msgseg + cur + " - ";
            }
            else msgseg = " No body section defined.";
            pInfo() << INFO << "Body Segments : " << msgseg;

            std::string msg;
            if (listing.size() > 0) {
                for (auto const& cur : listing)
                    msg = msg + cur + " - ";
            }
            else msg = " No body section defined.";
            pInfo() << INFO << "Body Sections : " << msg;

            //determine value of ANSUR dim
            std::set<std::string> const listingdim = m_anthropomodel.listAnthropoBodyDimension();
            std::string msgdim;
            if (listing.size() > 0) {
                for (auto const& cur : listing)
                    msgdim = msgdim + cur + " - ";
            }
            else msgdim = " No body Dimension defined.";
            pInfo() << INFO << "Body Dimensions : " << msgdim;
            Context::instance().project().anthropoModel().setOptionScaleSkeleton(anthropometricmodel::OptionScaleSkeleton::CONTROLPOINT_SET);
            previewDone = false;
            pInfo() << DONE;
        }

        void AnthropometryModule::validateXml(std::string const& file) {
            static XMLValidationProcess xmllint;
            xmllint.setInput(QString::fromStdString(file), QString::fromStdString("bodysection.dtd"));
            if (!xmllint.canBeStarted())
                throw std::runtime_error("File validity check cannot be started");
            else if (!xmllint.isValid())
                throw std::runtime_error(file + " is not valid\n"
                + xmllint.readAllStandardOutput().constData());
        }

        void AnthropometryModule::init() {
            doInit();
            //Context::instance().performAsynchronousOperation(std::bind(&AnthropometryModule::doInit, this), false, false, false, false, false);
        }

        void AnthropometryModule::doInit() {
            hbm_nodes.clear();
            previewDone = false;
            if (Context::instance().hasModel() && m_anthropomodel.isDefined()) {
                if (Context::instance().hasModel() && Context::instance().project().anthropoModel().isDefined()) {
                    Context::instance().project().anthropoModel().setModel(&Context::instance().project().model());
                    Context::instance().project().anthropoModel().setOptionScaleSkeleton(anthropometricmodel::OptionScaleSkeleton::CONTROLPOINT_SET);
                }
                emit this->anthropoModelChanged();
            }
        }

        void AnthropometryModule::generatePreview() {
            if (!Context::instance().hasModel())
                pCritical() << QStringLiteral("No model is present: can not generate preview.");
            else if (!Context::instance().project().anthropoModel().isDefined())
                pCritical() << QStringLiteral("No Anthropo model is defined: can not generate preview.");
            else {
                setOperationSignals(true, true, false, false);
                void(*generatePreviewWrapper)(piper::AnthropometryModule*, void (piper::AnthropometryModule::*)())
                    = &piper::wrapClassMethodCall < piper::AnthropometryModule, void (piper::AnthropometryModule::*)() >;
                Context::instance().performAsynchronousOperation(std::bind(generatePreviewWrapper, this, &piper::AnthropometryModule::doGeneratePreview),
                    false, false, false, false, false);
            }
        }

        void AnthropometryModule::updateTarget()
        {
            if (m_targetsLoaded) // if the targets were requested before, reload them, otherwise do nothing
            {
                m_targetsLoaded = false; // invalidate them
                loadTargets(); // then re-load them
            }
        }

        bool AnthropometryModule::isTargetLoaded()
        {
            return m_targetsLoaded;
        }

        void AnthropometryModule::loadTargets()
        {
            if (!m_targetsLoaded)
            {
                std::set<std::string> const listdim = m_anthropomodel.listAnthropoBodyDimension();
                std::set<std::string> listbodydim, listtarget;
                for (auto const& cur : listdim) {
                    listbodydim.insert(cur);
                    m_anthropomodel.addTarget(cur, -1); // reset the loaded targets
                }
                for (hbm::AnthropometricDimensionTarget const& bodysectiondimtarget : Context::instance().project().target().anthropometricDimension) {
                    if (listbodydim.find(bodysectiondimtarget.name()) == listbodydim.end())
                        pInfo() << WARNING << "No body section dimension defined on HBM for the target " << bodysectiondimtarget.name();
                    else
                        m_anthropomodel.addTarget(bodysectiondimtarget.name(), bodysectiondimtarget.value());
                }
                m_anthropomodel.updateTargets();

                // load target height
                if (Context::instance().project().target().height.size() != 0) {
                    m_anthropomodel.setTargetHeight(Context::instance().project().target().height.begin()->value());
                    //m_anthropomodel.setHeightcontrolPoints( m_setname);
                    m_anthropomodel.setOptionScaleSkeleton(anthropometricmodel::OptionScaleSkeleton::CONTROLPOINT_SET);
                    m_anthropomodel.updateTargets();
                }
                m_targetsLoaded = true;
                if (previewDone)
                {
                    previewDone = false;
                    generatePreview();
                }
                emit targetsUpdated();
            }
        }

        void AnthropometryModule::doGeneratePreview() {
            if (!previewDone) {
                pInfo() << START << "Load anthropometricDimension targets";
                loadTargets();
                //collect control points and configure kriring matrix system
                //m_anthropomodel.initDeformation(Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET));

                //apply kriging
                previewDone = true;
                pInfo() << DONE;
            }
        }

        void AnthropometryModule::setResultinHistory(QString const& historyName) {
            void(*setResultinHistoryWrapper)(piper::AnthropometryModule*, void (piper::AnthropometryModule::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::AnthropometryModule, void(piper::AnthropometryModule::*)(std::string const&), std::string const& >;

            setOperationSignals(false, false, false, false);

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::AnthropometryModule::doSetResultinHistory, historyName.toStdString()),
                false, true, false, false, false);
        }

        void AnthropometryModule::doSetResultinHistory(std::string const& historyName) {
            pInfo() << START << "Save model in history ";
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            Context::instance().addNewHistory(QString::fromStdString(historyName));
            // copy new nodes coordinates in the current model in history
            femodel.getNodes() = hbm_nodes;
            femodel.updateVTKRepresentation();
            // ugly workaround assuming that kirging is used only in scaling workflow!!!!! done for Beta version
            TargetList const& target = Context::instance().project().target();
            Metadata& metadata = Context::instance().project().model().metadata();
            //look for age target
            if (target.age.size() == 1) {
                if (metadata.anthropometry().age.isDefined())
                    metadata.anthropometry().age.convertToUnit(metadata.ageUnit());
                metadata.anthropometry().age.setValue(target.age.begin()->value());
            }
            //lokk for height target
            if (target.height.size() == 1) {
                if (metadata.anthropometry().height.isDefined())
                    metadata.anthropometry().height.convertToUnit(metadata.lengthUnit());
                metadata.anthropometry().height.setValue(target.height.begin()->value());
            }
            std::string curmodel = Context::instance().currentModel().toStdString();
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
        }

        void AnthropometryModule::krige() {
            if (!Context::instance().hasModel())
                pCritical() << QStringLiteral("No model is present: can not apply the scaling.");
            else if (!Context::instance().project().anthropoModel().isDefined())
                pCritical() << QStringLiteral("No Anthropo model is defined: can not apply the scaling.");
            else  {
                setOperationSignals(false, false, false, true);
                void(*krigeWrapper)(piper::AnthropometryModule*, void (piper::AnthropometryModule::*)())
                    = &piper::wrapClassMethodCall < piper::AnthropometryModule, void (piper::AnthropometryModule::*)() > ;
                Context::instance().performAsynchronousOperation(std::bind(krigeWrapper, this, &piper::AnthropometryModule::doKrige),
                    false, false, false, false, false);
            }
        }


        void AnthropometryModule::doKrige() {
            pInfo() << START << "Applying kriging to the model.";
            if (!previewDone)
                doGeneratePreview();
            HumanBodyModel& hbmref = Context::instance().project().model();
            hbm_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
            m_anthropomodel.applyDeformation(hbmref.fem().getNodes(), &hbm_nodes);

            pInfo() << DONE;
        }

        bool AnthropometryModule::isAnthropoModelDefined() const {
            return Context::instance().project().anthropoModel().isDefined();
        }

        AnthroChildScaling::AnthroChildScaling()
            : previewDone(false)
            , m_targetage(0.0),
            m_setname("")
        {   
           m_krigingdisplay.init(&m_kriging, &Context::instance().display());
           connect(&Context::instance(), &Context::modelChanged, this, &AnthroChildScaling::doInit);
        }

        AnthroChildScaling::~AnthroChildScaling()
        {
        }

        void AnthroChildScaling::init() {
            doInit();
            //void(*initWrapper)(piper::AnthroChildScaling*, void (piper::AnthroChildScaling::*)())
            //    = &piper::wrapClassMethodCall < piper::AnthroChildScaling, void (piper::AnthroChildScaling::*)() >;
            //Context::instance().performAsynchronousOperation(std::bind(initWrapper, this, &piper::AnthroChildScaling::doInit),
            //    false, false, false, false, false);
        }

        void AnthroChildScaling::doInit()
        {
            hbm_nodes.clear();
            m_kriging.clearSystemMatrix();
            coord_source.clear();
            coord_target.clear();
            id_source.clear();
            m_setname = "";
            previewDone = false;
            m_krigingdisplay.setPreviewValid(false);
            emit this->initialized();
            if (!previewDone)
                emit this->previewModelChanged();
        }

        double AnthroChildScaling::getModelAge() const {
            //if age metadata is defined, let us it to init target age value
            if (Context::instance().project().model().metadata().anthropometry().age.isDefined()) {
                double age = Context::instance().project().model().metadata().anthropometry().age.value();          
                age = units::convert(age, Context::instance().project().model().metadata().anthropometry().age.unit(), units::Age::month);
                return age;
            }
            else {
                if (Context::instance().hasModel())
                    pWarning() << "No age is defined for current human body model.";
                return 0.0;
            }
        }

        QStringList AnthroChildScaling::getListControlpointset() const {
            hbm::Metadata::InteractionControlPointCont & ctrlPtCont = Context::instance().project().model().metadata().interactionControlPoints();
            QStringList list;
            list.append("");
            if (ctrlPtCont.size() > 0) {
                for (auto const& cur : ctrlPtCont) {
                        list.append(QString::fromStdString(cur.first));
                }
            }
            return list;
        }

        void AnthroChildScaling::setTargetAge(double targetage)
        {
            if (targetage != m_targetage) // if the target actually did not change, do nothing
            {
                m_targetage = targetage;
                if (previewDone)
                {
                    previewDone = false;
                    generatePreview();
                }
            }
        }

        void AnthroChildScaling::generatePreview() {
            if (!previewDone && coord_source.size() > 0)
            {
                //check if age model is defined
                if (!Context::instance().project().model().metadata().anthropometry().age.isDefined())
                    pWarning() << "Age of the current human body model is not defined!";
                double source_age = Context::instance().project().model().metadata().anthropometry().age.value();

                // creta target age
                std::list<hbm::AgeTarget>& agetarget = Context::instance().project().target().age;
                hbm::AgeTarget ageTarget;
                if (agetarget.size() == 0) {
                    ageTarget.setUnit(units::Age::month);
                    ageTarget.setValue(m_targetage);
                    ageTarget.setName("AGE");
                    ageTarget.convertToUnit(Context::instance().project().model().metadata().ageUnit());
                    agetarget.push_back(ageTarget);
                }
                else {
                    agetarget.begin()->setName("AGE");
                    agetarget.begin()->setUnit(units::Age::month);
                    agetarget.begin()->setValue(m_targetage);
                    agetarget.begin()->convertToUnit(Context::instance().project().model().metadata().ageUnit());
                    ageTarget = *agetarget.begin();
                }

                // export target in temp directory
                QString targetfilepath = QString::fromStdString(piper::tempDirectoryPath() + "/pipertarget.ptt");
                QFileInfo infofile(targetfilepath);
                QFile file(targetfilepath);
                if (infofile.exists())
                    file.remove();
                Context::instance().project().target().write(targetfilepath.toStdString());

                //export current control point source (should be one defined on child for scaling and imported as txt file!!!!)
                QString controlpointfilepath = QString::fromStdString(piper::tempDirectoryPath() + "/controlpointsSource.txt");
                QFileInfo infofileCP(controlpointfilepath);
                QFile fileCP(controlpointfilepath);
                if (infofileCP.exists())
                    fileCP.remove();
                ofstream myfile;
                myfile.open(controlpointfilepath.toStdString());
                if (id_source.size() > 0) {
                    for (size_t n = 0; n < id_source.size(); n++) {
                        myfile << id_source[n] << " " << coord_source[n][0] << " " << coord_source[n][1] << " " << coord_source[n][2] << std::endl;
                    }
                }
                myfile.close();
                //path of the output file
                QString outputFilePath = QString::fromStdString(piper::tempDirectoryPath() + "/controlpointsTarget.txt");
                QFileInfo infofiletarget(outputFilePath);
                QFile filetarget(outputFilePath);
                if (infofiletarget.exists())
                    filetarget.remove();
                // lanuch octave scripth
                ChildScaling myChildScaling;

                // load result
                myChildScaling.compute(source_age, ageTarget.value(), targetfilepath, controlpointfilepath, outputFilePath);

                // read target in outputfile and make association
                if (!infofiletarget.exists()) {
                    pCritical() << "Target control point file is not created: can not be loaded!";
                    return;
                }
                pInfo() << START << "Generate Preview";

                doLoadTargetPoint(outputFilePath.toStdString(), m_setname);

                //
                m_kriging.clearSystemMatrix();
                m_kriging.setControlPoints(coord_source, coord_target,
                    Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET));
                m_kriging.compute();
                //m_krigingdisplay.updatePreview();
                pInfo() << SUCCESS << "Initialize Kriging System done.";

                //apply kriging
                previewDone = true;
                m_krigingdisplay.setPreviewValid(false);
                emit this->previewModelChanged();
                pInfo() << DONE;
            }
            //
        }

        void AnthroChildScaling::doLoadTargetPoint(std::string const& filename, std::string const& name) {
            if (Context::instance().project().model().empty()){
                pInfo() << INFO << "No Model - make sure that a model has been opened and that the \"Check\" module runs successfully.";
                pCritical() << QStringLiteral("while loading target points : no  model.");
                return;
            }
            //pInfo() << START << "Load target points (" << name << "): " << filename;

            kriging::CtrlPtLoader myLoader(filename);
            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont & ctrlPtCont = hbmref.metadata().interactionControlPoints();

            //store data in a ctrlptset
            auto it = myLoader.getData().begin();
            int i = 0;
            hbm::Coord tempCoord;
            coord_target.clear();
            while (it != myLoader.getData().end()){
                if (i == 0){
                    tempCoord[0] = *it;
                }
                else if (i == 1){
                    tempCoord[1] = *it;
                }
                else if (i >= 2){
                    tempCoord[2] = *it;
                    coord_target.push_back(tempCoord);
                }

                if (i >= 2)
                    i = 0;
                else
                    ++i;
                ++it;
            }
            // define target
            std::list<hbm::ControlPoint>& ControlPointTarget = Context::instance().project().target().controlPoint;
            for (auto it = ControlPointTarget.begin(); it != ControlPointTarget.end(); it++) {
                if (it->name() == name) {
                    ControlPointTarget.erase(it);
                    break;
                }
            }
            ControlPoint addtarget;
            addtarget.setName(name);
            addtarget.setValue(coord_target);
            addtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
            ControlPointTarget.push_back(addtarget);
            pInfo() << SUCCESS << "loaded target points: " << name << " with " << coord_target.size() << " points.";

        }

        void AnthroChildScaling::setListControlpointset(QString const& setname) {
            if (m_setname != setname.toStdString() && setname.size() >0) {
                previewDone = false;
                m_setname = setname.toStdString();
                id_source.clear();
                coord_source.clear();
                coord_target.clear();
                piper::hbm::HumanBodyModel& hbm = Context::instance().project().model();
                VId vid = hbm.metadata().interactionControlPoint(m_setname).getGroupNodeId();
                if (vid.size() > 0) {
                    for (auto const& id : vid) {
                        Coord const& coord = hbm.fem().getNode(id).get();
                        std::string key;
                        IdKey idfe;
                        hbm.fem().getInfoId<Node>(id, key, idfe);
                        id_source.push_back(idfe.id);
                        coord_source.push_back(hbm.fem().getNode(id).get());
                    }
                }
                else { //the set of control points has been imported in kriging module
                    coord_source = hbm.metadata().interactionControlPoint(m_setname).getControlPt3dCont();
                    int count = 1;
                    for (auto const& coord : coord_source) {
                        id_source.push_back(count);
                        count++;
                    }
                }
                m_krigingdisplay.reset();
                emit this->previewModelChanged();
            }
        }


        void AnthroChildScaling::krige() {
            void(*krigeWrapper)(piper::AnthroChildScaling*, void (piper::AnthroChildScaling::*)())
                = &piper::wrapClassMethodCall < piper::AnthroChildScaling, void (piper::AnthroChildScaling::*)() >;
            Context::instance().performAsynchronousOperation(std::bind(krigeWrapper, this, &piper::AnthroChildScaling::doKrige),
                false, false, false, false, false);
        }


        void AnthroChildScaling::doKrige() {
            pInfo() << START << "Applying kriging to the model.";
            HumanBodyModel& hbmref = Context::instance().project().model();
            hbm_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
            m_kriging.applyDeformation(hbmref.fem().getNodes(), &hbm_nodes);

            pInfo() << DONE;
            emit this->deformed();
        }

        void AnthroChildScaling::setResultinHistory(QString const& historyName) {
            void(*setResultinHistoryWrapper)(piper::AnthroChildScaling*, void (piper::AnthroChildScaling::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::AnthroChildScaling, void(piper::AnthroChildScaling::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::AnthroChildScaling::doSetResultinHistory, historyName.toStdString()),
                false, true, false, false, false);
        }

        void AnthroChildScaling::doSetResultinHistory(std::string const& historyName) {
            pInfo() << START << "Save model in history ";
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            Context::instance().addNewHistory(QString::fromStdString(historyName));
            // copy new nodes coordinates in the current model in history
            femodel.getNodes() = hbm_nodes;
            femodel.updateVTKRepresentation();
            // ugly workaround assuming that kirging is used only in scaling workflow!!!!! done for Beta version
            TargetList const& target = Context::instance().project().target();
            Metadata& metadata = Context::instance().project().model().metadata();
            //look for age target
            if (target.age.size() == 1) {
                if (metadata.anthropometry().age.isDefined())
                    metadata.anthropometry().age.convertToUnit(metadata.ageUnit());
                    metadata.anthropometry().age.setValue(target.age.begin()->value());
            }
            std::string curmodel = Context::instance().currentModel().toStdString();
            // reload source control point positions
            std::string temp = m_setname;
            m_setname = ""; // to force the reload
            setListControlpointset(QString::fromStdString(temp));
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
        }

        void AnthroChildScaling::displayControlPointsSource(QString const& setname, bool const& visible, bool refreshDisplay) {
            m_krigingdisplay.displayControlPointsSource(setname.toStdString(), visible, refreshDisplay);
        }

        void AnthroChildScaling::displayControlPointsTarget(QString const& setname, bool const& visible, bool refreshDisplay) {
            m_krigingdisplay.displayControlPointsTarget(setname.toStdString(), visible, refreshDisplay);
        }
        
        void AnthroChildScaling::displayPreview(bool const& visible, bool refreshDisplay)
        {
            if (visible)
                generatePreview();
            if (previewDone)
                m_krigingdisplay.visiblePreview(visible, refreshDisplay);
        }
}
