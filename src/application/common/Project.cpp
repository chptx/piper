#include "Project.h"

#include <stdexcept>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <tinyxml/tinyxml2.h>

#include <QDebug>

#include <hbm/Helper.h>

#include "version.h"
#include "XMLValidationProcess.h"
//#include "Context.h"
//#include "message.h"

namespace piper {

void Project::clear()
{
    m_bodyDimDBFileName.clear();
    m_model.clear();
    m_env.clear();
    m_target.clear();
}

void Project::read(std::string const& projectFile)
{
    clear();
//    Context::log() << START << "Open project: " << m_projectFile.path() << lendl;
    // validity check
    validateXml(projectFile, "piper.dtd");

    boost::filesystem::path projectFileDirectory = boost::filesystem::absolute(boost::filesystem::path(projectFile)).parent_path();

    tinyxml2::XMLDocument project;
    project.LoadFile(projectFile.c_str());
    if (project.Error()) {
        clear();
        std::stringstream str;
        str << "Failed to load project file: " << projectFile << std::endl;
        if(project.ErrorName())	    str << project.ErrorName() << std::endl;
        if(project.GetErrorStr1())	str << project.GetErrorStr1() << std::endl;
        if(project.GetErrorStr2())	str << project.GetErrorStr2() << std::endl;
        throw std::runtime_error(str.str().c_str());
    }

    tinyxml2::XMLElement* element;

    // piper app version  which was used to write this file
    std::string version = project.RootElement()->Attribute("version");
    std::vector<std::string> tokens;
    boost::split(tokens, version, boost::is_any_of("."));

    // to be used internally, in parseXml() methods, if necessary
    unsigned int fileVersionMajor, fileVersionMinor;
    std::istringstream(tokens[0]) >> fileVersionMajor;
    std::istringstream(tokens[1]) >> fileVersionMinor;

    // hbm
    element = project.RootElement()->FirstChildElement("hbm");
    if (element != nullptr) {
        if (element->GetText() != nullptr) {
            boost::filesystem::path modelPath(element->GetText());
            loadModel((projectFileDirectory/modelPath).string());
        }
    }
//    else
//        Context::log() << WARNING << "No Human Body Model in project  " << m_projectFile.path() << lendl;


    // todo: take care of format_rules delivered with piper app
    std::vector<std::vector<std::string>> v_env = m_env.read(projectFile);
    for (std::vector<std::vector<std::string>>::const_iterator it = v_env.begin(); it != v_env.end(); ++it) {
        addEnvironment((*it)[0], (*it)[1], (*it)[2], (*it)[3]);
    }
    m_env.scaleEnvModels(model().metadata().lengthUnit());

    //BodyDimDB
    element = project.RootElement()->FirstChildElement("BodyDimDB");
    m_bodyDimDBFileName.clear();
    if (element != nullptr) {
        if (element->GetText() != nullptr) {
            boost::filesystem::path bodyDimDBFilePath(element->GetText());
            m_bodyDimDBFileName = (projectFileDirectory/bodyDimDBFilePath).string();
        }
    }

    // target
    m_target.parseXml(project.RootElement());
    m_target.convertToUnit(units::strToLength.at(model().metadata().lengthUnit()));

    // modules parameters
    m_moduleParameter.parseXml(project.RootElement());

//    Context::log() << DONE << lendl;
}

void Project::write(std::string const& projectFile)
{
//    Context::log() << START << "Save project: " << QString::fromStdString(file) << lendl;

    boost::filesystem::path filePath(projectFile);
    std::string projectFileDirectory = boost::filesystem::absolute(filePath).parent_path().string();

    // build tinyxml document
    tinyxml2::XMLDocument project;
    tinyxml2::XMLElement* element;

    project.InsertEndChild(project.NewDeclaration());
    project.InsertEndChild(project.NewUnknown("DOCTYPE piper SYSTEM \"piper.dtd\""));

    tinyxml2::XMLElement* xmlPiper = project.NewElement("piper-project");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
    xmlPiper->SetAttribute("version", version.str().c_str());
    project.InsertEndChild(xmlPiper);

    // model file
    std::string modelFile = filePath.stem().string() + ".pmd";
    element = project.NewElement("hbm");
    element->SetText(modelFile.c_str());
    xmlPiper->InsertEndChild(element);

    // environment models
    // todo: take care of format_rules delivered with piper app
    m_env.serializeXml(xmlPiper, projectFileDirectory);

    // targetList
    m_target.serializeXml(project.RootElement());

    // body dimension database
    element = project.NewElement("BodyDimDB");
    element->SetText( piper::hbm::relativePath(m_bodyDimDBFileName, projectFileDirectory).generic_string().c_str());
    xmlPiper->InsertEndChild(element);

    // modules parameters
    m_moduleParameter.serializeXml(project.RootElement());

    // write tinyxml document
    project.SaveFile(projectFile.c_str());
    if (project.Error()) {
        std::stringstream str;
        str << "Failed to save project file: " << projectFile << std::endl;
        if (project.ErrorName())    str << project.ErrorName() << std::endl;
        if (project.GetErrorStr1()) str << project.GetErrorStr1() << std::endl;
        if (project.GetErrorStr2()) str << project.GetErrorStr2() << std::endl;
        throw std::runtime_error(str.str().c_str());
    }

    // write hbm
    boost::filesystem::path modelFilePath = boost::filesystem::path(projectFileDirectory) / boost::filesystem::path(modelFile);
    model().write(modelFilePath.string());

//    Context::log() << DONE << lendl;
}

void Project::loadModel(std::string const& modelFile)
{
    //emit modelFileChanged();
//    if (m_projectAction)
//        Context::log() << INFO << "Open model: " << _modelFile.path() << lendl;
//    else
//        Context::log() << START << "Open model: " << _modelFile.path() << lendl;

    // validity check
    validateXml(modelFile, "hbm.dtd");

    model().read(modelFile);
}

//void PiperProject::saveModel(std::string const& modelFile)
//{
////    std::string _modelFile(modelFile);
////    if (QFileInfo(QString::fromStdString(_modelFile)).suffix() != "pmd")
////        _modelFile += ".pmd";

////    if (m_projectAction)
////        Context::log() << INFO << "Save model: " << QUrl::fromLocalFile(QString::fromStdString(_modelFile)).path() << " (+.vtu)" << lendl;
////    else
////        Context::log() << START << "Save model: " << QUrl::fromLocalFile(QString::fromStdString(_modelFile)).path() << " (+.vtu)" << lendl;

//    model().write(modelFile);
//}

void Project::importModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit)
{
    // validity check of the format rules file
    validateXml(formatrulesFile, "FormatRules.dtd");

    // validity check of the model rules file
    validateXml(modelrulesFile, "ModelRules.dtd");

    model().setSource(formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit);
}

