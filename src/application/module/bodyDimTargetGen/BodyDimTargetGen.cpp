#include "BodyDimTargetGen.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <utility>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"

//#include "bodyDimPers/bodyDimPersPiperInterface.h"

#include "kriging/KrigingPiperInterface.h"
#include "kriging/CtrlPtLoader.h"
#include "hbm/Metadata.h"
#include "hbm/Landmark.h"


namespace piper {
    namespace BodyDimTargetGen {
        using namespace hbm;

        BodyDimTargetGen::BodyDimTargetGen()
        {
            //connect(&Context::instance(), &Context::modelChanged, this, &BodyDimTargetGen::bodyDimTargetGen);
            connect(&Context::instance(), &Context::projectFileChanged, this, &BodyDimTargetGen::bodyDimTargetGen);
            bodyDimTargetGen();
        }

        QString BodyDimTargetGen::info() const
        {
            return m_info;
        }

        void BodyDimTargetGen::bodyDimTargetGen()
        {
            _bodyDb = std::make_shared<BodyDimDB::BodyDimDB>();
            if (!Context::instance().project().bodyDimDBFileName().empty()){
                loadDB(QUrl::fromLocalFile(QString::fromStdString(Context::instance().project().bodyDimDBFileName())));
            }
            else
            {
                loadDB(QUrl::fromLocalFile(QCoreApplication::applicationDirPath() + "/" + "gebod_dimdata.xml"),true);
                Context::instance().project().setBodyDimDBFileName(std::string(""));  //avoid storing database filename in piperproject as the one used is the default one in the application directory, therefore not relative to the project
            }
        }

        void BodyDimTargetGen::generateTarget(QString const& subjectType, QVariant const & use_percentile, QVariant const & isTransformAbsolute, QVariant const & isPosSeated, QString const& equationName, QStringList const& valuesNameVect, QVariant const& valuesQList, QVariant const& initialValuesQList){

            m_info.clear();
            //Context::log() << START << QStringLiteral("Generating dimensions ") << lendl;

            //emit infoChanged();

            if (!_reader.isDbLoaded()){
                Context::log() << ERRORMSG << "[BodyDimTargetGen] - No DataBase - make sure that a DataBase is successfuly loaded." << lendl;
                emit infoChanged();
                return;
            }

            std::vector<std::pair<std::string, double > > valuesVect;
            std::vector<std::pair<std::string, double > > initialValuesVect;

            for (int i = 0; i < valuesNameVect.size(); i++){
                if (i < valuesNameVect.size() && i < valuesQList.toList().size())
                    valuesVect.push_back(std::make_pair(valuesNameVect.at(i).toStdString(), valuesQList.toList().at(i).toDouble()));
                if (i < valuesNameVect.size() && i < initialValuesQList.toList().size())
                    initialValuesVect.push_back(std::make_pair(valuesNameVect.at(i).toStdString(), initialValuesQList.toList().at(i).toDouble()));
            }

            _bodyDb->_conv.outputLengthUnit = Context::instance().project().model().metadata().lengthUnitStr();
            _bodyDb->_conv.outputWeightUnit = std::string("kg"); //TODOThomasD : ajouter ces unit au modele HBM
            _bodyDb->_conv.outputAgeUnit = std::string("month"); //TODOThomasD : ajouter ces unit au modele HBM

            _lastTargetDimensionResult = nullptr;
            //subject type exists in db
            if (_bodyDb->m_subjects.find(subjectType.toStdString()) != _bodyDb->m_subjects.end()){ //TODOThomasD : use tolower when creating db and here
                BodyDimDB::BodyDimDB::Subject &subject = _bodyDb->m_subjects.at(subjectType.toStdString());
                if (use_percentile.toBool()){
                    //TODOThomasD : compute values out of percentile - see how gebod does
                    //and replace the values vec with it ?
                }
                else{
                    //maybe do nothing ?
                }
                //equation exists in database
                if (subject.m_equations.find(equationName.toStdString()) != subject.m_equations.end()){
                    //TODOThomasD : make smthg easier for multiple variables
                    BodyDimDB::BodyDimDB::Equation &equation = subject.m_equations.at(equationName.toStdString());

                    if (isTransformAbsolute.toBool()){
                        equation.computeDimensions(valuesVect);
                    }
                    else
                    {
                        equation.computeDimensions(initialValuesVect, valuesVect);
                    }
                    _lastTargetDimensionResult = &equation.m_dimensionTargetResult;
                }
                else
                    Context::log() << ERRORMSG << "[BodyDimTargetGen] BodyDimension DataBase does not contain input equation " + equationName << lendl;
            }
            else
                Context::log() << ERRORMSG << "[BodyDimTargetGen] BodyDimension DataBase does not contain input subject " + subjectType << lendl;

            //save old target list for local cancel
            std::list<piper::hbm::AnthropometricLengthTarget> tempOldTargetList = Context::instance().project().target().anthropometricLength;

            Context::instance().project().target().anthropometricLength.clear();
            for (auto itDim = _lastTargetDimensionResult->begin(); itDim != _lastTargetDimensionResult->end(); ++itDim){

                AnthropometricLengthTarget* target = dynamic_cast<AnthropometricLengthTarget*>(&Context::instance().project().target().addTarget("AnthropometricLength"));
                target->setName((*itDim).first);
                try{
                    target->setValue((*itDim).second);
                    target->lengthUnit = piper::units::strToLength.at(_bodyDb->_conv.outputLengthUnit);
                }
                catch (std::exception e){
                    Context::instance().project().target().anthropometricLength.pop_back();
                    Context::log() << WARNING << QString::fromStdString("Cannot add dimension " + (*itDim).first + " with value " + std::to_string((*itDim).second) + ", error : ") << e.what() << lendl;
                    emit infoChanged();

                }

            }

            bool targetWasUpdated = Context::instance().project().target().anthropometricLength.size() != tempOldTargetList.size();
            if (!targetWasUpdated){
                auto oldIt = tempOldTargetList.begin();
                for (auto it = Context::instance().project().target().anthropometricLength.begin(); it != Context::instance().project().target().anthropometricLength.end(); ++oldIt, ++it){
                    targetWasUpdated = ((*it).name().compare((*oldIt).name()) != 0) || ((*it).value()!= (*oldIt).value());
                    if (targetWasUpdated){ break; }
                }
            }

            if (targetWasUpdated){
                _oldTargetList = tempOldTargetList;
                //    subjectType,
                //       valuesNameVect,
                //      valuesQList,
                QString res;

                for (int i = 0; i < valuesVect.size(); ++i){
                    if (i != 0){ res.append(", "); }
                    res.append(QString::fromStdString(valuesVect[i].first) + " = " + QString::fromStdString(std::to_string(valuesVect[i].second)) + variableUnit(subjectType, equationName, QString::fromStdString(valuesVect[i].first)));
                }
                Context::log() << INFO << "Generated target dimensions for target : " + subjectType + " (" + res + ")" << lendl;
                emit infoChanged();
            }

            return;
        }

