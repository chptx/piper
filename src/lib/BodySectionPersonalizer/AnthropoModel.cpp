#include "AnthropoModel.h"

#include "version.h"
#include "hbm/HumanBodyModel.h"
#include "anatomyDB/query.h"

using namespace piper::hbm;

namespace piper
{
    namespace anthropometricmodel
    {
        AnthropoModel::AnthropoModel() : m_hbm(nullptr)
        {
            m_krigingInterface = std::make_shared<IntermediateTargetsInterface>();
        }

        AnthropoModel::AnthropoModel(piper::hbm::HumanBodyModel* hbmref, std::shared_ptr<IntermediateTargetsInterface> krigInterface)
            : m_hbm(hbmref)
            , m_krigingInterface(krigInterface)
            , m_optionscaling(OptionScaleSkeleton::NONE)
            , m_targetHeight(0.0)
            , m_controlpointset("")
        {
            m_krigingInterface->setRefHBM(m_hbm);
        }

        void AnthropoModel::setModel(piper::hbm::HumanBodyModel* hbmref) {
            m_hbm = hbmref;
            m_krigingInterface->setRefHBM(hbmref);
            resetModel();
        }

        void AnthropoModel::resetModel() {
            for (auto& comp : m_components) {
                comp.second->resetComponent();
            }
            m_krigingInterface->resetKrigingInterface();
            m_krigingInterface->sourcesReset();
        }


        void AnthropoModel::serialize(tinyxml2::XMLElement* element) const {
            tinyxml2::XMLElement* xmlAnthropoModel = element->GetDocument()->NewElement("anthropometricModel");
            element->InsertEndChild(xmlAnthropoModel);

            for (auto const& component : m_components) {
                if (component.second->type() == AnthropoComponentType::SEGMENT)
                    AnthropoComponentSerializeXml(component.second, xmlAnthropoModel);
            }
            for (auto const& component : m_components) {
                if (component.second->type() == AnthropoComponentType::SECTION)
                    AnthropoComponentSerializeXml(component.second, xmlAnthropoModel);
            }
            for (auto const& component : m_bodydimension)
                AnthropoComponentSerializeXml(component.second, xmlAnthropoModel);

            if (m_roots.size() > 0) {
                tinyxml2::XMLElement* xmlTree = element->GetDocument()->NewElement("anthropoTree");
                xmlAnthropoModel->InsertEndChild(xmlTree);
                for (auto const& root : m_roots) {
                    m_components.at(root)->serializeXmlNode(xmlTree);
                }
            }
        }

