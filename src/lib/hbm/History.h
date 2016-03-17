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

namespace piper {
    namespace hbm {

        template<class T>
        class History {
        public:

            History();
            ~History();

            void clear();

            /// <summary>
            /// Returns the all history string identifiers
            /// </summary>
            /// <returns>vector string identifier</returns>
            std::vector<std::string> const getHistoryList() const;

            /// <summary>
            /// Returns the string identifier to the active of the history
            /// </summary>
            /// <returns>The string identifier</returns>
            std::string const& getActiveStringId() const { return m_id; }

            /// <summary>
            /// Returns the string identifier to the current active history
            /// </summary>
            /// <param name="stringID">The string that identifies the node history</param>
            /// <returns>returns true if history identified by stringID exists<returns>
            bool isHistoryId(std::string const& stringID) const;

            /// <summary>
            /// set active a new node history with string identifier. It copies the top history in the new one.
            /// </summary>
            /// <param name="stringID">The string that identifies the new node history</param>
            /// <returns>returns true if the new history is set active<returns>
            bool addNewHistory(std::string const& stringID);

            /// <summary>
            /// set active the node history identified by a string identifier. it delete all history after this one
            /// </summary>
            /// <param name="stringID">The string that identifies the node history to set active</param>
            /// <returns>returns true if the resquested history is set active<returns>
            bool resetHistoryTo(std::string const& stringID);

            /// <summary>
            /// set active the node history identified by a string identifier.
            /// </summary>
            /// <param name="stringID">The string that identifies the node history to set active</param>
            /// <returns>returns true if the resquested history is set active<returns>
            bool setActive(std::string const& stringID);

            /// <summary>
            /// rename active history
            /// </summary>
            /// <param name="stringID">new string to identify active history</param>
            void renameActiveHistory(std::string const& stringID);

            /// <summary>
            /// get pointer to active history
            /// </summary>
            /// <return>pointer to active history</return>
            T* getActive() { return m_active; };

            /// <summary>
            /// get pointer to active history
            /// </summary>
            /// <return>pointer to active history</return>
            T const* getActive() const { return m_active; };

            /// <summary>
            /// get pointer to history with stringID
            /// </summary>
            /// <return>pointer to active history</return>
            T* getHistory(std::string const& stringID);

            /// <summary>
            /// constt pointer to history with stringID
            /// </summary>
            /// <return>pointer to active history</return>
            T const* getHistory(std::string const& stringID) const;

            /// <summary>
            /// move actual top history to history identified by stringID and delete all histoties between both.
            /// </summary>
            /// <param name="stringID">The string that identifies the target history</param>
            /// <returns>returns true if the resquested history is set active<returns>
            bool moveTopHistoryTo(std::string const& stringID);


            /// <summary>
            /// from a proposed name,generate a history name with duplication in history
            /// </summary>
            /// <param name="stringID">The string that identifies the porposed name history</param>
            std::string makeAvailableHistroyName(std::string const& trame);

        private:
            std::unordered_map<std::string, T*> m_maphistory;
            std::vector<std::string> m_orderhistory;
            T* m_active;
            std::string m_id;

            void init();
        };

    }
}
#include "History.inl"

#endif // PIPER_HISTORY_H