        void BodyDimTargetGen::cancelPreviousTargetGeneration(){
            if (!_oldTargetList.empty()){
                Context::instance().project().target().anthropometricLength.clear();
                Context::instance().project().target().anthropometricLength = _oldTargetList;
                _oldTargetList.clear();
                Context::log() << INFO << QStringLiteral("Cancel generating target dimensions and restored previous targets.") << lendl;
            }
        }

        void BodyDimTargetGen::loadDB(QUrl filename,bool silentSuccess){
            //m_info.clear();
            QTextStream out(&m_info, QIODevice::WriteOnly);

            _bodyDb->clear();

            try{
                _reader.read(filename.toLocalFile().toStdString(), *_bodyDb);
            }
            catch (std::exception e){
                out << FAILEDMSG << e.what() << endl;
                Context::log() << FAILEDMSG << QStringLiteral("Error while loading database file ") << filename.toLocalFile() << " : " << e.what() << lendl;
                emit infoChanged();
                return;
            }

            if (_reader.isDbLoaded()){
                Context::instance().project().setBodyDimDBFileName(filename.toLocalFile().toStdString());
                if (!silentSuccess){
                    Context::log() << INFO << " BodyDimDB : " + filename.toLocalFile() + " successfully loaded" << lendl;
                    emit infoChanged();
                }
            }
            emit bodyDimDBChanged();
        }

        QStringList  BodyDimTargetGen::SubjectsName(){
            _subjectsName.clear();
            if (_reader.isDbLoaded()) {
                for (auto it = _bodyDb->m_subjects.begin(); it != _bodyDb->m_subjects.end(); ++it) {
                    _subjectsName.push_back(QString::fromStdString((*it).first));
                }
            }
            return _subjectsName;

        }


