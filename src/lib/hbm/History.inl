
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
        void History<T>::init() {
            m_maphistory["init"] = new Nodes();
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
        bool History<T>::addNewHistory(std::string const& stringID) {
            if (!isHistoryId(stringID)) {
                if (m_orderhistory.size() > 0) {
                    m_maphistory[stringID] = new Nodes(*m_maphistory[m_orderhistory.back()]);
                    m_orderhistory.push_back(stringID);
                }
                else {
                    m_maphistory[stringID] = new Nodes();
                    m_orderhistory.push_back(stringID);
                }
                return setActive(stringID);
            }
            else return false;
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

        template<class T>
        bool History<T>::moveTopHistoryTo(std::string const& stringID) {
            if (isHistoryId(stringID)) {
                Nodes* nd = m_maphistory[m_orderhistory.back()];
                m_maphistory.erase(m_maphistory.find(m_orderhistory.back()));
                m_orderhistory.pop_back();
                std::vector<std::string>::reverse_iterator it = m_orderhistory.rbegin();
                while (*it != stringID) {
                    m_maphistory[*it]->clear();
                    m_maphistory.erase(*it);
                    m_orderhistory.pop_back();
                    it = m_orderhistory.rbegin();
                }
                m_maphistory[*it]->clear();
                m_maphistory.erase(*it);
                m_maphistory[*it] = nd;
                setActive(*it);
                return true;
            }
            else return false;


        }

        template<class T>
        void History<T>::renameActiveHistory(std::string const& stringID) {
            if (!isHistoryId(stringID)) {
                std::vector<std::string>::iterator it = std::find(m_orderhistory.begin(), m_orderhistory.end(), m_id);
                Nodes* nd = m_maphistory[*it];
                m_maphistory.erase(*it);
                m_maphistory[stringID] = nd;

                *it = stringID;
            }
        }

        template<class T>
        std::vector<std::string> const History<T>::getHistoryList() const {
            return m_orderhistory;
        }

        template<class T>
        bool History<T>::setActive(std::string const& stringID) {
            if (isHistoryId(stringID)) {
                m_id = stringID;
                m_active = m_maphistory[stringID];
                return true;
            }
            else return false;
        }


        template<class T>
        T* History<T>::getHistory(std::string const& stringID) {
            if (isHistoryId(stringID))
                return m_maphistory[stringID];
            else
                return nullptr;
        }

        template<class T>
        T const* History<T>::getHistory(std::string const& stringID) const {
            if (isHistoryId(stringID))
                return m_maphistory.at(stringID);
            else
                return nullptr;
        }
    }
}