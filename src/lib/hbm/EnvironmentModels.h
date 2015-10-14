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

/**
* @brief A EnvironmentModels: Container for EnvironmentModel.
*
* Container for EnvironmentModel
*
* @author Erwan Jolivet @date 2015
*/
class HBM_EXPORT EnvironmentModels {
	typedef std::map<std::string, EnvironmentModel*> MapEnvironmentModel;
public:

	/*!
	*  \brief Constructor
	*
	*  Constructor of EnvironmentModels
	*
	*/
	EnvironmentModels() {};
	/*!
	*  \brief Destructor
	*
	*  Destructor of EnvironmentModels
	*
	*/
	~EnvironmentModels();

	void clear();
	/*!
	*  \brief
	*
	*  delete environement model identified by its name
	*
	*  \param name: name of the environement model to delete
	*
	*/
	void deleteEnvironmentModel(std::string const& name);
	/*!
	*  \brief
	*
	*  return true if environement model identified by name extists
	*
	*  \param name: name of the environement model
	*
	*/
	bool isExistingName(std::string const& name) const;
	/*!
	*  \brief
	*
	*  return the number of environement models in the container
	*
	*/
	int getNumberenvironment() const { return m_models.size() - 1; };
	/*!
	*  \brief list of environement model name
	*
	*  return vector of names 
	*
	*/
	std::vector<std::string> getListNames() const;
	/*!
	*  \brief add of environement mode
	*
	*  return vector of names
	*
	*/
	bool addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& lengthUnit);
	/*!
	*  \brief list of environement model name
	*
	* return true is model is added	
	*
	*  \param name: name of the environment
	*  \param file: FE main file of the environemen model
	*  \param formatrulesFile: format rule file to parse the environement model
	*  \param lengthUnit: unit for length {'mm','cm','dm','m'}	*
	*/
	bool addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& lengthUnit, std::string const& lengthUnithbm);

	/*!
	*  \brief get of environment model identified by its name
	*
	*  return reference to an environment model
	*
	*/
	EnvironmentModel& getEnvironmentModel( std::string const& name) const;

	/*!
	*  \brief write environement model
	*
	*  write environement model
	*
	*/
	void writeEnvironmentModelMetadata(const std::string& filemetadata, std::string const& modelpath);
	/*!
	*  \brief read environement model
	*
	*  read environement model
	*
	*/
	void read(const std::string& filemetadata, std::string const& modelpath);

private:
	MapEnvironmentModel m_models;
};

}
}

#endif