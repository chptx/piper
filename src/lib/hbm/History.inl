#include "History.h"

namespace piper {
    namespace hbm {

        template<class T>
        History<T>::History() {
            init();
        }

        template<class T>
        History<T>::~History() {
            //clear();
        }

        template<class T>
        History<T>& History<T>::operator=(const History<T>& other)
        {
            if (this != &other)
            {   
                // copy m_orderhistory and m_maphistory
                clear();
                std::vector<std::string> otherOrderhistory = other.getHistoryList();
                for (auto it = otherOrderhistory.begin(); it != otherOrderhistory.end(); it++)
                {
                    m_orderhistory.push_back(*it);
                    m_maphistory[*it] = std::make_shared<T>(*other.getHistory(*it));
                }
                // copy current active ID and set it as active
                m_id = other.getActiveStringId();
                m_active = m_maphistory[m_id];
            }
            return *this;
        }

        template<class T>
        void History<T>::init() {
            m_maphistory["init"] = std::make_shared<T>();
            m_orderhistory.push_back("init");
            setActive("init");
        }
        
        template<class T>
        void History<T>::clear() {
            for (auto it = m_orderhistory.begin(); it != m_orderhistory.end(); it++) {
                m_maphistory[*it]->clear();
            }
            m_orderhistory.clear();
            m_maphistory.clear();
            init();
        }

        template<class T>
        void History<T>::addNewHistory(std::string const& stringID) {
            if (!isHistoryId(stringID)) {
                if (m_orderhistory.size() > 0) {
                    m_maphistory[stringID] = std::make_shared<T>(*m_maphistory[m_orderhistory.back()]);
                    m_orderhistory.push_back(stringID);
                }
                else {
					m_maphistory[stringID] = std::make_shared<T>();
					m_orderhistory.push_back(stringID);
				}
				setActive(stringID);
			}
			else {
				std::stringstream str;
				str << "Can not add new model : " << stringID << " already exists in history." << std::endl;
				throw std::runtime_error(str.str().c_str());
			}

        }

        template<class T>
        bool History<T>::isHistoryId(std::string const& stringID) const {
            return (std::find(m_orderhistory.begin(), m_orderhistory.end(), stringID) != m_orderhistory.end());
        }

        template<class T>
        bool History<T>::resetHistoryTo(std::string const& stringID) {
            if (isHistoryId(stringID)) {
                std::vector<std::string>::reverse_iterator it = m_orderhistory.rbegin();
                while (*it != stringID) {
                    m_maphistory[*it]->clear();
                    m_maphistory.erase(*it);
                    m_orderhistory.pop_back();
                    it = m_orderhistory.rbegin();
                }
                setActive(*it);
                return true;
            }
            else return false;
        }

        //template<class T>
        //bool History<T>::moveTopHistoryTo(std::string const& stringID) {
        //    if (isHistoryId(stringID)) {
        //        T* nd = m_maphistory[m_orderhistory.back()];
        //        m_maphistory.erase(m_maphistory.find(m_orderhistory.back()));
        //        m_orderhistory.pop_back();
        //        std::vector<std::string>::reverse_iterator it = m_orderhistory.rbegin();
        //        while (*it != stringID) {
        //            m_maphistory[*it]->clear();
        //            m_maphistory.erase(*it);
        //            m_orderhistory.pop_back();
        //            it = m_orderhistory.rbegin();
        //        }
        //        m_maphistory[*it]->clear();
        //        m_maphistory.erase(*it);
        //        m_maphistory[*it] = nd;
        //        setActive(*it);
        //        return true;
        //    }
        //    else return false;


        //}

        template<class T>
        void History<T>::renameActiveHistory(std::string const& stringID) {
            if (!isHistoryId(stringID)) {
				std::string stringID2;
				if (m_id.substr(0, 1) == "*" && stringID.substr(0, 1) != "*")
					std::string stringID2 = "*" + stringID;
				else
					stringID2 = stringID;
                std::vector<std::string>::iterator it = std::find(m_orderhistory.begin(), m_orderhistory.end(), m_id);
                std::shared_ptr<T> nd = m_maphistory[*it];
                m_maphistory.erase(*it);
				m_maphistory[stringID2] = nd;
				*it = stringID2;
				setActive(stringID2);
            }
			else {
				std::stringstream str;
				str << "Can not rename current model : " << stringID << " already exists in history." << std::endl;
				throw std::runtime_error(str.str().c_str());
			}
        }

        template<class T>
        std::vector<std::string> const History<T>::getHistoryList() const {
            return m_orderhistory;
        }

        template<class T>
        void History<T>::setActive(std::string const& stringID) {
            if (isHistoryId(stringID)) {
                m_id = stringID;
                m_active = m_maphistory[stringID];
            }
			else {
				std::stringstream str;
				str << "Can not set model : " << stringID << " not exists in history." << std::endl;
				throw std::runtime_error(str.str().c_str());
			}
		}


        template<class T>
        std::shared_ptr<T> History<T>::getHistory(std::string const& stringID) {
            if (isHistoryId(stringID))
                return m_maphistory[stringID];
            else
                return nullptr;
        }

        template<class T>
        std::shared_ptr<T> const History<T>::getHistory(std::string const& stringID) const {
            if (isHistoryId(stringID))
                return m_maphistory.at(stringID);
            else
                return nullptr;
        }


        template<class T>
        std::string History<T>::makeAvailableHistoryName(std::string trame) {
            // find history name that starts with trame
            unsigned int appendNumber = 0;
            while (true) // for overflow protection
            {
                for (auto const& hist : m_orderhistory) {
                    if (trame == hist)
                        appendNumber = appendNumber == 0 ? 1 : appendNumber; // if no number was appended yet, use 1, otherwise keep the highest
                    else {
                        std::size_t pos = hist.find_last_of("_");
                        if (pos != std::string::npos && trame == hist.substr(0, pos)) {// possibliy an auto increment name
                            std::string check = hist.substr(pos + 1);
                            if (check.find_last_not_of("0123456789") == std::string::npos)// check that it has only numbers
                            {
                                if (check.size() > 9) // to prevent overflow, add another "_" until a valid appendnumber can be set
                                {
                                    trame += "_";
                                    continue;
                                }
                                int number = stoi(check); // no need to check for exceptions - we know check has only numbers. only exception can be 
                                if (number >= appendNumber)
                                    appendNumber = number + 1; // set what should be appended -> 1 higher
                            }
                        }
                    }
                }
                break;
            }
            if (appendNumber > 0) {
                return trame + "_" + std::to_string(appendNumber);
            }
            else
                return trame;
        }

    }
}
