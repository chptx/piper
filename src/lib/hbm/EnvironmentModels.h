#ifndef PIPER_HBM_ENVMODELS_H
#define PIPER_HBM_ENVMODELS_H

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
#include <map>

#include "EnvironmentModel.h"
#include "Metadata.h"


namespace piper {
namespace hbm {

class HBM_EXPORT EnvironmentModels {
	typedef std::map<std::string, EnvironmentModel*> MapEnvironmentModel;
public:

	EnvironmentModels() {};
	~EnvironmentModels();

	void clear();
	void deleteEnvironmentModel( std::string const& name);
	bool isExistingName( std::string const& name) const;
	int getNumberenvironment() const {return m_models.size()-1;};
	std::vector<std::string> getListNames() const;
	bool addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& lengthUnit);
	bool addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& lengthUnit, std::string const& lengthUnithbm);

	EnvironmentModel const& getEnvironmentModel( std::string const& name) const;

	void writeEnvironmentModelMetadata(const std::string& filemetadata, std::string const& modelpath);
	void read( const std::string& filemetadata, std::string const& modelpath);

private:
	MapEnvironmentModel m_models;
};

}
}

#endif