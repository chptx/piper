#include "EnvironmentModel.h"

#include "ParserModelFile.h"

namespace piper { 
	namespace hbm {

		EnvironmentModel::EnvironmentModel( std::string const& name, std::string const& file, 
            std::string const& formatrulesFile, units::Length lengthUnit) {
				parser::ParserModelFile* p = new parser::ParserModelFile( formatrulesFile);
				m_envmodel.parse( p, file, PARSER_OPTION::MESH_ONLY);
                // gather elemendef of 3D elements and delete it
                Elements3D const& e3d = m_envmodel.getElements3D();
                std::vector<ElemDef> env2d, elem3d;
                for (Elements3D::const_iterator it = e3d.begin(); it != e3d.end(); it++) {
                    elem3d.push_back(it->get()->get());
                }
                VId vide3d = e3d.listId();
                for (Id& cur : vide3d)
                    m_envmodel.deleteComponent<Element3D>(cur);
                VId vidge3d = m_envmodel.getGroupElements3D().listId();
                for (Id& cur : vidge3d)
                    m_envmodel.deleteComponent<GroupElements3D>(cur);
                //extract 2D elements
                env2d = Element3D::extractElement2DfromElement3Ddefinition(elem3d);
                //  add 2D elements if not already defineds
                Elements2D const& e2d = m_envmodel.getElements2D();
                std::vector<ElemDef> elem2d, env2d_ok;
                for (Elements2D::const_iterator it = e2d.begin(); it != e2d.end(); it++) {
                    elem2d.push_back(it->get()->get());
                }
                std::sort(elem2d.begin(), elem2d.end(), OrderElemDef());
                std::sort(env2d.begin(), env2d.end(), OrderElemDef());
                std::set_difference(env2d.begin(), env2d.end(), elem2d.begin(), elem2d.end(), back_inserter(env2d_ok), OrderElemDef());
                //add 2D elements
                for (ElemDef &cur : env2d_ok) {
                    Element2DPtr e2d = std::make_shared<Element2D>();
                    e2d.get()->set(cur);
                    m_envmodel.set<Element2D>(e2d);
                }
                //delee free nodes
                VId freenodevid = m_envmodel.freenodes();
                for (auto const& cur : freenodevid)
                    m_envmodel.deleteComponent<Node>(cur);
                //update vtk representation
                m_envmodel.getFEModelVTK()->setMesh(m_envmodel);
				m_file=file;
				m_name = name;		
                m_lengthUnit = lengthUnit;
				m_sourceFormat = formatrulesFile;
                delete p;
		}

		void EnvironmentModel::clear() {
			m_envmodel.clear();
			m_name.clear();
			m_file.clear();
            m_lengthUnit = units::LengthUnit::defaultUnit();
		}

        void EnvironmentModel::scaleLength(units::Length targetunit) {
            if (m_lengthUnit == targetunit)
                return;
            VId::const_iterator itn;
            VId const& vid = m_envmodel.getNodes().listId();
            for (itn = vid.begin(); itn != vid.end(); ++itn)
                units::convert(m_lengthUnit, targetunit, m_envmodel.get<Node>(*itn)->get());
            m_lengthUnit = targetunit;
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
