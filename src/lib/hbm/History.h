#ifndef PIPER_HISTORY_H
#define PIPER_HISTORY_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <memory>

namespace piper {
    namespace hbm {

        /**
         * \todo add a textual description of an item in the history
         */
        template<class T>
        class History {
        public:

            History();
            ~History();

            History & operator=(const History& other);

            void clear();

            /// \brief Returns the all history string identifiers
            /// 
            /// \return vector of string identifier 
            std::vector<std::string> const getHistoryList() const;

            /// \brief Returns the string identifier to the active of the history
            /// 
            /// \return The string identifier 
            std::string const& getActiveStringId() const { return m_id; }

            /// \brief Returns the string identifier to the current active history
            /// 
            /// \param stringID: The string that identifies the node history
            /// \return returns true if history identified by stringID exists 
            bool isHistoryId(std::string const& stringID) const;

            /// \brief set active a new node history with string identifier. It copies the top history in the new one.
            /// 
            /// \param stringID: The string that identifies the new node history 
            void addNewHistory(std::string const& stringID);

            /// \brief set active the node history identified by a string identifier. it delete all history after this one
            /// 
            /// \param stringID: The string that identifies the node history to set active 
            /// \return returns true if the resquested history is set active 
            bool resetHistoryTo(std::string const& stringID);

            /// \brief set active the node history identified by a string identifier.
            /// 
            /// \param stringID: The string that identifies the node history to set active 
            void setActive(std::string const& stringID);

            /// \brief rename active history
            /// 
            /// \param stringID: new string to identify active history 
            void renameActiveHistory(std::string const& stringID);

            /// \brief get pointer to active history
            ///  
            /// \return pointer to active history 
            std::shared_ptr<T> getActive() { return m_active; }

            /// \brief get pointer to active history
            ///  
            /// \return pointer to active history 
            std::shared_ptr<T> const getActive() const { return m_active; }

            /// \brief get pointer to history with stringID
            /// 
			/// param: stringID identifier of the histroy
            /// \return pointer to history identified by \a stringID
            std::shared_ptr<T> getHistory(std::string const& stringID);

            /// \brief constt pointer to history with stringID
            ///  
            /// \return pointer to active history
            std::shared_ptr<T> const getHistory(std::string const& stringID) const;

            ///// <summary>
            ///// move actual top history to history identified by stringID and delete all histoties between both.
            ///// </summary>
            ///// <param name="stringID">The string that identifies the target history</param>
            ///// <returns>returns true if the resquested history is set active<returns>
            //bool moveTopHistoryTo(std::string const& stringID);


            /// \brief from a proposed name,generate a history name with duplication in history
            /// 
            /// \param trame: The trame to construct available  history string identifier
            std::string makeAvailableHistoryName(std::string const& trame);

        private:
            std::unordered_map<std::string, std::shared_ptr<T>> m_maphistory;
            std::vector<std::string> m_orderhistory;
            std::shared_ptr<T> m_active;
            std::string m_id;

            void init();
        };

    }
}

#endif // PIPER_HISTORY_H