        void AnthropoModel::parseXml(tinyxml2::XMLElement* parentElement, AnthropoModel& anthropomodel) {
            clearAnthropoModel();
            if (parentElement->FirstChildElement("anthropometricModel") == nullptr)
                return;

            const tinyxml2::XMLElement* xmlAnthropoComponent = parentElement->FirstChildElement("anthropometricModel")->FirstChildElement("anthropoComponent");
            while (xmlAnthropoComponent != nullptr) {
                std::string type = xmlAnthropoComponent->Attribute("type");
                std::string name = xmlAnthropoComponent->FirstChildElement("name")->GetText();
                std::shared_ptr<AbstractAnthropoComponent> component = addAnthropoComponent(type, name);
                component->parseXml(xmlAnthropoComponent, anthropomodel);
                xmlAnthropoComponent = xmlAnthropoComponent->NextSiblingElement("anthropoComponent");
            }

            if (parentElement->FirstChildElement("anthropometricModel")->FirstChildElement("anthropoTree") != nullptr) {
                const tinyxml2::XMLElement* xmlNode = parentElement->FirstChildElement("anthropometricModel")->FirstChildElement("anthropoTree")->FirstChildElement("node");
                while (xmlNode != nullptr) {
                    std::string compname = xmlNode->FirstChildElement("name")->GetText();
                    m_roots.insert(compname);
                    anthropomodel.getAnthropoComponent(xmlNode->FirstChildElement("name")->GetText())->parseXmlNode(xmlNode, anthropomodel);
                    xmlNode = xmlNode->NextSiblingElement("node");
                }
            }

            std::stringstream ss;
            ss << "Error while importing Anthropometric Model file: " << std::endl;
            bool spyerror = false;

            // check if body dimensions refer to existing anthropo component 
            if (m_bodydimension.size() > 0) {
                std::map<std::string, std::vector<std::string>> missingcomp;
                std::map<std::string, std::vector<std::string>> wrongtype;
                std::map<std::string, std::string> missingrefcomp;
                for (auto const& cur : m_bodydimension) {
                    std::map<AbstractAnthropoComponentNode*, double> const& comp = cur.second->getAnthropoComponent();
                    std::string compref = cur.second->getReferenceAnthropoComponent();
                    AnthropoDimensionType type = cur.second->getType();
            if (!compref.empty() && m_bodysection.find(compref) == m_bodysection.end() &&
                        m_bodysegment.find(compref) == m_bodysegment.end())
                        missingrefcomp[cur.first] = compref;
            if (!compref.empty() && (type == AnthropoDimensionType::SEGMENT_LENGTH || type == AnthropoDimensionType::SEGMENT_MULTILENGTH)
                        && m_bodysection.find(compref) != m_bodysection.end())
                        wrongtype[cur.first].push_back(compref);
            else if (!compref.empty() && (type != AnthropoDimensionType::SEGMENT_LENGTH && type != AnthropoDimensionType::SEGMENT_MULTILENGTH)
                        && m_bodysegment.find(compref) != m_bodysegment.end())
                        wrongtype[cur.first].push_back(compref);
                    if (comp.size() > 0) {
                        for (auto const& curcomp : comp) {
                            if (m_bodysection.find(curcomp.first->name()) == m_bodysection.end() &&
                                m_bodysegment.find(curcomp.first->name()) == m_bodysegment.end())
                                missingcomp[cur.first].push_back(curcomp.first->name());
                    if (!compref.empty() &&  (type == AnthropoDimensionType::SEGMENT_LENGTH || type == AnthropoDimensionType::SEGMENT_MULTILENGTH) &&
                                m_bodysection.find(compref) != m_bodysection.end())
                                wrongtype[cur.first].push_back(curcomp.first->name());
                    else if (!compref.empty() &&  (type != AnthropoDimensionType::SEGMENT_LENGTH && type != AnthropoDimensionType::SEGMENT_MULTILENGTH) &&
                                m_bodysegment.find(compref) != m_bodysegment.end())
                                wrongtype[cur.first].push_back(curcomp.first->name());
                        }
                    }
                }
                if (wrongtype.size() > 0) {
                    spyerror = true;
                    for (auto const& cur : wrongtype) {
                        for (auto const& curcomp : cur.second)
                            ss << "Type of Anthropometric component " << curcomp << "is not compatible with type of " << cur.first << " body dimensions." << std::endl;
                    }
                }
                if (missingrefcomp.size() > 0) {
                    spyerror = true;
                    for (auto const& cur : missingrefcomp) {
                        ss << "Anthropometric component " << cur.second << "for body dimension " << cur.first << " is not defined" << std::endl;
                    }
                }
                if (missingcomp.size() > 0) {
                    spyerror = true;
                    for (auto const& cur : missingcomp) {
                        for (auto const& curcomp : cur.second)
                            ss << "Anthropometric component " << curcomp << "for body dimension " << cur.first << " is not defined" << std::endl;
                    }
                }
            }
            if (spyerror) {
                clearAnthropoModel();
                throw std::runtime_error(ss.str());
            }
        }

        void AnthropoModel::write(std::string const& file) {
            // build tinyxml document
            tinyxml2::XMLDocument xmlDocument;

            xmlDocument.InsertEndChild(xmlDocument.NewDeclaration());
            //    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"target.dtd\""));

            tinyxml2::XMLElement* xmlTarget = xmlDocument.NewElement("piper-anthropometricModel");
            std::ostringstream version;
            version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << "." << PIPER_VERSION_PATCH;
            xmlTarget->SetAttribute("version", version.str().c_str());
            xmlDocument.InsertEndChild(xmlTarget);

            serialize(xmlDocument.RootElement());

            // write tinyxml document
            xmlDocument.SaveFile(file.c_str());
            if (xmlDocument.Error()) {
                std::stringstream ss;
                ss << "Error while saving Anthropometric Model file: " << file << std::endl;
                if (xmlDocument.ErrorName())    ss << xmlDocument.ErrorName() << std::endl;
                if (xmlDocument.GetErrorStr1()) ss << xmlDocument.GetErrorStr1() << std::endl;
                if (xmlDocument.GetErrorStr2()) ss << xmlDocument.GetErrorStr2() << std::endl;
                throw std::runtime_error(ss.str());
            }
        }

