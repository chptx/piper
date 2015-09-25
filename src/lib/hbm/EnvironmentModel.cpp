#include "EnvironmentModel.h"

#include "ParserModelFile.h"

namespace piper { 
	namespace hbm {

		EnvironmentModel::EnvironmentModel( std::string const& name, std::string const& file, 
			std::string const& formatrulesFile, std::string const& modelrulesFile) {
				parser::ParserModelFile* p = new parser::ParserModelFile( formatrulesFile, modelrulesFile);
				m_file=file;
				m_name = name;
				m_envmodel.parse( p, file, false, name);
		}

		void EnvironmentModel::clear() {
			m_envmodel.clear();
			m_name.clear();
			m_file.clear();
		}


	}
}