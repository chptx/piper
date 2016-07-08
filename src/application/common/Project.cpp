#include "Project.h"

#include <stdexcept>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <tinyxml/tinyxml2.h>

#include <QDebug>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>

#include <hbm/Helper.h>

#include "version.h"
#include "logging.h"
#include "XMLValidationProcess.h"
//#include "Context.h"
//#include "message.h"

namespace piper {

Project::Project()
{
    // create a default target list
    // TODO deprecated
    m_targets.insert(std::make_pair("default", hbm::TargetList()));
}

Project::Project(std::string const& projectFile)
{
    read(projectFile);
}

void Project::clear()
{
    m_bodyDimDBFileName.clear();
    m_model.clear();
    m_env.clear();
    m_targets.clear();
    m_bodysectionpersonalizer.clear();
}

void Project::read(std::string const& projectFile)
{
    pInfo() << START << "Open project: " << projectFile;
    clear();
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
            _loadModel((projectFileDirectory/modelPath).string());
        }
    }

    // todo: take care of format_rules delivered with piper app
    std::vector<std::vector<std::string>> v_env = m_env.read(projectFile);
    for (std::vector<std::vector<std::string>>::const_iterator it = v_env.begin(); it != v_env.end(); ++it) {
        addEnvironment((*it)[0], (*it)[1], (*it)[2], units::strToLength.at((*it)[3]));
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
    parseTargetXml(project.RootElement());

    // BodySectionDimension
    m_bodysectionpersonalizer.clear();
    m_bodysectionpersonalizer.parseXml(project.RootElement());

    // modules parameters
    m_moduleParameter.parseXml(project.RootElement());
    pInfo() << DONE;
}

void Project::write(std::string const& projectFile)
{
    pInfo() << START << "Save project: " << projectFile;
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

    // targets
    serializeTargetXml(project.RootElement());

    // body dimension database
    element = project.NewElement("BodyDimDB");
    element->SetText( piper::hbm::relativePath(m_bodyDimDBFileName, projectFileDirectory).generic_string().c_str());
    xmlPiper->InsertEndChild(element);

    // BodySectionDimension
    m_bodysectionpersonalizer.serialize(project.RootElement());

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
    pInfo() << DONE;
}

void Project::_loadModel(std::string const& modelFile)
{
    // validity check
    validateXml(modelFile, "hbm.dtd");
    model().read(modelFile);
}

void Project::loadModel(std::string const& modelFile)
{
    pInfo() << START << "Load model: " << modelFile;
    _loadModel(modelFile);
    pInfo() << DONE;
}

void Project::saveModel(std::string const& modelFile)
{
    pInfo() << START << "Save model: " << modelFile << " (+.vtu)";
    model().write(modelFile);
    pInfo() << DONE;
}

void Project::renameCurrentModel(std::string const& modelName) {
	pInfo() << START << "Rename current model into : " << modelName << ".";
	model().fem().renameCurrentModel(modelName);
	pInfo() << DONE;
}

void Project::setCurrentModel(std::string const& historyname) {
	pInfo() << START << "Set current model : " << historyname << ".";
	model().fem().setCurrentModel(historyname);
	pInfo() << DONE;
}


void Project::importModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, units::Length lengthUnit)
{   
    std::string formatrulesFileinfo(formatrulesFile);
    QString _formatrulesFile = QString::fromStdString(formatrulesFile);
    if (formatrulesFileinfo.size() == 0)
        formatrulesFileinfo = "none";
    else {
        QFileInfo formatrulesFileInfo(_formatrulesFile);
        if (formatrulesFileInfo.dir() == QDir()) { // if formatrulesFile contains just a file name, this is maybe a standard formatrules profided along with the application
            if (!formatrulesFileInfo.exists()) // if formatrulesFile does not exist, append to it the application path
                _formatrulesFile = QCoreApplication::applicationDirPath() + "/" + _formatrulesFile;
        }
    }
    pInfo() << START
            << "New model | format rules: " << formatrulesFileinfo
            << " | model description: " << modelrulesFile
            << " | source: " << sourceModelFile;

    // validity check of the format rules file is necessary
    if (_formatrulesFile.toStdString().size()>0)
        validateXml(_formatrulesFile.toStdString(), "FormatRules.dtd");

    // validity check of the model rules file
    validateXml(modelrulesFile, "ModelRules.dtd");

    model().setSource(_formatrulesFile.toStdString(), modelrulesFile, sourceModelFile, lengthUnit);
    pInfo() << DONE;
}


