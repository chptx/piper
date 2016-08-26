#include "EnvironmentModel.h"

#include "ParserModelFile.h"

#include "units/units.h"

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>

namespace piper { 
	namespace hbm {

		EnvironmentModel::EnvironmentModel( std::string const& name, std::string const& file, 
            std::string const& formatrulesFile, units::Length lengthUnit) {
				parser::ParserModelFile* p = new parser::ParserModelFile( formatrulesFile);
				m_envmodel.parse( p, file, PARSER_OPTION::MESH_ONLY);

				m_file=file;
				m_name = name;		
                m_lengthUnit.setUnit(lengthUnit);
                if (piper::units::Length::cm == m_lengthUnit.getUnit())
                    std::cout << "check env unit ok" << std::endl;
				m_sourceFormat = formatrulesFile;
		}

		void EnvironmentModel::clear() {
			m_envmodel.clear();
			m_name.clear();
			m_file.clear();
            m_lengthUnit.setDefaultunit();
		}

        void EnvironmentModel::scaleLength(units::Length targetunit) {
            if (m_lengthUnit.getUnit()==targetunit)
                return;
            VId::const_iterator itn;
            VId const& vid = m_envmodel.getNodes().listId();
            for (itn = vid.begin(); itn != vid.end(); ++itn) {
                m_lengthUnit.convert(m_envmodel.get<Node>(*itn)->get(), targetunit);
                //units::convert(m_lengthUnit,targetunit, m_envmodel.get<Node>(*itn)->get());
			}
		}

		//std::string const EnvironmentModel::file(std::string const& originpath) const {
		//	return absolutePath(m_file, originpath);
		//}

		//std::string EnvironmentModel::sourceFormat(std::string const& originpath) const {
		//	return absolutePath(m_sourceFormat, originpath);
		//}

		std::string EnvironmentModel::sourceFormat() const {
			return m_sourceFormat;
		}


	}
}
