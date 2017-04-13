#include "AnthropoModel.h"

#include "version.h"
#include "hbm/HumanBodyModel.h"
#include "anatomyDB/query.h"

#include <vtkPointData.h>
#include <vtkKdTreePointLocator.h>
#include <vtkMath.h>
#include <vtkDataSetSurfaceFilter.h>

using namespace piper::hbm;

namespace piper
{
    namespace anthropometricmodel
    {

        AnthropoModel::AnthropoModel(piper::hbm::HumanBodyModel* hbmref)
            : m_hbm(hbmref)
            , m_optionscaling(OptionScaleSkeleton::NONE)
            , m_targetHeight(0.0)
            , m_controlpointset("")
        {}

        void AnthropoModel::setModel(piper::hbm::HumanBodyModel* hbmref) {
            m_hbm = hbmref;
            resetModel();
        }

        void AnthropoModel::resetKrigingInterface()
        {
            m_skinTransValid = false;
            m_bonesTransValid = false;
            m_decimationValid = false;
            m_nuggetsValid = false;
            m_skinAndBonesTargetPoints = NULL;
        }

        void AnthropoModel::sourcesReset()
        {
            m_skinAndBonesPointsSrc = NULL;
            m_sourceValidEuclidSkin = false;
            m_sourceValidEuclidBones = false;
            m_sourceValidGeodesic = false;
            resetKrigingInterface();
        }

