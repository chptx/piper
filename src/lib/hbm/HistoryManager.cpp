#include "HistoryManager.h"

#include "xmlTools.h"

#include <sstream>
#include <iostream>

namespace piper {
    namespace hbm {

        HistoryManager::HistoryManager() {
            init();
        }

        HistoryManager::~HistoryManager() {
        }

        HistoryManager& HistoryManager::operator=(const HistoryManager& other)
        {
            if (this != &other)
            {
                // copy m_orderhistory and m_maphistory
                clear();
                std::vector<std::string> otherOrderhistory = other.getHistoryList();
                for (auto it = otherOrderhistory.begin(); it != otherOrderhistory.end(); it++)
                {
                    m_orderhistory.push_back(*it);
                }
                // copy current active ID and set it as active
                m_id = other.getCurrent();
            }
            return *this;
        }

        void HistoryManager::init() {
            m_orderhistory.push_back("init");
            m_id = "init";
            //for (auto & cur : m_data) {
            //    //cur->addNewHistory("init");
            //    cur->setActive("init");
            //}
        }

        void HistoryManager::clear() {
            m_orderhistory.clear();
            init();
        }

        std::vector<std::string> const HistoryManager::getHistoryList() const {
            return m_orderhistory;
        }

        std::string HistoryManager::getValidHistoryName(std::string const& trame) {
            // find history name that starts with trame
            std::vector<unsigned int> storenumber;
            for (auto const& hist : m_orderhistory) {
                if (trame == hist)
                    storenumber.push_back(0);
                else {
                    std::size_t pos = hist.find_last_of("_");
                    if (pos != std::string::npos && trame == hist.substr(0, pos)) {// possibliy an auto increment name
                        std::string check = hist.substr(pos + 1, std::string::npos);
                        bool poscheck1 = check.find_last_not_of("0123456789") == std::string::npos;
                        bool poscheck2 = check.find_first_of("0123456789") == 0;
                        if (poscheck1 && poscheck2) {
                            int number;
                            std::stringstream os(check);
                            os >> number;
                            storenumber.push_back(number);
                        }
                    }
                }
            }
            if (storenumber.size() > 0) {
                std::sort(storenumber.begin(), storenumber.end());
                unsigned int number = storenumber.back();
                std::stringstream ss;
                number += 1;
                ss << number;
                std::string newnumber;
                ss >> newnumber;
                std::string newname = trame + "_" + newnumber;
                return newname;
            }
            else
                return trame;
        }

        void HistoryManager::addNewHistory(std::string const& stringID) {
            // reset top history to the current data
            resetHistoryTo(m_id);
            if (!isHistory(stringID)) {
                m_orderhistory.push_back(stringID);
                for (auto & cur : m_data) {
                    cur->addNewHistory(stringID);
                }
                setCurrentModel(stringID);
            }
            else {
                std::stringstream str;
                str << "Can not add new model : " << stringID << " already exists in history." << std::endl;
                throw std::runtime_error(str.str().c_str());
            }
        }

        void HistoryManager::setCurrentModel(std::string const& stringID) {
            for (auto & cur : m_data) {
                cur->setActive(stringID);
            }
            m_id = stringID;
        }

        void HistoryManager::renameCurrentModel(std::string const& stringID) {
            if (!isHistory(stringID)) {
                std::string stringID2;
                if (m_id.substr(0, 1) == "*" && stringID.substr(0, 1) != "*")
                    std::string stringID2 = "*" + stringID;
                else
                    stringID2 = stringID;
                std::vector<std::string>::iterator it = std::find(m_orderhistory.begin(), m_orderhistory.end(), m_id);
                *it = stringID2;
                m_id = stringID2;

                for (auto & cur : m_data)
                    cur->renameActiveHistory(stringID);
            }
            else {
                std::stringstream str;
                str << "Can not rename current model : " << stringID << " already exists in history." << std::endl;
                throw std::runtime_error(str.str().c_str());
            }
        }

        bool HistoryManager::isHistory(std::string const& stringID) const {
            return (std::find(m_orderhistory.begin(), m_orderhistory.end(), stringID) != m_orderhistory.end());
        }

        bool HistoryManager::resetHistoryTo(std::string const& stringID) {
            if (isHistory(stringID)) {
                std::vector<std::string> toerase;
                std::vector<std::string>::reverse_iterator it = m_orderhistory.rbegin();
                while (*it != stringID) {
                    toerase.push_back(*it);
                    m_orderhistory.pop_back();
                    it = m_orderhistory.rbegin();
                }

                for (auto & cur : m_data)
                    cur->deleteHistory(toerase);
                return true;
            }
            else return false;
        }

        std::string const& HistoryManager::getCurrent() const {
            return m_id;
        }

        void HistoryManager::setData(HistoryBase * data) {
            m_data.push_back(data);
        }

        void HistoryManager::read(std::string const& file) {
            tinyxml2::XMLDocument model;
            model.LoadFile(file.c_str());
            if (model.Error()) {
                std::cerr << "[FAILED] Load model file: " << file << std::endl;
                if (model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
                if (model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
                if (model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
                return;
            }
            tinyxml2::XMLElement* element;
            // model name in history
            element = model.FirstChildElement("piper")->FirstChildElement("model_name");
            renameCurrentModel(element->GetText());
        }

        void HistoryManager::write(std::string const& file) {
            tinyxml2::XMLDocument model;
            model.LoadFile(file.c_str());
            tinyxml2::XMLElement* xmlPiper = model.FirstChildElement("piper");

            // write name of the current model in history
             tinyxml2::XMLElement*  element = model.NewElement("model_name");
            std::string modelname = m_id.c_str();
            if (modelname.substr(0, 1) == "*")
                modelname = modelname.substr(1, std::string::npos);
            element->SetText(modelname.c_str());
            tinyxml2::XMLElement* preced = xmlPiper->FirstChildElement("units");
            xmlPiper->InsertAfterChild(preced, element);

            model.SaveFile(file.c_str());

        }

    }
}