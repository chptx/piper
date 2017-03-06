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

#include <QObject>

#include "hbm/HumanBodyModel.h"
#include "hbm/EnvironmentModels.h"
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
class PIPERCOMMON_EXPORT Project : public QObject
{
    Q_OBJECT

public:
    Project() {}
    Project(std::string const& projectFile);

    /// @return the current hbm::HumanBodyModel
    hbm::HumanBodyModel& model() { return m_model; }
    hbm::HumanBodyModel const& model() const { return m_model; }
    hbm::EnvironmentModels& environment() { return m_env; }
    /// @return the current TargetList
    hbm::TargetList& target() { return m_target; }
    hbm::TargetList const& target() const { return m_target; }
    ModuleParameter& moduleParameter() { return m_moduleParameter; }
    BodySectionPersonalizer& bodysectionpersonalizer() { return m_bodysectionpersonalizer; }

    void clear();

    void read(std::string const& projectFile);
    void write(std::string const& projectFile);

    /// Replace the current target list with the one stored in \a targetFile
    void loadTarget(std::string const& targetFile);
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

    Q_INVOKABLE bool isGravityDefined() const { return model().metadata().isGravityDefined(); }
    Q_INVOKABLE unsigned int targetSize() const { return static_cast<unsigned int>(target().size()); }

    /// save the model metadata to \a metadataFile (piper metadata in .pmr)
    void saveMetadata(std::string const& metadataFile, bool anthropometry = true, bool entity = true, bool landmark = true, bool genericmetadata = true, bool contact = true, bool joint = true, bool controlpoint = true, bool HbmParameter = true);
    /// load the model metadata from \a metadataFile (piper model in .pmr), the current model metadata are deleted and replaced by new ones
    void loadMetadata(std::string const& metadataFile, bool anthropometry = true, bool entity = true, bool landmark = true, bool genericmetadata = true, bool contact = true, bool joint = true, bool controlpoint = true, bool HbmParameter = true);

private:

    hbm::HumanBodyModel m_model;
    hbm::EnvironmentModels m_env;
    hbm::TargetList m_target;
    std::string m_bodyDimDBFileName;
    ModuleParameter m_moduleParameter;

    BodySectionPersonalizer m_bodysectionpersonalizer;


    /** xml validation of \a file against \a dtd
     * \throw std::runtime_error on failure
     */
    void validateXml(std::string const& file, std::string const& dtd);

    /// no logging verion for internal usage
    void _loadModel(std::string const& modelFile);

};

}

#endif // PIPER_PROJECT_H
