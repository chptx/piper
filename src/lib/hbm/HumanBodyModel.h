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
    HumanBodyModel(std::string const& file);

    /// clear the model, metadata and fem
    void clear();

    bool empty();



    /// clear the model and set it from the new source
    void setSource(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit);

    /// read model from @param file
    void read(std::string const& file);

	/// read environment model 
	void setSourceEnv(std::string const& file);


    Metadata& metadata() {return m_metadata;}
    Metadata const& metadata() const {return m_metadata;}
    FEModel& fem() {return m_fem;}
    FEModel const& fem() const {return m_fem;}
    FEModel const& env() const {return m_env;}

    /// write the current model to @param file
    void write(std::string const& file);

    /// export the current model to @param directory
    void exportModel(std::string const& directory, std::vector<std::string> const& msg = std::vector<std::string>());

private:

    Metadata m_metadata;
    FEModel m_fem;
	FEModel m_env;
};

}
}
#endif // PIPER_HBM_HUMANBODYMODEL_H
