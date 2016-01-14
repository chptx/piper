#include <string>

#include <QUrl>

#include <hbm/HumanBodyModel.h>
#include <hbm/EnvironmentModels.h>
#include "hbm/target.h"
#include "ModuleParameter.h"

namespace piper {

/** This class represents a Piper project, it contains :
 *  - hbm::HumanBodyModel
 *  - hbm::TargetList
 *  - hbm::EnvironmentModels
 *
 * @todo manage several target lists
 * @author Thomas Lemaire @date 2016
 */
class Project : public QObject
{
    Q_OBJECT

public:
    Project() {}

    /// @return the current hbm::HumanBodyModel
    hbm::HumanBodyModel& model() { return m_model; }
    hbm::EnvironmentModels& environment() { return m_env; }
    /// @return the current TargetList
    hbm::TargetList& target() { return m_target; }

    void clear();

    void read(std::string const& projectFile);
    void write(std::string const& projectFile);

    /// Replace the current target list with the one stored in \a targetFile
    void loadTarget(std::string const& targetFile);
    void saveTarget(std::string const& targetFile);

    void loadModel(std::string const& modelFile);
//	void saveModel(std::string const& modelFile);

    void importModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit);
    void exportModel(std::string const& directory);

    void setBodyDimDBFileName(std::string filename) { m_bodyDimDBFileName = filename; }

private:

    hbm::HumanBodyModel m_model;
    hbm::EnvironmentModels m_env;
    hbm::TargetList m_target;
    std::string m_bodyDimDBFileName;
    ModuleParameter m_moduleParameter;

    //xmlvalidation
    void validateXml(std::string const& file, std::string const& dtd);

    void addenvModel(std::string const& name, std::string const& envmodelFile, std::string const& formatrulesFile, std::string const& lengthUnit);

};

}
