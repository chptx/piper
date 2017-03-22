#include "AnthropoModel.h"

#include "version.h"
#include "hbm/HumanBodyModel.h"
#include "anatomyDB/query.h"

#include <vtkPointData.h>
#include <vtkKdTreePointLocator.h>
#include <vtkMath.h>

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

        void AnthropoModel::resetModel() {
            for (auto& comp : m_components) {
                comp.second->setTargetComputed(false);
                comp.second->setComputed(false);
            }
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
                    if (m_bodysection.find(compref) == m_bodysection.end() &&
                        m_bodysegment.find(compref) == m_bodysegment.end())
                        missingrefcomp[cur.first] = compref;
                    if ((type == AnthropoDimensionType::SEGMENT_LENGTH || type == AnthropoDimensionType::SEGMENT_MULTILENGTH)
                        && m_bodysection.find(compref) != m_bodysection.end())
                        wrongtype[cur.first].push_back(compref);
                    else if ((type != AnthropoDimensionType::SEGMENT_LENGTH && type != AnthropoDimensionType::SEGMENT_MULTILENGTH)
                        && m_bodysegment.find(compref) != m_bodysegment.end())
                        wrongtype[cur.first].push_back(compref);
                    if (comp.size() > 0) {
                        for (auto const& curcomp : comp) {
                            if (m_bodysection.find(curcomp.first->name()) == m_bodysection.end() &&
                                m_bodysegment.find(curcomp.first->name()) == m_bodysegment.end())
                                missingcomp[cur.first].push_back(curcomp.first->name());
                            if ((type == AnthropoDimensionType::SEGMENT_LENGTH || type == AnthropoDimensionType::SEGMENT_MULTILENGTH) &&
                                m_bodysection.find(compref) != m_bodysection.end())
                                wrongtype[cur.first].push_back(curcomp.first->name());
                            else if ((type != AnthropoDimensionType::SEGMENT_LENGTH && type != AnthropoDimensionType::SEGMENT_MULTILENGTH) &&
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


        }

        void AnthropoModel::check() {
            if (m_hbm != nullptr) {
                // for each section & segment, check metadata
                for (auto & cur : m_components)
                    cur.second->checkmetadata(m_hbm);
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
                         m_roots.insert(compname);
                         break;
            }
            }
        }

        void AnthropoModel::deleteAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname) {
            switch (comptype) {
            case AnthropoComponentType::SEGMENT: {
                                                     if (m_bodysegment.find(compname) != m_bodysegment.end()) {
                                                         // 
                                                         if (m_components[compname]->hasParent()) {
                                                             m_components[compname]->getParent()->removeChild(m_components[compname].get());
                                                         }
                                                         m_components[compname]->removeParent();
                                                         std::set<AbstractAnthropoComponentNode*>& children = m_components[compname]->getChildren();
                                                         for (auto & child : children) {
                                                             child->setParent(nullptr);
                                                             m_roots.insert(child->name());
                                                         }
                                                         if (m_roots.find(compname) != m_roots.end())
                                                             m_roots.erase(compname);
                                                         m_components.erase(compname);
                                                         m_bodysegment.erase(compname);
                                                     }
                                                     for (auto & cur : m_bodydimension)
                                                         cur.second->removeAnthropoComponent(compname);
                                                     break;
            }
            case AnthropoComponentType::SECTION: {
                                                     if (m_bodysection.find(compname) != m_bodysection.end()) {
                                                         // 
                                                         if (m_components[compname]->getParent())
                                                             m_components[compname]->getParent()->removeChild(m_components[compname].get());
                                                         m_components[compname]->removeParent();
                                                         std::set<AbstractAnthropoComponentNode*>& children = m_components[compname]->getChildren();
                                                         for (auto & child : children) {
                                                             child->setParent(nullptr);
                                                             m_roots.insert(child->name());
                                                         }
                                                         if (m_roots.find(compname) != m_roots.end())
                                                             m_roots.erase(compname);
                                                         m_components.erase(compname);
                                                         m_bodysection.erase(compname);
                                                     }
                                                     for (auto & cur : m_bodydimension)
                                                         cur.second->removeAnthropoComponent(compname);
                                                     break;
            }
            default: { //AnthropoComponentType::DIMENSION
                         if (m_bodydimension.find(compname) != m_bodydimension.end()) {
                             m_bodydimension.erase(compname);
                         }
                         break;
            }

            }
        }

        void AnthropoModel::renameAnthropoComponent(AnthropoComponentType const& comptype, std::string const& oldname, std::string const& newname) {
            if (comptype != AnthropoComponentType::DIMENSION) {
                if (m_components.find(newname) != m_components.end())
                    return;
                if (m_components.find(oldname) != m_components.end()) {
                    std::cout << "oldname " << getAnthropoComponent(oldname) << std::endl;
                    std::swap(m_components[newname], m_components.find(oldname)->second);
                    std::cout << "newname " << getAnthropoComponent(newname) << std::endl;
                    m_components[newname]->setName(newname);
                    //m_components[newname] = m_components[oldname];
                    m_components.erase(oldname);
                    std::cout << "newname " << getAnthropoComponent(newname)->name() << std::endl;
                }
                else return;
                for (auto const& cur : m_roots)
                    std::cout << "m_roots " << cur << std::endl;
                if (m_roots.find(oldname) != m_roots.end()) {
                    std::cout << "insert " << getAnthropoComponent(newname)->name() << std::endl;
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

        void AnthropoModel::scaleHBMDenseSmartKriging(piper::hbm::Nodes* outputNodes, 
            unsigned int boxSplitCP, unsigned int boxSplitAll, double boxOverlap, double decimateRadius, double decimateAvgDev, double nugget)
        {
            std::cout << boxSplitCP << " " << boxSplitAll << " " << boxOverlap << " " << decimateRadius << " " << decimateAvgDev << std::endl;
            vtkSmartPointer<vtkPolyData> skinMesh = m_hbm->fem().getFEModelVTK()->getSkin(false, m_hbm->metadata().entities(), m_hbm->fem());
            // first deform the skin
            initDeformation((unsigned int)AnthropoComponentType::SECTION, nugget, skinMesh);
            vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(skinMesh->GetPointData()->GetArray("nid"));
            Nodes skinSrc;
            VId skinNodeIds;
            for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
            {
                vtkIdType nVal = nid->GetValue(i);
                skinNodeIds.push_back(nVal); // will be useful later when setting the final kriging system
                // we could get the nids directly from HBM, but we need to construct the VTK representation of skin anyway, so it doesn't matter which one we use
                skinSrc.setEntity(m_hbm->fem().getNodes().getEntity(nVal));
            }
            Nodes skinOut(skinSrc);
            m_kriging.krigingDeformer->modelDebug = m_hbm->fem().getFEModelVTK()->getVTKMesh();
            m_kriging.applyDeformation(skinSrc, &skinOut);

            std::cout << "deformed skin" << std::endl;
            // now deform the bones
            initDeformation((unsigned int)AnthropoComponentType::DIMENSION | (unsigned int)AnthropoComponentType::SEGMENT, nugget);
            // get list of bone entities
            VId boneNodeIds = m_hbm->findBoneNodes(true, false, true); // let's use only the surface of the bones, i.e. only 2D elements
            Nodes boneSrc;
            for (Id id : boneNodeIds)
                boneSrc.setEntity(m_hbm->fem().getNodes().getEntity(id));
            Nodes boneOut(boneSrc);
            m_kriging.applyDeformation(boneSrc, &boneOut);
            std::cout << "deformed bones" << std::endl;

            // now use the obtained out-points as control points and deform everything
            vtkSmartPointer<vtkUnstructuredGrid> sourceModel = m_hbm->fem().getFEModelVTK()->getVTKMesh();
            vtkSmartPointer<vtkUnstructuredGrid> targetModel = vtkSmartPointer<vtkUnstructuredGrid>::New();
            targetModel->DeepCopy(sourceModel);
            std::map<Id, vtkIdType> inverseNid;
            nid = vtkIdTypeArray::SafeDownCast(sourceModel->GetPointData()->GetArray("nid")); // get nid of all the points now
            for (vtkIdType i = 0; i < sourceModel->GetNumberOfPoints(); i++)
                inverseNid[nid->GetValue(i)] = i;

            vtkSmartPointer<vtkPoints> skinAndBonesTargetPoints = vtkSmartPointer<vtkPoints>::New();
            skinAndBonesTargetPoints->SetNumberOfPoints(boneOut.size() + skinOut.size());
            int counter = 0;
            // write down target positions to the target mesh
            for (std::shared_ptr<Node> n : boneOut)
            {
                targetModel->GetPoints()->SetPoint(inverseNid[n->getId()], n->getCoordX(), n->getCoordY(), n->getCoordZ());
                skinAndBonesTargetPoints->SetPoint(counter++, targetModel->GetPoint(inverseNid[n->getId()]));
            }
            for (std::shared_ptr<Node> n : skinOut)
            {
                targetModel->GetPoints()->SetPoint(inverseNid[n->getId()], n->getCoordX(), n->getCoordY(), n->getCoordZ());
                skinAndBonesTargetPoints->SetPoint(counter++, targetModel->GetPoint(inverseNid[n->getId()]));
            }

            // DECIMATION - decimate based on variation of distance between the mesh and skin - in areas where it didn't change, no need to have many control points
            // we have to create a vtk representation for the bone nodes
            vtkSmartPointer<vtkPolyData> boneSrcVTK = vtkSmartPointer<vtkPolyData>::New();
            vtkSmartPointer<vtkPoints> boneSrcPoints = vtkSmartPointer<vtkPoints>::New();
            boneSrcPoints->SetNumberOfPoints(boneSrc.size());
            vtkIdType id = 0;
            for (NodePtr &n : boneSrc)
                boneSrcPoints->SetPoint(id++, n->getCoordX(), n->getCoordY(), n->getCoordZ());
            boneSrcVTK->SetPoints(boneSrcPoints);
            // first find closest bone node for each skin node before deformation and write down the distance
           vtkSmartPointer<vtkKdTreePointLocator> pointLoc = vtkSmartPointer<vtkKdTreePointLocator>::New();
       /*     double curASource[3], curATarget[3], curBTarget[3];
            double distThreshold = 1.01; // if the distance changed by at least 10% of the original distance, keep that point, otherwise don't use it as control point
            VId controlNodeCandidates;
            auto aSrcIt = boneSrc.begin();
            auto aTargetIt = boneOut.begin();
            Nodes *bTarget = &skinOut;
            int size = boneSrc.size();
            vtkSmartPointer<vtkPolyData> testMesh = skinMesh;
            for (int k = 0; k < 2; k++) // first find closest skin nodes for each bone node, then the other way around
            {
                pointLoc->SetDataSet(testMesh);
                pointLoc->BuildLocator();
                for (int i = 0; i < size; aSrcIt++, aTargetIt++, i++)
                {
                    NodePtr as = *aSrcIt;
                    curASource[0] = as->getCoordX();
                    curASource[1] = as->getCoordY();
                    curASource[2] = as->getCoordZ();
                    NodePtr at = *aTargetIt;
                    curATarget[0] = at->getCoordX();
                    curATarget[1] = at->getCoordY();
                    curATarget[2] = at->getCoordZ();
                    vtkIdType closestID = pointLoc->FindClosestPoint(curASource);
                    // if the closest point in source and target are different, keep this point as control point - it clearly moved relative to the other mesh
                    bool discard = closestID == pointLoc->FindClosestPoint(curATarget); 
                    if (discard)
                    {   // if it is candidate for discard, check variation of the distance between source and target
                        double distPre = vtkMath::Distance2BetweenPoints(curASource, testMesh->GetPoint(closestID));
                        auto targetBPoint = bTarget->begin(); // the coordinates of the skin point are on closestID-th position in the skinOut vector
                        std::advance(targetBPoint, closestID);
                        curBTarget[0] = targetBPoint->get()->getCoordX();
                        curBTarget[1] = targetBPoint->get()->getCoordY();
                        curBTarget[2] = targetBPoint->get()->getCoordZ();
                        double distPost = vtkMath::Distance2BetweenPoints(curATarget, curBTarget);
                        discard = abs(distPre / distPost) < distThreshold;
                    }
                    if (!discard) // use it as control point
                    {
                        // write down vtk ids of bones and skin - these are the control point candidates
                        controlNodeCandidates.push_back(inverseNid[at->getId()]);
                    }
                }
                aSrcIt = skinSrc.begin();
                aTargetIt = skinOut.begin();
                testMesh = boneSrcVTK;
                bTarget = &boneOut;
                size = skinSrc.size();
            }*/

            // DECIMATION 2 - based on average displacement around points
            VId controlNodeCandidates;
            vtkSmartPointer<vtkPoints> skinAndBonesPoints = vtkSmartPointer<vtkPoints>::New();
            skinAndBonesPoints->DeepCopy(boneSrcPoints);
            skinAndBonesPoints->InsertPoints(skinAndBonesPoints->GetNumberOfPoints(), skinMesh->GetNumberOfPoints(), 0, skinMesh->GetPoints());
            std::cout << "skin&bone points: " << skinAndBonesPoints->GetNumberOfPoints() 
                << " boneOut size: " << boneOut.size() << ", skinout size: " << skinOut.size() << std::endl;
            vtkSmartPointer<vtkPolyData> skinAndBonesSrc = vtkSmartPointer<vtkPolyData>::New();
            skinAndBonesSrc->SetPoints(skinAndBonesPoints);
            pointLoc->SetDataSet(skinAndBonesSrc);
            pointLoc->BuildLocator();
            double curPointSrc[3], curPointTarget[3], avgDisplacement[3], tempTarget[3], tempSource[3], tempDisplacement[3];
            vtkSmartPointer<vtkIdList> neighbors = vtkSmartPointer<vtkIdList>::New();
            bool *mapRejected = new bool[skinAndBonesSrc->GetNumberOfPoints()];
            std::fill(mapRejected, mapRejected + skinAndBonesSrc->GetNumberOfPoints(), false);
            vtkIdType *randomOrder = new vtkIdType[skinAndBonesSrc->GetNumberOfPoints()];
            for (vtkIdType i = 0; i < skinAndBonesSrc->GetNumberOfPoints(); i++)
                randomOrder[i] = i;
            std::random_shuffle(&randomOrder[0], &randomOrder[skinAndBonesSrc->GetNumberOfPoints()]);
            for (vtkIdType k = 0; k < skinAndBonesSrc->GetNumberOfPoints(); k++)
            {
                vtkIdType i = randomOrder[k];
                skinAndBonesPoints->GetPoint(i, curPointSrc);
                skinAndBonesTargetPoints->GetPoint(i, curPointTarget);
                pointLoc->FindPointsWithinRadius(decimateRadius, curPointSrc, neighbors);
                avgDisplacement[0] = 0;
                avgDisplacement[1] = 0;
                avgDisplacement[2] = 0;
                double distSum = 0;
                for (vtkIdType j = 0; j < neighbors->GetNumberOfIds(); j++)
                {
                    if (mapRejected[neighbors->GetId(j)])
                        continue;
                    skinAndBonesPoints->GetPoint(neighbors->GetId(j), tempSource);
                    skinAndBonesTargetPoints->GetPoint(neighbors->GetId(j), tempTarget);
                    double distWeight = vtkMath::Distance2BetweenPoints(tempSource, curPointSrc); // weigh by inverse distance
                    if (distWeight < DBL_EPSILON)
                        continue;
                    distWeight = 1 / distWeight;
                    distSum += distWeight;
                    vtkMath::Subtract(tempTarget, tempSource, tempDisplacement);
                    vtkMath::MultiplyScalar(tempDisplacement, distWeight);
                    vtkMath::Add(avgDisplacement, tempDisplacement, avgDisplacement);
                }
                // compute the weighted average from the sum
                if (distSum != 0)
                {
                    vtkMath::MultiplyScalar(avgDisplacement, 1 / distSum); // average the weights
                    vtkMath::Add(avgDisplacement, curPointSrc, avgDisplacement); // avgDisplacement becomes avgTarget
                    if (sqrt(vtkMath::Distance2BetweenPoints(avgDisplacement, curPointTarget)) <= decimateAvgDev)
                        mapRejected[i] = true;
                }
                if (!mapRejected[i])
                {
                    vtkIdType indexInOrigMesh = 0;
                    if (i < (vtkIdType)boneOut.size()) // it's a bone point, look up it's ID in the boneOut/boneSrc vector
                    {
                        auto iter = boneOut.begin();
                        std::advance(iter, i);
                        indexInOrigMesh = inverseNid[iter->get()->getId()];
                    }
                    else // it's a skin
                    {
                        auto iter = skinOut.begin();
                        std::advance(iter, i - boneOut.size());
                        indexInOrigMesh = inverseNid[iter->get()->getId()];
                    }
                    controlNodeCandidates.push_back(indexInOrigMesh);
                }                    
            }
            delete []mapRejected;
            
            vtkSmartPointer<vtkBitArray> sel = vtkSelectionTools::ObtainSelectionArrayPoints(sourceModel, true);
            for (Id id : controlNodeCandidates)
            {
                sel->SetValue(id, IS_PRIMITIVE_SELECTED);
            }
            std::cout << "skin nodes: " << skinOut.size() << ", bone nodes: " << boneOut.size()
                << ", control points after decimation: " << controlNodeCandidates.size() << std::endl;

            boneNodeIds.insert(boneNodeIds.end(), skinNodeIds.begin(), skinNodeIds.end()); // boneNodeIds will now contain both bones and skin points

            std::vector<bool> fixedNodes;
            fixedNodes.resize(targetModel->GetNumberOfPoints());
            std::fill(fixedNodes.begin(), fixedNodes.end(), false); // don't fix anything
            boost::container::vector<double> ctrlPtWeight;
            ctrlPtWeight.resize(targetModel->GetNumberOfPoints());
            std::fill(ctrlPtWeight.begin(), ctrlPtWeight.end(), nugget); // TODO - enable using different nugget for different nodes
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
            m_kriging.applyDeformationInABox(targetModel, sourceModel->GetPoints(), controlNodeCandidates, fixedNodes,
                ctrlPtWeight, OBBNodes, false, false, boxSplitCP, boxSplitAll, boxOverlap);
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
            initDeformation((unsigned int)AnthropoComponentType::ALL, nugget);
            m_kriging.applyDeformation(srcNodes, outputNodes);
        }

        void AnthropoModel::initDeformation(unsigned int allowedCompTypes, double nugget, vtkSmartPointer<vtkPolyData> surface)
        {
            hbm::VCoord coord_source, coord_target;
            // first do kriging of only the skin
            getControlPoints(coord_source, coord_target, allowedCompTypes); // get only section control points - those should be on the skin, correct?
            if (surface == NULL)
            {
                m_kriging.setControlPoints(coord_source, coord_target, nugget);
                std::cout << "setted up bone deformation, # control points: " << coord_source.size() << std::endl;
                m_kriging.compute(true, KrigingPiperInterface::krigingDuplPointLimit);
            }
            else
            {
                m_kriging.setControlPoints(coord_source, coord_target, nugget, surface);
                std::cout << "setted up skin deformation, # control points: " << coord_source.size() << std::endl;
                m_kriging.compute(false); // the duplications are already checked-for in this version of setControlPoints (using the same DuplPointsLimit) - no need to check for them again
            }
        }
    }
}