        void AnthropoModel::resetModel() {
            for (auto& comp : m_components) {
                comp.second->resetComponent();
            }
            resetKrigingInterface();
            sourcesReset();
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
            m_skinSource.clear();
            m_skinTransformed.clear();
            m_bonesSource.clear();
            m_bonesTransformed.clear();
            resetKrigingInterface();
            sourcesReset();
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
                m_hbm->metadata().interactionControlPoint(m_controlpointset).getCoordControlPoint(m_hbm->fem(), m_controlpointsHeight_source);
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

        void AnthropoModel::clearTargetsValue() {
            std::set<std::string> const listdim = listAnthropoBodyDimension();
            for (auto const& dim : m_bodydimension) {
                dim.second->setTargetValue(-1);
            }
        }

#pragma region Topology Aware Kriging

        void AnthropoModel::setUseGeodesicSkin(bool usegeo)
        {
            if (usegeo != m_useGeodesicSkin)
            {
                m_useGeodesicSkin = usegeo;
                m_skinTransValid = false;
            }
        }

        double AnthropoModel::getNuggetBoneWeight()
        {
            return m_nuggetBoneWeight;
        }

        double AnthropoModel::getDecimationRadius()
        {
            return m_deciRadius;
        }

        double AnthropoModel::getDecimationDeviation()
        {
            return m_deciDeviation;
        }

        void AnthropoModel::setDecimationRadius(double radius)
        {
            if (radius != m_deciRadius)
            {
                m_deciRadius = radius;
                m_decimationValid = false;
                m_nuggetsValid = false;
            }
        }

        void AnthropoModel::setDecimationDeviation(double deviation)
        {
            if (deviation != m_deciRadius)
            {
                m_deciDeviation = deviation;
                m_decimationValid = false;
                m_nuggetsValid = false;
            }
        }

        void AnthropoModel::setNuggetBoneWeight(double weight)
        {
            if (weight >= 0 && weight <= 1)
            {
                m_nuggetBoneWeight = weight;
                m_nuggetsValid = false;
            }
        }

        void AnthropoModel::setNuggetScale(double scale)
        {
            if (m_nuggetScale != scale)
            {
                m_nuggetScale = scale;
                m_nuggetsValid = false;
            }
        }

        double AnthropoModel::getNuggetScale()
        {
            return m_nuggetScale;
        }

        void AnthropoModel::setUseDefaultNugget(bool useDefault)
        {
            m_useDefaultNugget = useDefault;
        }

        bool AnthropoModel::getUseDefaultNugget()
        {
            return m_useDefaultNugget;
        }


        void AnthropoModel::setGeoDistancePrecision(double precision)
        {
            if (precision != m_geodesicPrecision)
            {
                m_geodesicPrecision = precision;
                m_krigingGeodesic.SetGeodesicPrecision(precision);
            }
        }

        double AnthropoModel::getGeoDistancePrecision()
        {
            return m_geodesicPrecision;
        }

        void AnthropoModel::scaleSkin()
        {
            if (!m_skinTransValid)
            {
                vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
                initDeformation((unsigned int)AnthropoComponentType::SECTION, globalNugget, true, m_useGeodesicSkin ? skinMesh : NULL);
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
                if (m_skinAndBonesPointsSrc == NULL) // if its not null, m_skinSource must have already been created -> don't do it again
                {
                    m_skinSource.clear();
                    for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                    {
                        NodePtr n = std::make_shared<Node>(); // make a copy of the node so that we can re-index it
                        NodePtr nOrig = m_hbm->fem().getNodes().getEntity(nid->GetValue(i));
                        n->setCoord(nOrig->getCoordX(), nOrig->getCoordY(), nOrig->getCoordZ());
                        n->setId(i); // set the index == vtk index so that the it is ensured that the order of the nodes is the same in the mesh as in the m_source array
                        // we could get the nids directly from HBM, but we need to construct the VTK representation of skin anyway, so it doesn't matter which one we use
                        m_skinSource.setEntity(n);
                    }
                }
                m_skinTransformed.clear();
                m_skinTransformed.makeCopy(m_skinSource);
                if (m_useGeodesicSkin)
                {
                    m_krigingGeodesic.krigingDeformer->modelDebug = m_hbm->fem().getFEModelVTK()->getVTKMesh();
                    m_krigingGeodesic.applyDeformation(m_skinSource, &m_skinTransformed);
                }
                else
                    m_krigingEuclidSkin.applyDeformation(m_skinSource, &m_skinTransformed);
                m_skinTransValid = true;
            }
        }

        vtkSmartPointer<vtkPolyData> AnthropoModel::getScaledSkin()
        {
            vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
            vtkSmartPointer<vtkPolyData> skinMeshScaled = vtkSmartPointer<vtkPolyData>::New();
            skinMeshScaled->DeepCopy(skinMesh);
            for (NodePtr n : m_skinTransformed)
                skinMeshScaled->GetPoints()->SetPoint(n->getId(), n->getCoordX(), n->getCoordY(), n->getCoordZ());
            return skinMeshScaled;
        }

        void AnthropoModel::createNuggetMapSkin(vtkSmartPointer<vtkPolyData> skinMesh)
        {
            if ((vtkIdType)smartNuggets.size() >= skinMesh->GetNumberOfPoints() && m_smartUseSkin)
            {
                vtkSmartPointer<vtkDoubleArray> nuggetMap = vtkSmartPointer<vtkDoubleArray>::New();
                nuggetMap->SetNumberOfTuples(skinMesh->GetNumberOfPoints());
                nuggetMap->SetNumberOfComponents(1);
                nuggetMap->SetName(_PIPER_NUGGET_MAP);
                nuggetMap->FillComponent(0, 1);
                skinMesh->GetPointData()->AddArray(nuggetMap);
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
                std::map<Id, vtkIdType> inverseNid;
                for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                    inverseNid[nid->GetValue(i)] = i;
                size_t i = 0;
                for (NodePtr n : m_skinTransformed)
                {
                    vtkIdType id = inverseNid[n->getId()];
                    if (!mapRejected[i + m_bonesTransformed.size()])
                        nuggetMap->SetValue(id, smartNuggets[i + m_bonesTransformed.size()]); // skin nuggets are after bone nuggets -> offset by number of bone control points
                    i++;
                }
            }
        }

        void AnthropoModel::createDecimationMapSkin(vtkSmartPointer<vtkPolyData> skinMesh)
        {
            if (m_smartUseSkin && m_decimationValid)
            {
                vtkSmartPointer<vtkBitArray> deciMap = vtkSmartPointer<vtkBitArray>::New();
                deciMap->SetNumberOfTuples(skinMesh->GetNumberOfPoints());
                deciMap->SetNumberOfComponents(1);
                deciMap->SetName(_PIPER_DECIMATION_MAP);
                deciMap->FillComponent(0, IS_PRIMITIVE_SELECTED);
                skinMesh->GetPointData()->AddArray(deciMap);
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
                std::map<Id, vtkIdType> inverseNid;
                for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                    inverseNid[nid->GetValue(i)] = i;
                size_t i = 0;
                for (NodePtr n : m_skinTransformed)
                {
                    vtkIdType id = inverseNid[n->getId()];
                    if (mapRejected[i + m_bonesTransformed.size()])// skin nodes are after bone -> offset by number of bone control points
                        deciMap->SetValue(id, IS_NOT_PRIMITIVE_SELECTED); 
                    i++;
                }
            }
        }

        vtkSmartPointer<vtkDoubleArray> AnthropoModel::createNuggetMapBones()
        {
            if (m_smartUseBones && !smartNuggets.empty() && !m_useDefaultNugget)
            {
                vtkSmartPointer<vtkDoubleArray> nuggetMap = vtkSmartPointer<vtkDoubleArray>::New();
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray("nid"));
                nuggetMap->SetNumberOfTuples(nid->GetNumberOfTuples());
                nuggetMap->SetNumberOfComponents(1);
                nuggetMap->SetName(_PIPER_NUGGET_MAP);
                nuggetMap->FillComponent(0, 1);
                std::map<Id, vtkIdType> inverseNid;
                for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                    inverseNid[nid->GetValue(i)] = i;
                size_t i = 0;
                for (NodePtr n : m_bonesTransformed)
                {
                    vtkIdType id = inverseNid[n->getId()];
                    if (!mapRejected[i])
                        nuggetMap->SetValue(id, smartNuggets[i]); 
                    i++;
                }
                return nuggetMap;
            }
            return NULL;
        }

