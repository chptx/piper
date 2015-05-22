#ifndef PIPER_HBM_HUMANBODYMODEL_H
#define PIPER_HBM_HUMANBODYMODEL_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <string>

#include "Metadata.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

/**
 * @brief The HumanBodyModel class is composed of Metadata and FEmodel.
 *
 * @author Thomas Lemaire @date 2015
 * \ingroup libhbm
 */
class HBM_EXPORT HumanBodyModel {
public:

    HumanBodyModel();
    HumanBodyModel(FE_FORMAT sourceFormat, std::string const& sourceModelFile);
    HumanBodyModel(std::string const& rulesFile, std::string const& sourceModelFile);
    HumanBodyModel(std::string const& file);

    /// clear the model, metadata and fem
    void clear();

    bool empty();

    /// clear the model and set it from the new source
    void setSource(FE_FORMAT sourceFormat, std::string const& sourceModelFile);

    /// clear the model and set it from the new source
    void setSource(std::string const& rulesFile, std::string const& sourceModelFile);

    /// read model from @param file
    void read(std::string const& file);

    Metadata& metadata() {return m_metadata;}
    Metadata const& metadata() const {return m_metadata;}
    FEModel& fem() {return m_fem;}
    FEModel const& fem() const {return m_fem;}


    /// write the current model to @param file
    void write(std::string const& file);

    /// export the current model to @param directory
    void exportModel(std::string const& directory);
    void exportModel(std::string const& directory, std::vector<std::string> const& msg);

private:

    Metadata m_metadata;
    FEModel m_fem;

};

}
}
#endif // PIPER_HBM_HUMANBODYMODEL_H