void Project::exportModel(std::string const& directory)
{
    pInfo() << START << "Export model in: " << directory;
    //string message with piper version to add as comment in FE files
    std::vector<std::string> msgversion;
    msgversion.push_back(" This file was generated by:");
    msgversion.push_back("Piper application version " + std::to_string(PIPER_VERSION_MAJOR) + "." + std::to_string(PIPER_VERSION_MINOR));
    m_model.exportModel(directory, msgversion);
    pInfo() << DONE;
}

void Project::reloadFEMesh() {
	pInfo() << START << "Reload FE mesh of the baseline model.";
	//string message with piper version to add as comment in FE files
	m_model.reloadFEMesh();
	pInfo() << DONE;

}

void Project::parseTargetXml(const tinyxml2::XMLElement* parentElement)
{
    const tinyxml2::XMLElement* element = parentElement->FirstChildElement("targetList");
    while (element!=nullptr) {
        hbm::TargetList targetList;
        targetList.parseXml(element);
        targetList.convertToUnit(m_model.metadata().lengthUnit());
        if (m_targets.find(targetList.name()) != m_targets.end()) {
            pWarning() << "Target list exists: " << targetList.name() << " - ignored";
            continue;
        }
        m_targets.insert(std::make_pair(targetList.name(), targetList));
        element = element->NextSiblingElement("targetList");
    }
}

void Project::loadTarget(std::string const& targetFile)
{
    pInfo() << START << "Load target: " << targetFile ;
    validateXml(targetFile, "target.dtd");
    tinyxml2::XMLDocument xmlTarget;
    xmlTarget.LoadFile(targetFile.c_str());
    if (xmlTarget.Error()) {
        clear();
        std::stringstream str;
        str << "Error while loading target file: " << targetFile << std::endl;
        if(xmlTarget.ErrorName())	    str << xmlTarget.ErrorName() << std::endl;
        if(xmlTarget.GetErrorStr1())	str << xmlTarget.GetErrorStr1() << std::endl;
        if(xmlTarget.GetErrorStr2())	str << xmlTarget.GetErrorStr2() << std::endl;
        throw std::runtime_error(str.str().c_str());
    }
    parseTargetXml(xmlTarget.RootElement());

    pInfo() << DONE;
}

void Project::serializeTargetXml(tinyxml2::XMLElement* parentElement) const
{
    for (auto const& name_targetList : m_targets) {
        name_targetList.second.serializeXml(parentElement);
    }
}

void Project::saveTarget(std::string const& targetFile) const
{
    pInfo() << START << "Save targets in file " << targetFile;

    // build tinyxml document
    tinyxml2::XMLDocument xmlDocument;
    xmlDocument.InsertEndChild(xmlDocument.NewDeclaration());
    tinyxml2::XMLElement* xmlTarget = xmlDocument.NewElement("piper-target");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
    xmlTarget->SetAttribute("version", version.str().c_str());
    xmlDocument.InsertEndChild(xmlTarget);

    serializeTargetXml(xmlDocument.RootElement());

    // write tinyxml document
    xmlDocument.SaveFile(targetFile.c_str());
    if (xmlDocument.Error()) {
        std::stringstream ss;
        ss << "Error while saving target file: " << targetFile << std::endl;
        if(xmlDocument.ErrorName())    ss << xmlDocument.ErrorName() << std::endl;
        if(xmlDocument.GetErrorStr1()) ss << xmlDocument.GetErrorStr1() << std::endl;
        if(xmlDocument.GetErrorStr2()) ss << xmlDocument.GetErrorStr2() << std::endl;
        throw std::runtime_error(ss.str());
    }

    pInfo() << DONE;
}

void Project::addEnvironment(std::string const& name, std::string const& envModelFile, std::string const& formatRulesFile, units::Length lengthUnit) {
    pInfo() << START << "Add environment model: " << envModelFile;
    validateXml(formatRulesFile, "FormatRules.dtd");
    environment().addModel(name, envModelFile, formatRulesFile, lengthUnit, model().metadata().lengthUnit());
    pInfo() << DONE;
}

void Project::validateXml(std::string const& file, std::string const& dtd) {
    static XMLValidationProcess xmllint;
    xmllint.setInput(QString::fromStdString(file), QString::fromStdString(dtd));
    if (!xmllint.canBeStarted())
        throw std::runtime_error("File validity check cannot be started");
    else if (!xmllint.isValid())
        throw std::runtime_error(file + " is not valid\n"
                                 + xmllint.readAllStandardOutput().constData());
}


}