        vtkSmartPointer<vtkBitArray> AnthropoModel::createDecimationMapBones()
        {
            if (m_smartUseBones && m_decimationValid)
            {
                vtkSmartPointer<vtkBitArray> deciMap = vtkSmartPointer<vtkBitArray>::New();
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray("nid"));
                deciMap->SetNumberOfTuples(nid->GetNumberOfTuples());
                deciMap->SetNumberOfComponents(1);
                deciMap->SetName(_PIPER_DECIMATION_MAP);
                deciMap->FillComponent(0, IS_PRIMITIVE_SELECTED);
                std::map<Id, vtkIdType> inverseNid;
                for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                    inverseNid[nid->GetValue(i)] = i;
                size_t i = 0;
                for (NodePtr n : m_bonesTransformed)
                {
                    vtkIdType id = inverseNid[n->getId()];
                    if (mapRejected[i])
                        deciMap->SetValue(id, IS_NOT_PRIMITIVE_SELECTED);
                    i++;
                }
                return deciMap;
            }
            return NULL;
        }

        boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> AnthropoModel::getScaledBones()
        {
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> ret;
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray("nid"));
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> *entities = m_hbm->fem().getFEModelVTK()->getVTKEntityMesh();
            // use the same points array for all bones
            vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
            points->DeepCopy(m_hbm->fem().getFEModelVTK()->getVTKMesh()->GetPoints());
            std::map<Id, vtkIdType> inverseNid;
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                inverseNid[nid->GetValue(i)] = i;
            for (NodePtr n : m_bonesTransformed)
                points->SetPoint(inverseNid[n->getId()], n->getCoordX(), n->getCoordY(), n->getCoordZ());
            for (auto &ent : *entities)
            {
                if (anatomydb::isBone(ent.first))
                {
                    vtkSmartPointer<vtkUnstructuredGrid> e = vtkSmartPointer<vtkUnstructuredGrid>::New();
                    e->ShallowCopy(ent.second);
                    e->SetPoints(points);
                    ret[ent.first] = e;
                }
            }
            return ret;
        }

        void AnthropoModel::scaleBones()
        {
            if (!m_bonesTransValid)
            {
                initDeformation((unsigned int)AnthropoComponentType::DIMENSION | (unsigned int)AnthropoComponentType::SEGMENT, globalNugget, false);
                VId boneNodeIds = m_hbm->findBoneNodes(true, false, true); // let's use only the surface of the bones, i.e. only 2D elements
                if (m_skinAndBonesPointsSrc == NULL) // else it has already been done -> don't do it again
                {
                    m_bonesSource.clear();
                    for (Id id : boneNodeIds)
                        m_bonesSource.setEntity(m_hbm->fem().getNodes().getEntity(id));
                }
                m_bonesTransformed.clear();
                m_bonesTransformed.makeCopy(m_bonesSource);
                m_krigingEuclidBones.applyDeformation(m_bonesSource, &m_bonesTransformed);
                m_bonesTransValid = true;
            }
        }

        void AnthropoModel::preprocessSmartKriging()
        {
            if (m_skinAndBonesPointsSrc == NULL || m_skinAndBonesTargetPoints == NULL)
            {
                if (m_smartUseSkin)
                    scaleSkin();
                else
                {
                    m_skinSource.clear();
                    m_skinTransformed.clear();
                }
                if (m_smartUseBones)
                    scaleBones();
                else
                {
                    m_bonesSource.clear();
                    m_bonesTransformed.clear();
                }
                vtkIdType id = 0;
                if (m_skinAndBonesPointsSrc == NULL)
                {
                    // we have to create a vtk representation for the bone nodes
                    m_skinAndBonesPointsSrc = vtkSmartPointer<vtkPoints>::New();
                    m_skinAndBonesPointsSrc->SetNumberOfPoints(m_bonesSource.size() + m_skinSource.size());
                    for (NodePtr &n : m_bonesSource)
                        m_skinAndBonesPointsSrc->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
                    for (NodePtr &n : m_skinSource)
                        m_skinAndBonesPointsSrc->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
                }
                // create also the target points
                m_skinAndBonesTargetPoints = vtkSmartPointer<vtkPoints>::New();
                m_skinAndBonesTargetPoints->SetNumberOfPoints(m_bonesTransformed.size() + m_skinTransformed.size());
                id = 0;
                // write down target positions to the target mesh
                for (std::shared_ptr<Node> n : m_bonesTransformed)
                    m_skinAndBonesTargetPoints->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
                for (std::shared_ptr<Node> n : m_skinTransformed)
                    m_skinAndBonesTargetPoints->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());


                mapRejected.clear();
                mapRejected.resize(m_skinAndBonesTargetPoints->GetNumberOfPoints());
                std::fill(mapRejected.begin(), mapRejected.end(), false);

                smartNuggets.clear();
                smartNuggets.resize(m_skinAndBonesTargetPoints->GetNumberOfPoints());
                std::fill(smartNuggets.begin(), smartNuggets.end(), globalNugget); // set the global nugget to all points as default
            }
        }

        void AnthropoModel::decimateCtrlPoints()
        {
            if (!m_decimationValid)
            {
                preprocessSmartKriging();

                vtkSmartPointer<vtkPolyData> skinAndBonesSrc = vtkSmartPointer<vtkPolyData>::New();
                skinAndBonesSrc->SetPoints(m_skinAndBonesPointsSrc);
                vtkSmartPointer<vtkKdTreePointLocator> pointSrcLoc = vtkSmartPointer<vtkKdTreePointLocator>::New();
                pointSrcLoc->SetDataSet(skinAndBonesSrc);
                pointSrcLoc->BuildLocator();

                double curPointSrc[3], curPointTarget[3], curPointDisplacement[3], avgDisplacement[3], tempTarget[3], tempSource[3], tempDisplacement[3];
                vtkSmartPointer<vtkIdList> neighbors = vtkSmartPointer<vtkIdList>::New();
                vtkIdType *randomOrder = new vtkIdType[skinAndBonesSrc->GetNumberOfPoints()];
                for (vtkIdType i = 0; i < skinAndBonesSrc->GetNumberOfPoints(); i++)
                    randomOrder[i] = i;
                std::random_shuffle(&randomOrder[0], &randomOrder[skinAndBonesSrc->GetNumberOfPoints()]);
                for (vtkIdType k = 0; k < skinAndBonesSrc->GetNumberOfPoints(); k++)
                {
                    vtkIdType i = randomOrder[k];
                    m_skinAndBonesPointsSrc->GetPoint(i, curPointSrc);
                    m_skinAndBonesTargetPoints->GetPoint(i, curPointTarget);
                    vtkMath::Subtract(curPointTarget, curPointSrc, curPointDisplacement);
                    pointSrcLoc->FindPointsWithinRadius(m_deciRadius, curPointSrc, neighbors);
                    for (int axis = 0; axis < 3; axis++)
                        avgDisplacement[axis] = 0;
                    double distSum = 0;
                    for (vtkIdType j = 0; j < neighbors->GetNumberOfIds(); j++)
                    {
                        if (mapRejected[neighbors->GetId(j)] || neighbors->GetId(j) == i)
                            continue;
                        m_skinAndBonesPointsSrc->GetPoint(neighbors->GetId(j), tempSource);
                        m_skinAndBonesTargetPoints->GetPoint(neighbors->GetId(j), tempTarget);
                        double distWeight = vtkMath::Distance2BetweenPoints(tempSource, curPointSrc); // weigh by inverse distance
                        if (distWeight < DBL_EPSILON)
                            continue;
                        distWeight = 1 / distWeight;
                        vtkMath::Subtract(tempTarget, tempSource, tempDisplacement);
                        distSum += distWeight;
                        vtkMath::MultiplyScalar(tempDisplacement, distWeight);
                        vtkMath::Add(avgDisplacement, tempDisplacement, avgDisplacement);
                    }
                    if (distSum != 0)
                    {
                        vtkMath::MultiplyScalar(avgDisplacement, 1 / distSum); // average the weights
                        double deviationFromAvg = sqrt(vtkMath::Distance2BetweenPoints(avgDisplacement, curPointDisplacement));
                        if (deviationFromAvg <= m_deciDeviation)
                            mapRejected[i] = true;
                    }
                }
                delete[]randomOrder;
                m_decimationValid = true;
                m_nuggetsValid = false;
            }
        }

        void AnthropoModel::computeNuggetsSmartKriging()
        {
            if (!m_nuggetsValid && !m_useDefaultNugget)
            {
                preprocessSmartKriging();

                vtkSmartPointer<vtkKdTreePointLocator> pointTargetLoc = vtkSmartPointer<vtkKdTreePointLocator>::New();
                vtkSmartPointer<vtkPolyData> skinAndBonesTarget = vtkSmartPointer<vtkPolyData>::New();
                skinAndBonesTarget->SetPoints(m_skinAndBonesTargetPoints);
                pointTargetLoc->SetDataSet(skinAndBonesTarget);
                pointTargetLoc->BuildLocator();

                vtkSmartPointer<vtkIdList> neighbors = vtkSmartPointer<vtkIdList>::New();
                double curPointSrc[3], curPointTarget[3], curPointDisplacement[3], avgDisplacementSkin[3], avgDisplacementBone[3], tempTarget[3], tempSource[3], tempDisplacement[3];
                for (vtkIdType i = 0; i < skinAndBonesTarget->GetNumberOfPoints(); i++)
                {
                    if (!mapRejected[i])
                    {
                        for (int axis = 0; axis < 3; axis++)
                        {
                            avgDisplacementBone[axis] = 0;
                            avgDisplacementSkin[axis] = 0;
                        }
                        double avgDistanceSkin = 0, avgDistanceBone = 0;
                        double distSumSkin = 0, distSumBone = 0;
                        m_skinAndBonesPointsSrc->GetPoint(i, curPointSrc);
                        m_skinAndBonesTargetPoints->GetPoint(i, curPointTarget);
                        pointTargetLoc->FindPointsWithinRadius(m_deciRadius, curPointSrc, neighbors);
                        vtkMath::Subtract(curPointTarget, curPointSrc, curPointDisplacement);
                        for (vtkIdType j = 0; j < neighbors->GetNumberOfIds(); j++)
                        {
                            if (mapRejected[neighbors->GetId(j)] || neighbors->GetId(j) == i)
                                continue;
                            m_skinAndBonesPointsSrc->GetPoint(neighbors->GetId(j), tempSource);
                            m_skinAndBonesTargetPoints->GetPoint(neighbors->GetId(j), tempTarget);
                            double distWeight = vtkMath::Distance2BetweenPoints(tempSource, curPointSrc); // weigh by inverse distance
                            if (distWeight < DBL_EPSILON)
                                continue;
                            bool isABone = neighbors->GetId(j) < (vtkIdType)m_bonesTransformed.size();
                            distWeight = 1 / distWeight;
                            vtkMath::Subtract(tempTarget, tempSource, tempDisplacement);
                            if (isABone)
                            {
                                distSumBone += distWeight;
                                avgDistanceBone += sqrt(vtkMath::Distance2BetweenPoints(tempDisplacement, curPointDisplacement)) * distWeight;
                            }
                            else
                            {
                                distSumSkin += distWeight;
                                avgDistanceSkin += sqrt(vtkMath::Distance2BetweenPoints(tempDisplacement, curPointDisplacement)) * distWeight;
                            }
                            vtkMath::MultiplyScalar(tempDisplacement, distWeight);
                            vtkMath::Add((isABone ? avgDisplacementBone : avgDisplacementSkin), tempDisplacement, (isABone ? avgDisplacementBone : avgDisplacementSkin));
                        }
                        if (distSumSkin != 0)
                        {
                            //vtkMath::MultiplyScalar(avgDisplacementSkin, 1 / distSumSkin); // average the weights
                            // vtkMath::Add(avgDisplacementSkin, curPointSrc, avgDisplacementSkin); // avgDisplacement becomes avgTarget
                            //deviationFromAvgSkin = sqrt(vtkMath::Distance2BetweenPoints(avgDisplacementSkin, curPointTarget));
                            avgDistanceSkin /= distSumSkin;
                        }
                        if (distSumBone != 0)
                        {
                            // vtkMath::MultiplyScalar(avgDisplacementBone, 1 / distSumBone); // average the weights
                            // vtkMath::Add(avgDisplacementBone, curPointSrc, avgDisplacementBone); // avgDisplacement becomes avgTarget
                            // deviationFromAvgBone = sqrt(vtkMath::Distance2BetweenPoints(avgDisplacementBone, curPointTarget));
                            avgDistanceBone /= distSumBone;
                        }
                        //curNugget = -((nuggetBoneToSkinWeight * deviationFromAvgBone) + ((1 - nuggetBoneToSkinWeight) * deviationFromAvgSkin));
                        smartNuggets[i] = -m_nuggetScale * ((m_nuggetBoneWeight * avgDistanceBone) + ((1 - m_nuggetBoneWeight) * avgDistanceSkin));
                    }
                }
                m_nuggetsValid = true;
            }
        }

        void AnthropoModel::scaleHBMDenseSmartKriging(piper::hbm::Nodes* outputNodes, 
            unsigned int boxSplitCP, unsigned int boxSplitAll, double globalNugget)
        {
            this->globalNugget = globalNugget;
            decimateCtrlPoints();
            computeNuggetsSmartKriging();
            // now use the obtained out-points as control points and deform everything
            vtkSmartPointer<vtkUnstructuredGrid> sourceModel = m_hbm->fem().getFEModelVTK()->getVTKMesh();
            vtkSmartPointer<vtkUnstructuredGrid> targetModel = vtkSmartPointer<vtkUnstructuredGrid>::New();
            targetModel->DeepCopy(sourceModel);
            std::map<Id, vtkIdType> inverseNid;
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(sourceModel->GetPointData()->GetArray("nid")); // get nid of all the points now
            vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
            vtkSmartPointer<vtkIdTypeArray> skinNid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
            for (vtkIdType i = 0; i < sourceModel->GetNumberOfPoints(); i++)
                inverseNid[nid->GetValue(i)] = i;

            // write down target positions to the target mesh
            for (std::shared_ptr<Node> n : m_bonesTransformed)
                targetModel->GetPoints()->SetPoint(inverseNid[n->getId()], n->getCoordX(), n->getCoordY(), n->getCoordZ());
            for (std::shared_ptr<Node> n : m_skinTransformed)
                targetModel->GetPoints()->SetPoint(inverseNid[skinNid->GetValue(n->getId())], n->getCoordX(), n->getCoordY(), n->getCoordZ());

            VId controlNodeCandidates;
            boost::container::vector<double> ctrlPtWeight;
            ctrlPtWeight.resize(targetModel->GetNumberOfPoints());
            std::fill(ctrlPtWeight.begin(), ctrlPtWeight.end(), globalNugget); // set the global nugget to all points as default
            for (size_t i = 0; i < mapRejected.size(); i++)
            {
                if (!mapRejected[i])
                {
                    vtkIdType indexInOrigMesh = 0;
                    if (i < m_bonesTransformed.size()) // it's a bone point, look up it's ID in the bonesTransformed/bonesSource vector
                    {
                        auto iter = m_bonesTransformed.begin();
                        std::advance(iter, i);
                        indexInOrigMesh = inverseNid[iter->get()->getId()];
                    }
                    else // it's a skin
                    {
                        auto iter = m_skinTransformed.begin();
                        std::advance(iter, i - m_bonesTransformed.size());
                        indexInOrigMesh = inverseNid[skinNid->GetValue(iter->get()->getId())];
                    }
                    controlNodeCandidates.push_back(indexInOrigMesh);
                    if (!m_useDefaultNugget)
                        ctrlPtWeight[indexInOrigMesh] = smartNuggets[i];
                }
            }
           
            // detect penetration to set higher nugget in areas where they occur
       /*     double penetrationNuggetFactor = 5;
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> *entities = m_hbm->fem().getFEModelVTK()->getVTKEntityMesh();
            for (auto entity : *entities)
            {
                if (anatomydb::isBone(entity.first))
                {
                    // obtain surface of the bone
                    vtkSmartPointer<vtkDataSetSurfaceFilter> extractor = vtkSmartPointer<vtkDataSetSurfaceFilter>::New();
                    extractor->SetPassThroughPointIds(true);
                    extractor->UseStripsOff();
                    extractor->SetInputDataObject(entity.second);
                    if (vtkSelectionTools::SelectIntersectingPoints(extractor->GetOutput(), skinMesh))
                    {
                        // process the bone intersection - the skin intersection will be dealt with later once all bones are processed
                        vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(extractor->GetOutput(), false);
                        vtkSmartPointer<vtkIdTypeArray> bonePointsMap = vtkIdTypeArray::SafeDownCast(extractor->GetOutput()->GetPointData()->GetArray(ORIGINAL_POINT_IDS));
                        for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
                        {
                            if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                                ctrlPtWeight[bonePointsMap->GetValue(i)] *= penetrationNuggetFactor;
                        }
                    }
                }
            }
            // process skin intersections
            vtkSelectionTools::ObtainSelectionArrayPoints(skinMesh, false);
            vtkSmartPointer<vtkBitArray> sel_prim = vtkSelectionTools::ObtainSelectionArrayPoints(skinMesh, false);
            vtkSmartPointer<vtkIdTypeArray> skinNid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
            for (vtkIdType i = 0; i < sel_prim->GetNumberOfTuples(); i++)
            {
                if (sel_prim->GetValue(i) == IS_PRIMITIVE_SELECTED)
                    ctrlPtWeight[inverseNid[skinNid->GetValue(i)]] *= penetrationNuggetFactor;
            }*/

            std::cout << "skin nodes: " << m_skinTransformed.size() << ", bone nodes: " << m_bonesTransformed.size()
                << ", control points after decimation: " << controlNodeCandidates.size() << std::endl;
            
            std::vector<bool> fixedNodes;
            fixedNodes.resize(targetModel->GetNumberOfPoints());
            std::fill(fixedNodes.begin(), fixedNodes.end(), false); // don't fix anything
            boost::container::vector<vtkOBBNodePtr> OBBNodes;
            // build a bounding box of the entire geometry. The simplest solution would be to use minDouble/maxDouble as boundaries,
            // but let's not do this to avoid numerical instability. Instead build an axis-aligned bounding box using the bounds of the polydata
            vtkOBBNodePtr OBB = std::make_shared<vtkOBBNodeWNeighbors>();
            double *bounds = targetModel->GetBounds();
            for (int i = 0; i < 3; i++)
            {
                OBB->Corner[i] = bounds[i*2];
                OBB->Axes[i][0] = i == 0 ? (bounds[1] - bounds[0]) : 0;
                OBB->Axes[i][1] = i == 1 ? (bounds[3] - bounds[2]) : 0;
                OBB->Axes[i][2] = i == 2 ? (bounds[5] - bounds[4]) : 0;
            }
            OBBNodes.push_back(OBB);
            std::cout << "computing final kriging system" << std::endl;
            m_krigingEuclidBones.applyDeformationInABox(targetModel, sourceModel->GetPoints(), controlNodeCandidates, fixedNodes,
                ctrlPtWeight, OBBNodes, true, false, boxSplitCP, boxSplitAll, 0);
            std::cout << "computed" << std::endl;
            Nodes src = m_hbm->fem().getNodes();
            outputNodes->clear();
            outputNodes->makeCopy(src);
            for (std::shared_ptr<Node> n : *outputNodes)
            {
                double *point = targetModel->GetPoint(inverseNid[n->getId()]);
                n->setCoord(point[0], point[1], point[2]);
            }
        }

        void AnthropoModel::applyDeformation(piper::hbm::Nodes& srcNodes, piper::hbm::Nodes* outputNodes, double nugget) {
            m_sourceValidEuclidBones = false; // ensure the control points will be set in initDeformation
            initDeformation((unsigned int)AnthropoComponentType::ALL, nugget, false);
            m_krigingEuclidBones.applyDeformation(srcNodes, outputNodes);
        }

        void AnthropoModel::initDeformation(unsigned int allowedCompTypes, double nugget, bool isSkin, vtkSmartPointer<vtkPolyData> surface)
        {
            hbm::VCoord coord_source, coord_target;
            // first do kriging of only the skin
            getControlPoints(coord_source, coord_target, allowedCompTypes); // get only section control points - those should be on the skin, correct?
            if (surface == NULL)
            {
                if (isSkin)
                {
                    if (m_sourceValidEuclidSkin)
                        m_krigingEuclidSkin.setTargetControlPoints(coord_target);
                    else
                    {
                        m_krigingEuclidSkin.setControlPoints(coord_source, coord_target, nugget);
                        m_sourceValidEuclidSkin = true;
                    }
                    std::cout << "setted up skin euclid deformation, # control points: " << coord_source.size() << std::endl;
                    m_krigingEuclidSkin.compute(true, KrigingPiperInterface::krigingDuplPointLimit);
                }
                else
                {
                    if (m_sourceValidEuclidBones)
                        m_krigingEuclidBones.setTargetControlPoints(coord_target);
                    else
                    {
                        m_krigingEuclidBones.setControlPoints(coord_source, coord_target, nugget);
                        m_sourceValidEuclidBones = true;
                    }
                    std::cout << "setted up bones euclid deformation, # control points: " << coord_source.size() << std::endl;
                    m_krigingEuclidBones.compute(true, KrigingPiperInterface::krigingDuplPointLimit);
                }
            }
            else
            {
                if (m_sourceValidGeodesic)
                    m_krigingGeodesic.setTargetControlPoints(coord_target);
                else
                {
                    m_krigingGeodesic.setControlPoints(coord_source, coord_target, nugget, surface);
                    m_sourceValidGeodesic = true;
                }
                std::cout << "setted up skin deformation, # control points: " << coord_source.size() << std::endl;
                m_krigingGeodesic.SetGeodesicPrecision(m_geodesicPrecision);
                m_krigingGeodesic.compute(false); // the duplications are already checked-for in this version of setControlPoints (using the same DuplPointsLimit) - no need to check for them again
            }
        }

#pragma endregion

    }
}