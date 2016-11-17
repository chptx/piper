#include "AnthropometryModule.h"

#include "hbm/Metadata.h"
#include "kriging/CtrlPtLoader.h"

#include <vtkIntArray.h>
#include <vtkPointData.h>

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
        {}

        QList<QVariant> AnthropometryModule::getDataBaseMemberList(QString dbName)
        {
            //the output list
            QList<QVariant> list;
            //The user selected ANSUR Database
            if (dbName == "ANSUR")
            {
                //Open the corresponding database file
                QFile file(piper::octaveScriptDirectoryPath() + "/anthropoPerso/dataBase/Dataset_Ansur_1989/Reference_ansur_withBMI.csv");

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
                op.setScriptPath("/anthropoPerso/script/ToolsWP3/launchPersoAnthropoFromWP3.m");

                //Octave console output 
                op.setStandardOutputFile(QString::fromStdString(tempDirectoryPath("consoleReturns", true)) + "/standardOctaveConsoleOutput.dat");

                //First argument of the script: path to the csv input file, then: the path to the anthropometric scripts folder
                op.setScriptArguments(QStringList() << QString::fromStdString(tempDirectoryPath() + "/anthropoPersoUserInput.csv")/*"D:/mear/Desktop/exampleInputC.csv"*/ << piper::octaveScriptDirectoryPath() + "/anthropoPerso/script");
                try {
                    if (!op.executeScript())
                        pInfo() << WARNING << "The Octave script took over " << (MAX_SCRIPT_RUNTIME / 60000.0) << " minutes and still has not finished. It is still running, but it might be faulty. If you know that such long runtime is normal, please wait for the output.";
                }
                catch (std::exception const& e) 
                {                                                                             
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
            Context::instance().project().bodysectionpersonalizer().clear();
            Context::instance().project().bodysectionpersonalizer().setModel(&Context::instance().project().model());
            Context::instance().project().bodysectionpersonalizer().importBodySection(filename);
            std::vector<std::string> listing = Context::instance().project().bodysectionpersonalizer().getListBodySection();
            Context::instance().project().bodysectionpersonalizer().check();

            std::string msg;
            if (listing.size() > 0) {
                msg = listing[0];
                for (size_t n = 1; n < listing.size(); ++n)
                    msg = msg + " - " + listing[n];
            }
            else msg = " No body section defined.";
            pInfo() << INFO << "Body Sections : " << msg;

            //determine value of ANSUR dim
            std::vector<std::pair<std::string, BodyDimensionType>> listingdim = Context::instance().project().bodysectionpersonalizer().getListBodySectionDimension();
            std::string msgdim;
            if (listingdim.size() > 0) {
                msgdim = listingdim[0].first;
                for (size_t n = 1; n < listingdim.size(); ++n)
                    msgdim = msgdim + " - " + listingdim[n].first;
            }
            else msgdim = " No body Dimension defined.";
            pInfo() << INFO << "Body Dimensions : " << msgdim;
            Context::instance().project().bodysectionpersonalizer().setOptionScaleSkeleton(true);
            Context::instance().project().bodysectionpersonalizer().initTargets();
            emit this->anthropoModelChanged();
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
            m_kriging.clearSystemMatrix();
            coord_source.clear();
            coord_target.clear();
            preview_source.clear();
            preview_target.clear();
            hbm_nodes.clear();
            previewDone = false;
            m_setname = "";
            m_preview.clear();
            if (Context::instance().hasModel() && Context::instance().project().bodysectionpersonalizer().isDefined()) {
                Context::instance().project().bodysectionpersonalizer().setModel(&Context::instance().project().model());
                Context::instance().project().bodysectionpersonalizer().setOptionScaleSkeleton(true);
                Context::instance().project().bodysectionpersonalizer().initTargets();
            }
            emit this->anthropoModelChanged();

        }

        void AnthropometryModule::generatePreview() {
            if (!Context::instance().hasModel())
                pCritical() << QStringLiteral("No model is present: can not generate preview.");
            else if (!Context::instance().project().bodysectionpersonalizer().isDefined())
                pCritical() << QStringLiteral("No Anthropo model is defined: can not generate preview.");
            else {
                void(*generatePreviewWrapper)(piper::AnthropometryModule*, void (piper::AnthropometryModule::*)())
                    = &piper::wrapClassMethodCall < piper::AnthropometryModule, void (piper::AnthropometryModule::*)() >;
                Context::instance().performAsynchronousOperation(std::bind(generatePreviewWrapper, this, &piper::AnthropometryModule::doGeneratePreview),
                    false, false, false, false, false);
            }

        }

        void AnthropometryModule::doGeneratePreview() {
            if (!previewDone) {
                //Context::instance().project().bodysectionpersonalizer().setModel(&Context::instance().project().model());
                BodySectionPersonalizer& myBodySectionpersonalizer = Context::instance().project().bodysectionpersonalizer();
                pInfo() << START << "Load anthropometricBodySection targets";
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
                    myBodySectionpersonalizer.setHeightcontrolPoints( m_setname);
                    myBodySectionpersonalizer.setOptionScaleSkeleton(true);
                }

                //collecte coontrol points and configure kriring matrix systeù
                coord_source.clear();
                coord_target.clear();
                myBodySectionpersonalizer.computeControlPoints();
                myBodySectionpersonalizer.getControlPoints(coord_source, coord_target);

                m_kriging.clearSystemMatrix();
                m_kriging.setControlPoints(coord_source, coord_target);

                m_kriging.compute();
                //apply kriging
                preview_target = Nodes(preview_source);
                updatePreview();
                previewDone = true;
                pInfo() << DONE;
                emit this->anthropoModelChanged();
            }
        }

        void AnthropometryModule::initPreview() {
            m_preview.clear();
            //look for entity skin(s)
            std::vector<std::string> listskins;
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
            if (entities.size() > 0) {
                for (auto const& cur : entities) {
                    if (cur.first.substr(0, 4) == "Skin")
                        listskins.push_back(cur.first);
                }
            }
            if (listskins.size() == 0) {
                pCritical() << "No skins entities are defined in the current model: it is not possible to generate the preview of the deformation.";
                return;
            }

            // get nodes ids
            VId skinnodeids;
            for (auto const& cur : listskins) {
                VId curskinnodeids;
                Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem(), curskinnodeids);
                skinnodeids.insert(skinnodeids.end(), curskinnodeids.begin(), curskinnodeids.end());
            }
            //get unique node ids
            SId s(skinnodeids.begin(), skinnodeids.end());
            skinnodeids.assign(s.begin(), s.end());
            // get copy of nodes that define entities skin(s)
            for (auto const& cur : skinnodeids) {
                NodePtr nd(new Node(*Context::instance().project().model().fem().get<Node>(cur)));
                preview_source.setEntity(NodePtr(nd));
            }
            preview_target = Nodes(preview_source);

            // extract VTK mesh entities to display them
            for (auto const& cur : listskins) {
                vtkSmartPointer<vtkPolyData> curentity = vtkSmartPointer<vtkPolyData>::New();
                curentity->DeepCopy(Context::instance().project().model().fem().getFEModelVTK()->getEntity2DElements(cur));
                if (curentity == nullptr)
                    pWarning() << "Missing mesh display for entity: " << cur << ".";
                m_preview[cur] = curentity;
                // add preview models as non persistent actors
                std::string name("preview_" + cur);
                Context::instance().display().AddVtkPointSet(curentity, name, false, DISPLAY_MODE::ALL, false, true);
                Context::instance().display().SetActorVisible(name, false);
                // change color and opacity
                Context::instance().display().SetObjectColor(name, 1, 0, 0, 0.5);

            }

        }

        void AnthropometryModule::updatePreview() {
            if (Context::instance().hasModel() && m_preview.size() == 0) {
                initPreview();
            }
            m_kriging.applyDeformation(preview_source, &preview_target);
            for (auto & cur : m_preview) {
                vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(cur.second->GetPointData()->GetArray("nid"));
                bool isMeshDefIndex = Context::instance().project().model().fem().getMeshDefType() == MeshDefType::INDEX;
                for (int i = 0; i < nid->GetNumberOfTuples(); i++) // for each node in the vtk representation
                {
                    int feNodeId = isMeshDefIndex ? i : nid->GetValue(i);
                    if (preview_target.getEntity(feNodeId) != nullptr) {
                        cur.second->GetPoints()->SetPoint(i, preview_target.getEntity(feNodeId)->getCoordX(), preview_target.getEntity(feNodeId)->getCoordY(), preview_target.getEntity(feNodeId)->getCoordZ());
                    }
                }
                // add preview models as non persistent actors
                Context::instance().display().SetActorVisible("preview_" + cur.first, true);
            }
            Context::instance().display().Refresh();
        }

        void AnthropometryModule::setResultinHistory(QString const& historyName) {
            void(*setResultinHistoryWrapper)(piper::AnthropometryModule*, void (piper::AnthropometryModule::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::AnthropometryModule, void(piper::AnthropometryModule::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::AnthropometryModule::doSetResultinHistory, historyName.toStdString()),
                false, true, false, false, false);
        }

        void AnthropometryModule::doSetResultinHistory(std::string const& historyName) {
            pInfo() << START << "Save model in history ";
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            Context::instance().addNewHistory(QString::fromStdString(historyName));
            Context::instance().display().RemoveNonpersistentActors();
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
            else if (!Context::instance().project().bodysectionpersonalizer().isDefined())
                pCritical() << QStringLiteral("No Anthropo model is defined: can not apply the scaling.");
            else  {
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
            m_kriging.applyDeformation(hbmref.fem().getNodes(), &hbm_nodes);

            pInfo() << DONE;
            emit this->deformed();
        }

        bool AnthropometryModule::isAnthropoModelDefined() const {
            return Context::instance().project().bodysectionpersonalizer().isDefined();
        }

        QStringList AnthropometryModule::getListControlpointset() const {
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

        void AnthropometryModule::setListControlpointset(QString const& setname) {
            if (m_setname != setname.toStdString()) {
                previewDone = false;
                m_setname = setname.toStdString();
                Context::instance().project().bodysectionpersonalizer().setHeightcontrolPoints(setname.toStdString());
                coord_source.clear();
                coord_target.clear();
            }
        }

        AnthroChildScaling::AnthroChildScaling()
            : previewDone(false)
            , m_targetage(0.0)
        {
            doInit();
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

        void AnthroChildScaling::generatePreview(double const& targetage) {
            // check if control points is ok
            if (coord_source.size() == 0) {
                pWarning() << "No set onf control points is selected!";
                return;
            }
            //check if age model is defined
            if (!Context::instance().project().model().metadata().anthropometry().age.isDefined())
                pWarning() << "Age of the current human body model is not defined!";
            double source_age = Context::instance().project().model().metadata().anthropometry().age.value();
            
            if (m_targetage != targetage) {
                m_targetage = targetage;
                previewDone = false;
            }

            if (!previewDone) {
                // creta target age
                std::list<hbm::AgeTarget>& agetarget = Context::instance().project().target().age;
                hbm::AgeTarget ageTarget;
                if (agetarget.size() == 0) {
                    ageTarget.setUnit(units::Age::month);
                    ageTarget.setValue(targetage);
                    ageTarget.setName("AGE");
                    ageTarget.convertToUnit(Context::instance().project().model().metadata().ageUnit());
                    agetarget.push_back(ageTarget);
                }
                else {
                    agetarget.begin()->setName("AGE");
                    agetarget.begin()->setUnit(units::Age::month);
                    agetarget.begin()->setValue(targetage);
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
                myChildScaling.compute(source_age, targetfilepath, controlpointfilepath, outputFilePath);

                // read target in outputfile and make association
                if (!infofiletarget.exists()) {
                    pCritical() << "Target control point file is not created: can not be loaded!";
                    return;
                }
                pInfo() << START << "Generate Preview";

                doLoadTargetPoint(outputFilePath.toStdString(), m_setname);

                //
                m_kriging.clearSystemMatrix();
                m_kriging.setControlPoints(coord_source, coord_target);
                m_kriging.compute();
                m_kriging.reCompute();
                pInfo() << SUCCESS << "Initialize Kriging System done.";

                //apply kriging
                preview_target = Nodes(preview_source);
                updatePreview();
                previewDone = true;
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
            if (m_setname != setname.toStdString()) {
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

            }
        }


        void AnthroChildScaling::initPreview() {            
            m_preview.clear();
            //look for entity skin(s)
            std::vector<std::string> listskins;
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
            if (entities.size() > 0) {
                for (auto const& cur : entities) {
                    if (cur.first.substr(0, 4) == "Skin")
                        listskins.push_back(cur.first);
                }
            }
            if (listskins.size() == 0) {
                pCritical() << "No skins entities are defined in the current model: it is not possible to generate the preview of the deformation.";
                return;
            }

            // get nodes ids
            VId skinnodeids;
            for (auto const& cur : listskins) {
                VId curskinnodeids;
                Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem(), curskinnodeids);
                skinnodeids.insert(skinnodeids.end(), curskinnodeids.begin(), curskinnodeids.end());
            }
            //get unique node ids
            SId s(skinnodeids.begin(), skinnodeids.end());
            skinnodeids.assign(s.begin(), s.end());
            // get copy of nodes that define entities skin(s)
            for (auto const& cur : skinnodeids) {
                NodePtr nd(new Node(*Context::instance().project().model().fem().get<Node>(cur)));
                preview_source.setEntity(NodePtr(nd));
            }
            preview_target = Nodes(preview_source);

            // extract VTK mesh entities to display them
            for (auto const& cur : listskins) {
                vtkSmartPointer<vtkPolyData> curentity = vtkSmartPointer<vtkPolyData>::New();
                curentity->DeepCopy(Context::instance().project().model().fem().getFEModelVTK()->getEntity2DElements(cur));
                if (curentity == nullptr)
                    pWarning() << "Missing mesh display for entity: " << cur << ".";
                m_preview[cur] = curentity;
                // add preview models as non persistent actors
                std::string name("preview_" + cur);
                Context::instance().display().AddVtkPointSet(curentity, name, false, DISPLAY_MODE::ALL, false, true);
                Context::instance().display().SetActorVisible(name, false);
                // change color and opacity
                Context::instance().display().SetObjectColor(name, 1, 0, 0, 0.5);

            }

        }

        void AnthroChildScaling::updatePreview() {
            if (Context::instance().hasModel() && m_preview.size() == 0) {
                initPreview();
            }
            m_kriging.applyDeformation(preview_source, &preview_target);
            for (auto & cur : m_preview) {
                vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(cur.second->GetPointData()->GetArray("nid"));
                bool isMeshDefIndex = Context::instance().project().model().fem().getMeshDefType() == MeshDefType::INDEX;
                for (int i = 0; i < nid->GetNumberOfTuples(); i++) // for each node in the vtk representation
                {
                    int feNodeId = isMeshDefIndex ? i : nid->GetValue(i);
                    if (preview_target.getEntity(feNodeId) != nullptr) {
                        cur.second->GetPoints()->SetPoint(i, preview_target.getEntity(feNodeId)->getCoordX(), preview_target.getEntity(feNodeId)->getCoordY(), preview_target.getEntity(feNodeId)->getCoordZ());
                    }
                }
                // add preview models as non persistent actors
                Context::instance().display().SetActorVisible("preview_" + cur.first, true);
            }
            Context::instance().display().Refresh();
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
            Context::instance().display().RemoveNonpersistentActors();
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
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
        }
}