void Project::exportModel(std::string const& directory)
{
    //string message with piper version to add as comment in FE files
    std::vector<std::string> msgversion;
    msgversion.push_back(" This file was generated by:");
    msgversion.push_back("Piper application version " + std::to_string(PIPER_VERSION_MAJOR) + "." + std::to_string(PIPER_VERSION_MINOR));
    m_model.exportModel(directory, msgversion);
}


void Project::loadTarget(std::string const& targetFile)
{
    validateXml(targetFile, "target.dtd");
    m_target.read(targetFile);
    m_target.convertToUnit(units::strToLength.at(m_model.metadata().lengthUnit()));
}

void Project::saveTarget(std::string const& targetFile)
{
//    Context::log() << START << "Save target: " << _targetFile.path() << lendl;
    m_target.write(targetFile);
//    Context::log() << DONE << lendl;
}

void Project::addEnvironment(std::string const& name, std::string const& envModelFile, std::string const& formatRulesFile, std::string const& lengthUnit) {
//    QUrl _envmodelFile = QUrl::fromLocalFile(QString::fromStdString(envmodelFile));
//    if (m_projectAction)
//        Context::log() << INFO << "Open environment model: " << _envmodelFile.path() << lendl;
//    else
//        Context::log() << START << "Open envirnoment model: " << _envmodelFile.path() << lendl;

    validateXml(formatRulesFile, "FormatRules.dtd");
    environment().addModel(name, envModelFile, formatRulesFile, lengthUnit, model().metadata().lengthUnit());
}


void Project::validateXml(std::string const& file, std::string const& dtd) {
    // validity check of the format rules file
    XMLValidationProcess xmllint(QString::fromStdString(file), QString::fromStdString(dtd));
    if (!xmllint.canBeStarted())
        throw std::runtime_error("File validity check cannot be started");
    else if (!xmllint.isValid())
        throw std::runtime_error(file + " is not valid\n"
                                 + xmllint.readAllStandardOutput().constData());
}


}