        QStringList BodyDimTargetGen::variablesName(){
            _variablesName.clear();
            if (_reader.isDbLoaded()) {
                for (auto subjectIt = _bodyDb->m_subjects.begin(); subjectIt != _bodyDb->m_subjects.end(); ++subjectIt) {
                    for (auto equationIt = (*subjectIt).second.m_equations.begin(); equationIt != (*subjectIt).second.m_equations.end(); ++equationIt) {
                        for (auto variableIt = (*equationIt).second.m_variables.begin(); variableIt != (*equationIt).second.m_variables.end(); ++variableIt) {
                            if (!_variablesName.contains(QString::fromStdString((*variableIt).first)))
                                _variablesName.push_back(QString::fromStdString((*variableIt).first));
                        }
                    }
                }
            }
            return _variablesName;
        }

        QVariant BodyDimTargetGen::subjectHasVariable(QString subject, QString variable){
            if (_reader.isDbLoaded()) {
                if (_bodyDb->m_subjects.find(subject.toStdString()) != _bodyDb->m_subjects.end()){
                    for (auto equationIt = _bodyDb->m_subjects.at(subject.toStdString()).m_equations.begin(); equationIt != _bodyDb->m_subjects.at(subject.toStdString()).m_equations.end(); ++equationIt) {
                        if ((*equationIt).second.m_variables.find(variable.toStdString()) != (*equationIt).second.m_variables.end()){
                            return true;
                        }
                    }
                }
            }
            return false;
        }

        QStringList BodyDimTargetGen::equationsName(QString subject){
            _equationsName.clear();
            if (_reader.isDbLoaded()) {
                if (_bodyDb->m_subjects.find(subject.toStdString()) != _bodyDb->m_subjects.end()){
                    for (auto it = _bodyDb->m_subjects.at(subject.toStdString()).m_equations.begin(); it != _bodyDb->m_subjects.at(subject.toStdString()).m_equations.end(); ++it){
                        _equationsName.push_back(QString::fromStdString((*it).first));
                    }
                }
            }
            return _equationsName;
        }

        int BodyDimTargetGen::equationNBVariables(QString subject, QString equation){
            if (_reader.isDbLoaded()) {
                if (_bodyDb->m_subjects.find(subject.toStdString()) != _bodyDb->m_subjects.end()){
                    if (_bodyDb->m_subjects.at(subject.toStdString()).m_equations.find(equation.toStdString()) != _bodyDb->m_subjects.at(subject.toStdString()).m_equations.end()){
                        return _bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.size();
                    }
                }

            }
            return 0;
        }
        QVariant BodyDimTargetGen::equationHasVariable(QString subject, QString equation, QString variable){
            if (_reader.isDbLoaded()) {
                if (_bodyDb->m_subjects.find(subject.toStdString()) != _bodyDb->m_subjects.end()){
                    if (_bodyDb->m_subjects.at(subject.toStdString()).m_equations.find(equation.toStdString()) != _bodyDb->m_subjects.at(subject.toStdString()).m_equations.end()){
                        return _bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.find(variable.toStdString()) != _bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.end();
                    }
                }
            }
            return false;
        }

        QList<double > BodyDimTargetGen::variableRange(QString subject, QString equation, QString variable){
            QList<double> range;
            _bodyDb->_conv.outputLengthUnit = Context::instance().project().model().metadata().lengthUnitStr();
            _bodyDb->_conv.outputWeightUnit = std::string("kg"); //TODOThomasD : ajouter ces unit au modele HBM et libunit
            _bodyDb->_conv.outputAgeUnit = std::string("month"); //TODOThomasD : ajouter ces unit au modele HBM et libunit

            if (equationHasVariable(subject, equation, variable).toBool()){
                double rangemin = _bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.at(variable.toStdString())._range._min;
                double rangemax = _bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.at(variable.toStdString())._range._max;
                rangemin = _bodyDb->_conv.toOutputUnit(_bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.at(variable.toStdString())._unit, rangemin);
                rangemax = _bodyDb->_conv.toOutputUnit(_bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.at(variable.toStdString())._unit, rangemax);
                range.push_back(rangemin);
                range.push_back(rangemax);
                
            }
            
            return range;
        }

        QString BodyDimTargetGen::variableUnit(QString subject, QString equation, QString variable){
            if (equationHasVariable(subject, equation, variable).toBool()){
                return QString::fromStdString(_bodyDb->_conv.getCorrespondingOutputUnit(_bodyDb->m_subjects.at(subject.toStdString()).m_equations.at(equation.toStdString()).m_variables.at(variable.toStdString())._unit));
            }
            return QString("");
        }
    

    }
}