        void AnthropoModel::read(std::string const& file) {
            clearAnthropoModel();
            tinyxml2::XMLDocument model;
            model.LoadFile(file.c_str());
            if (model.Error()) {
                std::stringstream str;
                str << "Failed to load Anthropometric Model file: " << file << std::endl;
                if (model.ErrorName())	    str << model.ErrorName() << std::endl;
                if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
                if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
                throw std::runtime_error(str.str().c_str());
            }
            parseXml(model.RootElement(), *this);
            check();
        }

        void AnthropoModel::check()
        {
            for (auto & cur : m_components) {
                if (!cur.second->checkComponentDimensions()) {
                    std::stringstream str;
                    str << "[FAILED]  Anthropometric component " << cur.second->name() << " is over constrained." << std::endl;
                    throw std::runtime_error(str.str().c_str());
                    clearAnthropoModel();
                    return;
                }
            }
            if (m_hbm != nullptr) {
            std::stringstream ss;
            ss << "Error while checking the Anthropometric Model: " << std::endl;
            bool spyerror = false;

            // for each section & segment, check metadata, check also component overconstrained
            for (auto & cur : m_components) {
                cur.second->checkmetadata(m_hbm);            
            }
                for (auto & cur : m_bodydimension)
                    cur.second->checkmetadata(m_hbm);
            }
        }

        std::shared_ptr<AbstractAnthropoComponent> AnthropoModel::addAnthropoComponent(std::string const& type, std::string const& name) {
            AnthropoComponentType comptype = AbstractAnthropoComponent::AnthropoComponentTypefromString(type);
            if (comptype == AnthropoComponentType::SEGMENT) {
                m_components.insert(std::pair<std::string, std::shared_ptr<AnthropoBodySegment>>(name, std::shared_ptr<AnthropoBodySegment>(new AnthropoBodySegment())));
                m_bodysegment.insert(name);
                return m_components[name];
            }
            else if (comptype == AnthropoComponentType::SECTION) {
                m_components.insert(std::pair<std::string, std::shared_ptr<AnthropoBodySection>>(name, std::shared_ptr<AnthropoBodySection>(new AnthropoBodySection())));
                m_bodysection.insert(name);
                return m_components[name];
            }
            else if (comptype == AnthropoComponentType::DIMENSION) {
                m_bodydimension.insert(std::pair<std::string, std::shared_ptr<AnthropoBodyDimension>>(name, std::shared_ptr<AnthropoBodyDimension>(new AnthropoBodyDimension())));
                return m_bodydimension[name];
            }
            else
                return nullptr;
        }

        void AnthropoModel::clearAnthropoModel() {
            m_bodysection.clear();
            m_bodydimension.clear();
            m_bodysegment.clear();
            m_components.clear();
            m_roots.clear();
            m_krigingInterface->resetKrigingInterface();
            m_krigingInterface->sourcesReset();
        }

        std::set<std::string> const& AnthropoModel::listAnthropoBodySegment() const {
            return m_bodysegment;
        }

        bool AnthropoModel::hasAnthropoComponent(std::string const& name) const {
            return (m_components.find(name) != m_components.end());
        }

        AbstractAnthropoComponentNode* AnthropoModel::getAnthropoComponent(std::string const& compname) {
            if (m_components.find(compname) != m_components.end())
                return m_components.at(compname).get();
            else
                throw std::runtime_error("Unknown body component: " + compname);
        }

        AbstractAnthropoComponentNode const*const AnthropoModel::getAnthropoComponent(std::string const& compname) const {
            if (m_components.find(compname) != m_components.end())
                return m_components.at(compname).get();
            else
                throw std::runtime_error("Unknown body component: " + compname);
        }

        bool AnthropoModel::hasAnthropoBodySegment(std::string const& name) const {
            return (m_bodysegment.find(name) != m_bodysegment.end());
        }

