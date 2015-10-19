#include "EnvironmentModel.h"

#include "ParserModelFile.h"

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>

namespace piper { 
	namespace hbm {

		EnvironmentModel::EnvironmentModel( std::string const& name, std::string const& file, 
			std::string const& formatrulesFile, std::string const& lengthUnit) {
				parser::ParserModelFile* p = new parser::ParserModelFile( formatrulesFile);
				m_file=file;
				m_name = name;
				m_envmodel.parse( p, file, false, name);
				m_lengthUnit = lengthUnit;
				m_sourceFormat = formatrulesFile;
		}

		void EnvironmentModel::clear() {
			m_envmodel.clear();
			m_name.clear();
			m_file.clear();
		}

		void EnvironmentModel::scaleLength(std::string const& targetunit) {
			if (targetunit != m_lengthUnit) {
				double raptarget, rapenv;
				if (targetunit == "mm")
					raptarget = 1;
				else if (targetunit == "cm")
					raptarget = 10;
				else if (targetunit == "dm")
					raptarget = 100;
				else if (targetunit == "m")
					raptarget = 1000;
				if (m_lengthUnit == "mm")
					rapenv = 1;
				else if (m_lengthUnit == "cm")
					rapenv = 10;
				else if (m_lengthUnit == "dm")
					rapenv = 100;
				else if (m_lengthUnit == "m")
					rapenv = 1000;
				double rap = rapenv / raptarget;
				VId::iterator itn;
				VId vid = m_envmodel.getNodes().listId();
				for (itn = vid.begin(); itn != vid.end(); ++itn) {
					m_envmodel.get<Node>(*itn)->get() *= rap;
				}
			}

		}

		std::string const EnvironmentModel::file(std::string const& originpath) const {
			return absolutePath(m_file, originpath);
		}

		std::string EnvironmentModel::sourceFormat(std::string const& originpath) const {
			return absolutePath(m_sourceFormat, originpath);
		}

		std::string EnvironmentModel::absolutePath(std::string const& inputpath, std::string const& originpath) {
			boost::filesystem::path path(inputpath);
			if (path.is_absolute())
				return inputpath;
			else {
				boost::filesystem::path absolutePath(originpath);
				absolutePath /= inputpath;
				return  absolutePath.string();
			}
		}

	}
}