#include "AnthropometryModule.h"

#include "hbm/Metadata.h"
#include "kriging/CtrlPtLoader.h"

#include <QtConcurrent/QtConcurrent>

#include <common/helper.h>
#include <common/Context.h>
#include <common/OctaveProcess.h>
#include <common/ChildScaling.h>
#include "common/XMLValidationProcess.h"

#include <vtkPointData.h>

#include <fstream>
#include <sstream>
using namespace std;

    namespace piper {

        AnthropometryModule::AnthropometryModule()
            : m_testOctaveComputeResult(0)
            , previewDone(false)
            , myBodySectionpersonalizer(Context::instance().project().bodysectionpersonalizer())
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

        void AnthropometryModule::getNumberOfSubject()
        {
            int total = 0;
            QStringList result;
            QFile octaveConsoleOutput(QString::fromStdString(tempDirectoryPath() + "/consoleReturns/standardOctaveConsoleOutput.dat"));
            bool firstGroup= true;

            if (octaveConsoleOutput.open(QIODevice::ReadOnly))
            {
                QTextStream in(&octaveConsoleOutput);
                while (!in.atEnd())
                {
                    QString line = in.readLine();
                    if (line.contains("size of bins before upsampling"))
                    {
                        result = line.split(":");
                        if (firstGroup == true)
                        {
                            QStringList tempSum = result.at(2).split("  ");
                            for (int e = 0; e < tempSum.length(); e++)
                                if (tempSum.at(e).toInt() > 0)
                                    total += tempSum.at(e).toInt();
                            firstGroup = false;
                        }
                        else
                        {
                            QStringList tempResult = result.at(2).split("  ");
                            double subTotal = (*std::min_element(tempResult.begin(), tempResult.end())).toDouble();
                            total += subTotal;
                        }
                    }
                    if (line.contains("The population bins are empty."))
                    {
                        total = 0;
                        break;
                    }
                }
                octaveConsoleOutput.close();
            }
            if (total > 0)
            {
                pInfo() << "Total number of subjects concerned: " << total;
            }else
                pInfo() << "Script execution failed, because population bins are empty. Please check the criterias.";
        }

        QString AnthropometryModule::getAbsoluteScriptPath()
        {
            QFileInfo folderPathFI2(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/script");
            return folderPathFI2.absoluteFilePath();
        }

        QString AnthropometryModule::getAbsoluteDatabasePath()
        {
            QFileInfo folderPathFI2(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/dataBase");
            return folderPathFI2.absoluteFilePath();
        }

        QString AnthropometryModule::getAbsoluteSamplePath()
        {
            QFileInfo folderPathFI2(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/result/sample");
            return folderPathFI2.absoluteFilePath();
        }

        QString AnthropometryModule::getAbsoluteRegressionPath()
        {
            QFileInfo folderPathFI2(QCoreApplication::applicationDirPath() + "/../share/octave/anthropoPerso/result/regression");
            return folderPathFI2.absoluteFilePath();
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
            myBodySectionpersonalizer.clear();
            myBodySectionpersonalizer.setModel(&Context::instance().project().model());
            myBodySectionpersonalizer.importBodySection(filename);
            std::vector<std::string> listing = myBodySectionpersonalizer.getListBodySection();
            myBodySectionpersonalizer.check();

            std::string msg;
            if (listing.size() > 0) {
                msg = listing[0];
                for (size_t n = 1; n < listing.size(); ++n)
                    msg = msg + " - " + listing[n];
            }
            else msg = " No body section defined.";
            pInfo() << INFO << "Body Sections : " << msg;

            //determine value of ANSUR dim
            std::vector<std::pair<std::string, BodyDimensionType>> listingdim = myBodySectionpersonalizer.getListBodySectionDimension();
            std::string msgdim;
            if (listingdim.size() > 0) {
                msgdim = listingdim[0].first;
                for (size_t n = 1; n < listingdim.size(); ++n)
                    msgdim = msgdim + " - " + listingdim[n].first;
            }
            else msgdim = " No body Dimension defined.";
            pInfo() << INFO << "Body Dimensions : " << msgdim;
            myBodySectionpersonalizer.setModel(&Context::instance().project().model()); // to init the personalizer
            myBodySectionpersonalizer.setOptionScaleSkeleton(true);
            myBodySectionpersonalizer.initTargets();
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
            if (Context::instance().hasModel() && myBodySectionpersonalizer.isDefined()) {
                myBodySectionpersonalizer.setModel(&Context::instance().project().model());
                myBodySectionpersonalizer.setOptionScaleSkeleton(true);
                myBodySectionpersonalizer.initTargets();
            }
            emit this->anthropoModelChanged();

        }

        void AnthropometryModule::generatePreview() {
            if (!Context::instance().hasModel())
                pCritical() << QStringLiteral("No model is present: can not generate preview.");
            else if (!myBodySectionpersonalizer.isDefined())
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
                std::vector<std::pair<std::string, BodyDimensionType>> const listdim = myBodySectionpersonalizer.getListBodySectionDimension();
                std::set<std::string> listbodydim, listtarget;
                for (auto const& cur : listdim)
                {
                    listbodydim.insert(cur.first);
                    myBodySectionpersonalizer.addTarget(cur.first, -1); // reset the loaded targets
                }
                for (hbm::AnthropometricBodySectiontarget const& bodysectiondimtarget : Context::instance().project().target().anthropometricBodySection) {
                    if (listbodydim.find(bodysectiondimtarget.name()) == listbodydim.end())
                        pInfo() << WARNING << "No body section dimension defined on HBM for the target " << bodysectiondimtarget.name();
                    else
                        myBodySectionpersonalizer.addTarget(bodysectiondimtarget.name(), bodysectiondimtarget.value());
                }
                myBodySectionpersonalizer.updateTargets();

                // load target height
                if (Context::instance().project().target().height.size() != 0) {
                    myBodySectionpersonalizer.setTargetHeight(Context::instance().project().target().height.begin()->value());
                    myBodySectionpersonalizer.setOptionScaleSkeleton(true);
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
                pInfo() << START << "Load anthropometricBodySection targets";
                loadTargets();
                //collect control points and configure kriring matrix system
                myBodySectionpersonalizer.initDeformation(Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET));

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
            //look for height target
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
            else if (!myBodySectionpersonalizer.isDefined())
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
            myBodySectionpersonalizer.applyDeformation(hbmref.fem().getNodes(), &hbm_nodes);

            pInfo() << DONE;
        }

        bool AnthropometryModule::isAnthropoModelDefined() const {
            return myBodySectionpersonalizer.isDefined();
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
            coord_target_inner.clear();
            coord_target_skin.clear();
            id_source_skin.clear();
            id_source_inner.clear();
            m_setname = "";
            previewDone = false;
            m_krigingdisplay.setPreviewValid(false);
            emit this->initialized();
            if (!previewDone)
                emit this->previewModelChanged();
        }

        double AnthroChildScaling::getModelAge() const {
            //if age metadata is defined, let us it to init target age value
            AnthropoMetadataAge age = Context::instance().project().model().metadata().anthropometry().age;
            if (age.isDefined())      
                return units::convert(age.value(), age.unit(), units::Age::month);
            if (Context::instance().hasModel())
                pWarning() << "No age is defined for current human body model.";
            return 0.0;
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
                HumanBodyModel& hbmodel = Context::instance().project().model();
                //check if age model is defined
                if (!hbmodel.metadata().anthropometry().age.isDefined())
                    pWarning() << "Age of the current human body model is not defined!";
                double source_age = hbmodel.metadata().anthropometry().age.value();

                // creta target age
                std::list<hbm::AgeTarget>& agetarget = Context::instance().project().target().age;
                hbm::AgeTarget ageTarget;
                if (agetarget.size() == 0) {
                    ageTarget.setUnit(units::Age::month);
                    ageTarget.setValue(m_targetage);
                    ageTarget.setName("AGE");
                    ageTarget.convertToUnit(hbmodel.metadata().ageUnit());
                    agetarget.push_back(ageTarget);
                }
                else {
                    agetarget.begin()->setName("AGE");
                    agetarget.begin()->setUnit(units::Age::month);
                    agetarget.begin()->setValue(m_targetage);
                    agetarget.begin()->convertToUnit(hbmodel.metadata().ageUnit());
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

                Metadata::InteractionControlPointCont & ctrlPtCont = hbmodel.metadata().interactionControlPoints();
                // for each source control point subset, write the source to file for the script
                int c_sIndex = 0; // index for traversin the coord_source array which is a concatenation of all subsets of control points
                for (auto &subset : ctrlPtCont[m_setname]) // do it in the order the subsets are stored in the container to be able to reproduce it when reading back the result
                {
                    std::string key;
                    IdKey idfe;
                    VId *id_source = &id_source_inner;
                    if (subset.second.getAssociation() == "skin")
                        id_source = &id_source_skin;
                    if (id_source->size() > 0) {
                        for (size_t n = 0; n < id_source->size(); n++, c_sIndex++)
                        {
                            hbmodel.fem().getInfoId<Node>((*id_source)[n], key, idfe); // get the FE id and write it
                            myfile << idfe.id << " " << coord_source[c_sIndex][0] << " " << coord_source[c_sIndex][1] << " " << coord_source[c_sIndex][2] << std::endl;
                        }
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

                try
                {
                    if (coord_target_skin.empty())
                    {
                        m_kriging.setControlPoints(coord_source, coord_target_inner, m_innerNugget);
                        m_kriging.compute();
                    }
                    else // setup skin kriging for the preview
                    {
                        vtkSmartPointer<vtkPolyData> skin = hbmodel.fem().getFEModelVTK()->getSkin(false, hbmodel.metadata().entities(), hbmodel.fem());
                        m_kriging.setControlPoints(hbmodel.fem(), id_source_skin, coord_target_skin, m_skinNugget, skin);
                        m_kriging.compute();
                    }
                }
                catch (std::exception e)
                {
                    pCritical() << ERRORMSG << "Kriging failed: " << e.what();
                    pInfo() << DONE;
                    return;
                }
                //m_krigingdisplay.updatePreview();
                pInfo() << SUCCESS << "Initializing Kriging System for preview.";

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
            auto scriptResults = myLoader.getData().begin();
            int i = 0;
            hbm::Coord tempCoord;
            coord_target_skin.clear();
            coord_target_inner.clear();
            // for each source control point subset, load the target created by the script 
            // this is all based on the assumption that the target is in the same order as the source was provided
            for (auto &subset : ctrlPtCont[m_setname])
            {
                VCoord *target = &coord_target_inner;
                if (subset.second.getAssociation() == "skin")
                {
                    if (isnan(subset.second.getGlobalWeight()))
                        m_skinNugget = Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET);
                    else
                        m_skinNugget = subset.second.getGlobalWeight();
                    target = &coord_target_skin;
                }
                else
                {
                    if (isnan(subset.second.getGlobalWeight()))
                        m_innerNugget = Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_DEF_NUGGET);
                    else
                        m_innerNugget = subset.second.getGlobalWeight();
                }
                for (size_t i = 0; i < subset.second.getNbControlPt(); i++) // read the amount of control points that was in the source
                {
                    for (int j = 0; j < 3; j++, scriptResults++)
                        tempCoord[j] = *scriptResults;

                    target->push_back(tempCoord);
                }
            }
            if (!coord_target_skin.empty()) // if the control points are in different subsets, set them as two distinctive targets
            {
                // define target
                std::list<hbm::ControlPoint>& ControlPointTarget = Context::instance().project().target().controlPoint;
                for (auto it = ControlPointTarget.begin(); it != ControlPointTarget.end();) {
                    if (it->name() == name + "_skin" || it->name() == name + "_inner") {
                        it = ControlPointTarget.erase(it);
                    }
                    else
                        it++;
                }
                ControlPoint addtargetSkin;
                addtargetSkin.setName(name + "_skin");
                addtargetSkin.setValue(coord_target_skin);
                addtargetSkin.setUnit(Context::instance().project().model().metadata().lengthUnit());
                ControlPointTarget.push_back(addtargetSkin);

                ControlPoint addtargetInner;
                addtargetInner.setName(name + "_inner");
                addtargetInner.setValue(coord_target_inner);
                addtargetInner.setUnit(Context::instance().project().model().metadata().lengthUnit());
                ControlPointTarget.push_back(addtargetInner);
                pInfo() << SUCCESS << "loaded target points: " << name << " with " << coord_target_skin.size() << " points on the skin and "
                    << coord_target_inner.size() << " other points.";
            }
            else
            {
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
                addtarget.setValue(coord_target_inner);
                addtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                ControlPointTarget.push_back(addtarget);
                pInfo() << SUCCESS << "loaded target points: " << name << " with " << coord_target_inner.size() << " points.";
            }

        }

        void AnthroChildScaling::setListControlpointset(QString const& setname) {
            if (m_setname != setname.toStdString() && setname.size() > 0) {
                previewDone = false;
                m_setname = setname.toStdString();
                id_source_skin.clear();
                id_source_inner.clear();
                coord_source.clear();
                coord_target_inner.clear();
                coord_target_skin.clear();
                piper::hbm::HumanBodyModel& hbm = Context::instance().project().model();
                InteractionControlPointSet ctrlPointSet = hbm.metadata().interactionControlPoints()[m_setname];
                for (auto &subset : ctrlPointSet)
                {
                    VId vid = subset.second.getGroupNodeId();
                    VId *id_source = &id_source_inner;
                    if (subset.second.getAssociation() == "skin")
                        id_source = &id_source_skin;
                    if (vid.size() > 0) {
                        for (auto const& id : vid) {
                            id_source->push_back(id);
                            coord_source.push_back(hbm.fem().getNode(id).get());
                        }
                    }
                    else { //the set of control points has been imported in kriging module
                        std::vector<Coord> pt = subset.second.getControlPt3dCont();
                        coord_source.insert(coord_source.begin(), pt.begin(), pt.end());
                        int count = 1;
                        for (auto const& coord : coord_source) {
                            id_source->push_back(count);
                            count++;
                        }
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
            // if there are no specific skin control points, the kriging system used for preview is the same - just run the deformation with the system that is already created
            // otherwise we do two step kriging - first by skin, then by the rest
            try
            {
                m_kriging.applyDeformation(hbmref.fem().getNodes(), &hbm_nodes);
            }
            catch (std::exception e)
            {
                pCritical() << ERRORMSG << "Kriging deformation failed: " << e.what();
                pInfo() << DONE;
                return;
            }
            if (!coord_target_skin.empty())
            {
                pInfo() << INFO << "Kriging by skin points done, building dense control points system using the skin and internal control points.";
                // now do dense skining using the skin points + the inner points
                // !!! the skin is not updated yet at this point - we use it just to get the node IDs and take the coordinates from hbm::FEModel
                // this is also not super efficient since FEModel does not have any O(1) method of getting point coordinates based on it's ID (only O(NlogN))
                // but it is probably still faster to get each skin node this way (NxNlogN) than rebuilding the whole skin mesh (which is like O(2N^2) + many memory allocation operations)
                vtkSmartPointer<vtkPolyData> skin = hbmref.fem().getFEModelVTK()->getSkin(false, hbmref.metadata().entities(), hbmref.fem());
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skin->GetPointData()->GetArray("nid"));
                // first insert the "inner" points
                VId concatCtrlPointsIDs;
                std::vector<Coord> concatCtrlPointCoords;
                std::vector<double> nuggets;
                concatCtrlPointsIDs.insert(concatCtrlPointsIDs.begin(), id_source_inner.begin(), id_source_inner.end());
                concatCtrlPointCoords.insert(concatCtrlPointCoords.begin(), coord_target_inner.begin(), coord_target_inner.end());
                for (int i = 0; i < concatCtrlPointsIDs.size(); i++)
                    nuggets.push_back(m_innerNugget); // put the specified inner points nugget for the inner points
                // now add the skin points
                for (vtkIdType i = 0; i < skin->GetNumberOfPoints(); i++)
                {
                    vtkIdType n = nid->GetValue(i);
                    concatCtrlPointsIDs.push_back(n);
                    std::shared_ptr<Node> curNode = hbm_nodes.getEntity(n); // hbm_nodes contains the results of the previous skin-based kriging - use that as target
                    concatCtrlPointCoords.push_back(curNode->get());
                    nuggets.push_back(m_skinNugget);
                }
                try
                {
                    m_kriging.setControlPoints(hbmref.fem(), concatCtrlPointsIDs, concatCtrlPointCoords, nuggets); // use euclidean kriging
                    m_kriging.compute();
                }
                catch (std::exception e)
                {
                    pCritical() << ERRORMSG << "Setting-up kriging failed: " << e.what();
                    pInfo() << DONE;
                    return;
                }
                pInfo() << INFO << "System built, applying dense control points.";
                try
                {
                    // now run the deformation again using the dense control points
                    m_kriging.applyDeformation(hbmref.fem().getNodes(), &hbm_nodes);
                }
                catch (std::exception e)
                {
                    pCritical() << ERRORMSG << "Kriging deformation failed: " << e.what();
                    pInfo() << DONE;
                    return;
                }
            }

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
