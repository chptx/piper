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

class HBM_EXPORT EnvironmentModel {
public:

	EnvironmentModel() {};
	EnvironmentModel( std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& modelrulesFile);

	FEModel const& envmodel() const {return m_envmodel;};
	std::string const& name() const {return m_name;};
	std::string const& file() const {return m_file;};



	void clear();


private:
	FEModel m_envmodel;
	std::string m_name;
	std::string m_file;

};



}
}

#endif