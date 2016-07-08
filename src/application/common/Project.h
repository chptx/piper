#ifndef PIPER_PROJECT_H
#define PIPER_PROJECT_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include <string>

#include <hbm/HumanBodyModel.h>
#include <hbm/EnvironmentModels.h>
#include "hbm/target.h"
#include "ModuleParameter.h"
#include "BodySectionPersonalizer/BodySectionPersonalizer.h"

namespace piper {

/** This class represents a Piper project, it contains :
 *  - hbm::HumanBodyModel
 *  - hbm::TargetList
 *  - hbm::EnvironmentModels
 *  - BodySectionPersonalizer
 *
 * @todo manage several target lists
 * @author Thomas Lemaire @date 2016
 */
class PIPERCOMMON_EXPORT Project
{

public:
    Project();
    Project(std::string const& projectFile);

    /// @return the current hbm::HumanBodyModel
    hbm::HumanBodyModel& model() { return m_model; }
    hbm::EnvironmentModels& environment() { return m_env; }

    /** \returns the default target
     * \deprecated use getTarget() instead
     */
    hbm::TargetList & defaultTarget() {return getTarget("default");}
    hbm::TargetList const& defaultTarget() const {return getTarget("default");}
    std::map<std::string, hbm::TargetList> & targets() {return m_targets;}
    std::map<std::string, hbm::TargetList> const& targets() const {return m_targets;}

    /// @return TargetList \a name
    hbm::TargetList& getTarget(std::string const& name) { return m_targets.at(name); }
    hbm::TargetList const& getTarget(std::string const& name) const { return m_targets.at(name); }
    ModuleParameter& moduleParameter() { return m_moduleParameter; }
    BodySectionPersonalizer& bodysectionpersonalizer() { return m_bodysectionpersonalizer; }

    void clear();

    void read(std::string const& projectFile);
    void write(std::string const& projectFile);

    /** Load target lists from \a targetFile
     */
    void loadTarget(std::string const& targetFile);
    /// save all targetList in file \a targetFile
    void saveTarget(std::string const& targetFile) const;

    /// load the FE model from \a modelFile (piper model in .pmd), the current FE model is replaced
    void loadModel(std::string const& modelFile);
    /// save the FE model to \a modelFile (piper model in .pmd)
    void saveModel(std::string const& modelFile);
	/// rename the current model
	void renameCurrentModel(std::string const& modelName);
	/// set current model in histroy
	void setCurrentModel(std::string const& historyname);

    void importModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, units::Length lengthUnit);
    void exportModel(std::string const& directory);
	void reloadFEMesh();

    std::string const& bodyDimDBFileName() const { return m_bodyDimDBFileName; }
    void setBodyDimDBFileName(std::string filename) { m_bodyDimDBFileName = filename; }

    void addEnvironment(std::string const& name, std::string const& envModelFile, std::string const& formatRulesFile, units::Length lengthUnit);

private:

    hbm::HumanBodyModel m_model;
    hbm::EnvironmentModels m_env;
    std::map<std::string, hbm::TargetList> m_targets;
    std::string m_bodyDimDBFileName;
    ModuleParameter m_moduleParameter;

    BodySectionPersonalizer m_bodysectionpersonalizer;

    void parseTargetXml(const tinyxml2::XMLElement* parentElement);
    void serializeTargetXml(tinyxml2::XMLElement* parentElement) const;

    /** xml validation of \a file against \a dtd
     * \throw std::runtime_error on failure
     */
    void validateXml(std::string const& file, std::string const& dtd);

    /// no logging verion for internal usage
    void _loadModel(std::string const& modelFile);

};

}

#endif // PIPER_PROJECT_H
