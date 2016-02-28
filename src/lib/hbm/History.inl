
namespace piper {
    namespace hbm {

        template<class T>
        History<T>::History() {
            std::pair<std::string, Nodes*> newhistory("init", new Nodes());
            m_history.push_back(newhistory);
            setActive("init");
        }

        template<class T>
        History<T>::~History() {
            //clear();
        }

        template<class T>
        void History<T>::clear() {
            for (auto it = m_history.begin(); it != m_history.end(); it++)
                it->second->clear();
            m_history.clear();
            std::pair<std::string, Nodes*> newhistory("init", new Nodes());
            m_history.push_back(newhistory);
            setActive("init");
        }

        template<class T>
        bool History<T>::addNewHistory(std::string const& stringID) {
            if (!isHistoryId(stringID)) {
                if (m_history.size() > 0) {
                    std::pair<std::string, Nodes*> newhistory(stringID, new Nodes(*m_history.back().second));
                    m_history.push_back(newhistory);
                }
                else {
                    std::pair<std::string, Nodes*> newhistory(stringID, new Nodes());
                    m_history.push_back(newhistory);
                }
                return setActive(m_history.back().first);
            }
            else return false;
        }

        template<class T>
        bool History<T>::isHistoryId(std::string const& stringID) const {
            for (auto it = m_history.begin(); it != m_history.end(); it++) {
                if (it->first == stringID)
                    return true;
            }
            return false;
        }

        template<class T>
        bool History<T>::resetActiveTo(std::string const& stringID) {
            if (isHistoryId(stringID)) {
                std::vector<std::pair<std::string, Nodes*>>::reverse_iterator it = m_history.rbegin();
                while (it->first != stringID) {
                    it->second->clear();
                    m_history.pop_back();
                    it = m_history.rbegin();
                }
                setActive(it->first);
                return true;
            }
            else return false;
        }

        template<class T>
        void History<T>::renameActiveHistory(std::string const& stringID) {
            for (auto it = m_history.begin(); it != m_history.end(); it++) {
                if (it->first == m_id) {
                    it->first = stringID;
                    m_id = stringID;
                    break;
                }
            }
        }

        template<class T>
        std::vector<std::string> const History<T>::getHistoryList() const {
            std::vector<std::string> historylist;
            for (auto it = m_history.begin(); it != m_history.end(); it++)
                historylist.push_back(it->first);
            return historylist;
        }

        template<class T>
        bool History<T>::setActive(std::string const& stringID) {
            for (auto it = m_history.begin(); it != m_history.end(); it++) {
                if (it->first == stringID) {
                    m_active = it->second;
                    m_id = it->first;
                    return true;
                }
            }
            return false;
        }

    }
}