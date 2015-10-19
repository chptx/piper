#ifndef PIPER_HBM_ENVMODEL_H
#define PIPER_HBM_ENVMODEL_H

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

#include "FEModel.h"

namespace piper {
namespace hbm {
	namespace parser {
		class ParserModelFile;
	}

/**
* @brief A EnvironmentModel.
*
* Container for a FEModel with only nodes ad elements that defines an environement FE model
*
* @author Erwan Jolivet @date 2015
*/
class HBM_EXPORT EnvironmentModel {
public:

	/*!
	*  \brief Constructor
	*
	*  Constructor of EnvironmentModel
	*
	*/
	EnvironmentModel() {};
	/*!
	*  \brief Constructor
	*
	*  Constructor of EnvironmentModel
	*  \param name: name of the environment
	*  \param file: FE main file of the environemen model
	*  \param formatrulesFile: format rule file to parse the environement model
	*  \param lengthUnit: unit for length {'mm','cm','dm','m'}
	*
	*/
	EnvironmentModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& lengthUnit);

	/*!
	*  \brief 
	*
	*  return the FEmodel of the environement
	*
	*/
	FEModel const& envmodel() const { return m_envmodel; };
	/*!
	*  \brief
	*
	*  return the name of the environement
	*
	*/
	std::string const& name() const { return m_name; };
	/*!
	*  \brief
	*
	*  return absolute path of the main FE file of the environement
	*
	*  \param originpath: path of the piper model
	*
	*/
	std::string const file(std::string const& originpath) const;
	std::string const file() const { return m_file; }
	/*!
	*  \brief
	*
	*  return the length unit of the environement
	*
	*/
	std::string const& lengthUnit() const { return m_lengthUnit; };
	/*!
	*  \brief
	*
	*  change coordinates of node of the environement model according to the target lenght unit
	*
	*  \param targetunit: target lenght unit
	*
	*/
	void scaleLength(std::string const& targetunit);
	/*!
	*  \brief
	*
	*  return absolute path of the format rule file
	*
	*  \param originpath: path of the piper model
	*
	*/
	std::string sourceFormat(std::string const& originpath) const;

	void clear();
	/*!
	*  \brief
	*
	*  define absolute path from relative path 
	*
	*  \param originpath: path of the piper model
	*
	*/
	static  std::string absolutePath(std::string const& path, std::string const& originpath);

private:
	FEModel m_envmodel;
	std::string m_name;
	std::string m_file;
	std::string m_lengthUnit;
	std::string m_sourceFormat;

};



}
}

#endif