        AnthropoBodySegment* AnthropoModel::getAnthropoBodySegment(std::string const& name) {
            if (m_bodysegment.find(name) != m_bodysegment.end())
                return dynamic_cast<AnthropoBodySegment*>(m_components.at(name).get());
            else
                throw std::runtime_error("Unknown body segment: " + name);
        }

        AnthropoBodySegment const*const AnthropoModel::getAnthropoBodySegment(std::string const& name) const {
            if (m_bodysegment.find(name) != m_bodysegment.end())
                return dynamic_cast<AnthropoBodySegment const*>(m_components.at(name).get());
            else
                throw std::runtime_error("Unknown body segment: " + name);
        }


        std::set<std::string> const& AnthropoModel::listAnthropoBodySection() const {
            return m_bodysection;
        }

        bool AnthropoModel::hasAnthropoBodySection(std::string const& name) const {
            return (m_bodysection.find(name) != m_bodysection.end());
        }


        AnthropoBodySection* AnthropoModel::getAnthropoBodySection(std::string const& name) {
            if (m_bodysection.find(name) != m_bodysection.end())
                return dynamic_cast<AnthropoBodySection*>(m_components.at(name).get());
            else
                throw std::runtime_error("Unknown body section: " + name);
        }


        AnthropoBodySection const*const AnthropoModel::getAnthropoBodySection(std::string const& name) const {
            if (m_bodysection.find(name) != m_bodysection.end())
                return dynamic_cast<AnthropoBodySection const*>(m_components.at(name).get());
            else
                throw std::runtime_error("Unknown body section: " + name);
        }


        std::set<std::string> AnthropoModel::listAnthropoBodyDimension() const {
            std::set<std::string> list;
            for (auto const& cur : m_bodydimension)
                list.insert(cur.first);
            return list;
        }
        bool AnthropoModel::hasAnthropoBodyDimension(std::string const& name) const {
            return (m_bodydimension.find(name) != m_bodydimension.end());
        }


        AnthropoBodyDimension* AnthropoModel::getAnthropoBodyDimension(std::string const& name) {
            if (m_bodydimension.find(name) != m_bodydimension.end())
                return m_bodydimension.at(name).get();
            else
                throw std::runtime_error("Unknown body section: " + name);
        }


        AnthropoBodyDimension const*const AnthropoModel::getAnthropoBodyDimension(std::string const& name) const {
            if (m_bodydimension.find(name) != m_bodydimension.end())
                return m_bodydimension.at(name).get();
            else
                throw std::runtime_error("Unknown body section: " + name);
        }

        bool AnthropoModel::isSegmentDimensionType(AnthropoDimensionType const& type) {
            std::string type_str = AnthropoDimensionType_str[(unsigned int)type];
            if (type_str.substr(0, 7) == "SECTION")
                return false;
            return true;
        }

        void AnthropoModel::setOptionScaleSkeleton(OptionScaleSkeleton const& option) {
            m_optionscaling = option;
            //check again to see if height metadata is defined
            if (m_optionscaling != OptionScaleSkeleton::NONE)
            if (m_hbm->metadata().anthropometry().height.value() == 0.0)
                m_optionscaling = OptionScaleSkeleton::NONE;
        }

        OptionScaleSkeleton const& AnthropoModel::getOptionScaleSkeleton() const {
            return m_optionscaling;
        }

        void AnthropoModel::setTargetHeight(double const& value) {
            m_targetHeight = value;
        }

        double const& AnthropoModel::getTargetHeight() const {
            return m_targetHeight;
        }

        void AnthropoModel::newAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname) {
            switch (comptype) {
            case AnthropoComponentType::SEGMENT: {
                m_components[compname] = std::shared_ptr<AnthropoBodySegment>(new AnthropoBodySegment());
                m_components[compname]->setName(compname);
                m_bodysegment.insert(compname);
                m_roots.insert(compname);
                break;
            }
            case AnthropoComponentType::SECTION: {
                m_components[compname] = std::shared_ptr<AnthropoBodySection>(new AnthropoBodySection());
                m_components[compname]->setName(compname);
                m_bodysection.insert(compname);
                m_roots.insert(compname);
                break;
            }
            default: { //AnthropoComponentType::DIMENSION
                         m_bodydimension[compname] = std::shared_ptr<AnthropoBodyDimension>(new AnthropoBodyDimension());
                         m_bodydimension[compname]->setName(compname);
                         break;
            }
            }
        }

        void AnthropoModel::deleteAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname, bool const& children) {
            if (comptype != AnthropoComponentType::DIMENSION) {
                if (m_bodysegment.find(compname) != m_bodysegment.end() ||
                    m_bodysection.find(compname) != m_bodysection.end()) 
                {
                    for (auto & cur : m_bodydimension) {
                        cur.second->removeAnthropoComponent(compname);
                        if (cur.second->getReferenceAnthropoComponent() == compname)
                            cur.second->removeReferenceAnthropoComponent();
                    }
                    // delete children if required
                    if (children) {
                        for (auto & child : m_components[compname]->getChildren()) {
                            deleteAnthropoComponent(child->type(), child->name(), true);
                        }
                    }
                    else {
                        for (auto & child : m_components[compname]->getChildren()) {
                            child->removeParent();
                            m_roots.insert(child->name());
                        }
                    }
                    m_components[compname]->removeParent();
                                                                 if (m_roots.find(compname) != m_roots.end())
                                                                     m_roots.erase(compname);
                                                                 m_components.erase(compname);
                    if (comptype == AnthropoComponentType::SEGMENT)
                        m_bodysegment.erase(compname);
                    else
                        m_bodysection.erase(compname);
                }
            }
            else  
            { //AnthropoComponentType::DIMENSION
                if (m_bodydimension.find(compname) != m_bodydimension.end()) 
                {
                    m_bodydimension.erase(compname);
                }
            }
        }

        void AnthropoModel::renameAnthropoComponent(AnthropoComponentType const& comptype, std::string const& oldname, std::string const& newname) {
            if (comptype != AnthropoComponentType::DIMENSION) {
                if (m_components.find(newname) != m_components.end())
                    return;
                if (m_components.find(oldname) != m_components.end()) {
            //std::cout << "oldname " << getAnthropoComponent(oldname) << std::endl;
                    std::swap(m_components[newname], m_components.find(oldname)->second);
            //std::cout << "newname " << getAnthropoComponent(newname) << std::endl;
                    m_components[newname]->setName(newname);
                    //m_components[newname] = m_components[oldname];
                    m_components.erase(oldname);
            //std::cout << "newname " << getAnthropoComponent(newname)->name() << std::endl;
                }
                else return;
                for (auto const& cur : m_roots)
            //std::cout << "m_roots " << cur << std::endl;
                if (m_roots.find(oldname) != m_roots.end()) {
            //std::cout << "insert " << getAnthropoComponent(newname)->name() << std::endl;
                    m_roots.erase(oldname);
                    m_roots.insert(newname);
                }
            }

            switch (comptype) {
            case AnthropoComponentType::SEGMENT: {
                m_bodysegment.erase(oldname);
                m_bodysegment.insert(newname);
                break;
            }
            case AnthropoComponentType::SECTION: {
                m_bodysection.erase(oldname);
                m_bodysection.insert(newname);
                break;
            }
            default: { //AnthropoComponentType::DIMENSION
                if (m_bodydimension.find(newname) != m_bodydimension.end())
                    break;
                if (m_bodydimension.find(oldname) == m_bodydimension.end())
                    break;
                else {
                    std::swap(m_bodydimension[newname], m_bodydimension.find(oldname)->second);
                    m_bodydimension[newname]->setName(newname);
                    //m_bodydimension[newname] = m_bodydimension[oldname];
                    m_bodydimension.erase(oldname);
                }
                break;
            }

            }
        }

        std::string const& AnthropoModel::getHeightcontrolPointSet() const {
            return m_controlpointset;
        }

        void AnthropoModel::setHeightcontrolPoints(std::string const& name) {
            if (m_hbm->metadata().hasInteractionControlPoint(name))
                m_controlpointset = name;
            else
                m_controlpointset = "";
            defineHeightcontrolPoints();
        }

        void AnthropoModel::setScalingRelative(bool const& truefalse) {
            for (auto & dim : m_bodydimension) {
                dim.second.get()->setScalingRelative(truefalse);
            }
        }


        void AnthropoModel::defineHeightcontrolPoints() {
            m_controlpointsHeight_source.clear();
            if (m_hbm->metadata().hasInteractionControlPoint(m_controlpointset)) {
                m_hbm->metadata().interactionControlPoint(m_controlpointset, m_controlpointset)->getCoordControlPoint(m_hbm->fem(), m_controlpointsHeight_source);
                m_controlpointsHeight_target = m_controlpointsHeight_source;
            }
            else {
                m_controlpointsHeight_source.clear();
                m_controlpointsHeight_target.clear();
            }
        }

        void AnthropoModel::getControlPoints(piper::hbm::VCoord& controlPointsSource, piper::hbm::VCoord& controlPointsTarget, unsigned int allowedCompTypes) {
            controlPointsSource.clear();
            controlPointsTarget.clear();

            for (auto const& curdim : m_bodydimension) {
                std::map<AbstractAnthropoComponentNode*, double> const& components = curdim.second->getAnthropoComponent();
                for (auto const& curcomp : components) {
                    if (curcomp.first->isDefined() && ((curcomp.first->type() & allowedCompTypes) != 0))
                    {
                        Eigen::Matrix3Xd const& cursource = curcomp.first->getComponentControlPoints(m_hbm);
                        for (int n = 0; n < cursource.cols(); n++)
                            controlPointsSource.push_back(hbm::Coord(cursource.col(n)(0), cursource.col(n)(1), cursource.col(n)(2)));
                        Eigen::Matrix3Xd const& curtarget = curcomp.first->getComponentControlPointsTarget(m_hbm);
                        for (int n = 0; n < curtarget.cols(); n++)
                            controlPointsTarget.push_back(hbm::Coord(curtarget.col(n)(0), curtarget.col(n)(1), curtarget.col(n)(2)));
                    }
                }
            }
        }

        void AnthropoModel::getControlPoints(InteractionControlPointSet& controlPointsSource, InteractionControlPointSet& controlPointsTarget, unsigned int allowedCompTypes) 
        {
            controlPointsSource.setControlPointRole(InteractionControlPointSet::ControlPointRole::CONTROLPOINT_SOURCE);
            controlPointsTarget.setControlPointRole(InteractionControlPointSet::ControlPointRole::CONTROLPOINT_TARGET);
            for (auto const& curdim : m_bodydimension) {
                std::map<AbstractAnthropoComponentNode*, double> const& components = curdim.second->getAnthropoComponent();
                for (auto const& curcomp : components) {
                    if (curcomp.first->isDefined() && ((curcomp.first->type() & allowedCompTypes) != 0))
                    {
                        Eigen::Matrix3Xd const& cursource = curcomp.first->getComponentControlPoints(m_hbm);
                        Eigen::Matrix3Xd const& curtarget = curcomp.first->getComponentControlPointsTarget(m_hbm);
                        if (cursource.cols() == curtarget.cols())
                        {
                            InteractionControlPoint subsetSource, subsetTarget;
                            subsetSource.setName(curcomp.first->name());
                            subsetSource.setAssociation(curcomp.first->getControlPointParameter(AnthropoComponentParam::USE_BONE),
                                curcomp.first->getControlPointParameter(AnthropoComponentParam::USE_SKIN));
                            subsetTarget.setName(curcomp.first->name());
                            subsetTarget.setAssociation(curcomp.first->getControlPointParameter(AnthropoComponentParam::USE_BONE),
                                curcomp.first->getControlPointParameter(AnthropoComponentParam::USE_SKIN));

                            VCoord &cpsSource = subsetSource.getControlPt3dCont();
                            for (int n = 0; n < cursource.cols(); n++)
                                cpsSource.push_back(hbm::Coord(cursource.col(n)(0), cursource.col(n)(1), cursource.col(n)(2)));

                            VCoord &cpsTarget = subsetTarget.getControlPt3dCont();
                            for (int n = 0; n < curtarget.cols(); n++)
                                cpsTarget.push_back(hbm::Coord(curtarget.col(n)(0), curtarget.col(n)(1), curtarget.col(n)(2)));

                            subsetSource.setGlobalWeight(m_globalNugget);
                            subsetTarget.setGlobalWeight(m_globalNugget);
                            controlPointsSource.addControlPointSubset(subsetSource);
                            controlPointsTarget.addControlPointSubset(subsetTarget);
                        }
                    }
                }
            }
        }

        void AnthropoModel::setLandmarksTarget(std::list<hbm::LandmarkTarget> const& landtargets) {
            // replace landname by metadata landname
            std::map<std::string, piper::hbm::Coord> landtarget;
            for (auto const& cur : landtargets) {
                hbm::LandmarkTarget::ValueType coordval = cur.value();
                if (coordval.size() != 3) {
                    std::stringstream str;
                    str << "[FAILED] Set target landmarks for segment: " << std::endl;
                    str << "Target coordinates for landmark " << cur.landmark << " is incomplete." << endl;
                    throw std::runtime_error(str.str().c_str());
                    return;
                }
                Coord coord(coordval[0], coordval[1], coordval[2]);

                std::vector<std::string> syn;
                if (anatomydb::isLandmark(cur.landmark))
                    syn = anatomydb::getSynonymList(cur.landmark);
                else
                    syn.push_back(cur.landmark);
                for (auto const& cursyn : syn) {
                    if (m_hbm->metadata().hasLandmark(cursyn)) {
                        landtarget[cursyn] = coord;
                        break;
                    }
                }
            }

            for (auto & comp : m_components) {
                if (!comp.second->setLandmarksTarget(landtarget)) {
                    std::stringstream str;
                    str << "[FAILED] Set target landmarks for segment: " << std::endl;
                    str << "Missing landmarks target to fully describe the segment " << comp.first << "." << endl;
                    throw std::runtime_error(str.str().c_str());
                    return;
                }
            }
        }


        std::list<std::string> AnthropoModel::listComponents() const {
            std::list<std::string> list;
            for (auto const& cur : m_components)
                list.push_back(cur.first);
            return list;
        }

        std::set<std::string> AnthropoModel::getRootComponentName() const {
            m_roots.clear();
            for (auto const & cur : m_components) {
                if (!cur.second->hasParent())
                    m_roots.insert(cur.second->name());
            }
            return m_roots;
        }

        void AnthropoModel::setGlobalNugget(double nugget)
        {
            if (nugget != m_globalNugget)
            {
                m_globalNugget = nugget;
                resetSources();
            }
        }

        void AnthropoModel::updateControlPoints()
        {
            if (!m_sourceCPsValid || !m_targetCPsValid)
            {
                InteractionControlPointSet controlPointsSource, controlPointsTarget;
                getControlPoints(controlPointsSource, controlPointsTarget);

                if (!m_sourceCPsValid)
                {
                    auto subsets = controlPointsSource.getAllSubsets();
                    for (auto subset : subsets)
                        subset.second.setGlobalWeight(m_globalNugget);
                    m_krigingInterface->setControlPoints(controlPointsSource, controlPointsTarget, m_minThresholdBones, m_minThresholdSkin);
                }
                else // only targets are invalid, set only those
                {
                    auto subsets = controlPointsTarget.getAllSubsets();
                    for (auto subset : subsets)
                        subset.second.setGlobalWeight(m_globalNugget);

                    m_krigingInterface->setTargetControlPoints(controlPointsTarget, m_minThresholdBones, m_minThresholdSkin);
                }
                m_sourceCPsValid = true;
                m_targetCPsValid = true;
            }
        }

        void AnthropoModel::setKrigingInterface(std::shared_ptr<IntermediateTargetsInterface> krigI)
        {
            if (krigI)
            {
                m_krigingInterface = krigI;
                resetSources();
            }
        }

        void AnthropoModel::clearTargetsValue() {
            std::set<std::string> const listdim = listAnthropoBodyDimension();
            for (auto const& dim : m_bodydimension) {
                dim.second->setTargetValue(-1);
            }
        }

        void AnthropoModel::resetTargets()
        {
            m_targetCPsValid = false;
            m_krigingInterface->resetKrigingInterface();
        }

        void AnthropoModel::resetSources()
        {
            m_sourceCPsValid = false;
            m_targetCPsValid = false;
            m_krigingInterface->sourcesReset();
        }
    }
}