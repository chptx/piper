#ifndef IDREGISTATOR__H
#define IDREGISTATOR__H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "xmlTools.h"
#include "types.h"

#include <iostream>
#include <string>
#include <map>

namespace piper {
	namespace hbm {
		namespace detail {
			class IdVendor {

			public:
				IdVendor();
				IdVendor(const int& id);
				IdVendor(const std::string& idstr);
				IdVendor(const int& id, const std::string& idstr);

				bool operator <(const IdVendor& other) const;
				bool operator ==(const IdVendor& other) const;
				bool operator !=(const IdVendor& other) const;
				Id m_id() const;
				std::string m_idstr() const;
				std::string infoId() const;

			protected:
				std::string idstr;
				int id;

			};

			class HBM_EXPORT IdFormat {


			public:
				IdFormat();
				IdFormat(const std::string& k, const int& idv, const std::string& idstr = "none");
				IdFormat(const std::string& k, const std::string& idstr, const int& idv = -1);
				IdFormat(const std::string& k, const IdVendor& idv);

				bool operator <(const IdFormat& other) const;

				bool operator ==(const IdFormat& other) const;

				bool operator !=(const IdFormat& other) const;

				std::string m_k() const;
				const IdVendor& m_id() const;

				std::string infoId() const;

			protected:
				std::string k;
				IdVendor idv;

			};


			struct IdFormatCompare {
				bool operator() (const IdFormat& first, const IdFormat& second){
					if (first < second) return true;
					else return false;
				}
			};

		}

		template <typename T>
		class HBM_EXPORT IdRegistrator {

			friend class FEModel;

			std::map<detail::IdFormat, int, detail::IdFormatCompare> m_map_idf_id;
			std::map<int, detail::IdFormat> m_map_id_idf;
		public:
			IdRegistrator() {};
			~IdRegistrator() {};
			void clear();

			bool searchId(Id& idpiper, const detail::IdFormat& idf);
			bool searchId(Id& idpiper, const std::string& key, const int& id, const std::string& idstr = "none");
			bool searchId(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id = -1);
			bool searchId(Id& idpiper, const std::string& key, const std::string& idstr, const int& id);


			bool searchId(Id& idpiper, const std::set<std::string>& key, const int& id, const std::string& idstr = "none");
			bool searchId(Id& idpiper, const std::set<std::string>& key, const std::string& idstr, const Id& id = -1);
			bool searchId(Id& idpiper, const std::set<std::string>& key, const std::string& idstr, const int& id);


			size_t getMapSize();
			bool checkMapSize();

			/// serialize register id
			void serializeIdXml(tinyxml2::XMLElement* element);
			/// serialize  register only ids in vid
			void serializeIdXml(tinyxml2::XMLElement* element, VId const& vid);
			void parseIdXml(tinyxml2::XMLElement* element);

			std::string infoIds() const;

		protected:
			std::string infoId(Id const& id) const;

			/// register a id component associated with Key (can be a module, a FE keyword...)
			void registerId(const Id& idcomp, const std::string& key);
			/// register a id component associated with Key (can be a module, a FE keyword...), a integer Id and a string name
			void registerId(const Id& idcomp, const std::string& key, const int& id, const std::string& idstr = "none");
			/// register a id component associated with Key (can be a module, a FE keyword...), a integer Id and a string name
			void registerId(const Id& idcomp, const std::string& key, const std::string& idstr, const Id& id = -1);
			void registerId(const Id& idcomp, const detail::IdFormat& idf);

			VId getIdfromIdFormat(const std::string& key);
			Id getIdfromIdFormat(const detail::IdFormat& idf);
			Id getIdfromIdFormat(const std::string& key, const int& id, const std::string& idstr = "none");
			Id getIdfromIdFormat(const std::string& key, const std::string& idstr, const Id& id = -1);

			VId getIdfromIdFormat(const std::string& key) const;
			Id getIdfromIdFormat(const detail::IdFormat& idf) const;
			Id getIdfromIdFormat(const std::string& key, const int& id, const std::string& idstr = "none") const;
			Id getIdfromIdFormat(const std::string& key, const std::string& idstr, const Id& id = -1) const;

			//bool isRegisteredIdFormat(const detail::IdFormat& idf);
			//bool isRegisteredIdFormat(const std::string& key, const int& id, const std::string& idstr = "none");
			//bool isRegisteredIdFormat(const std::string& key, const std::string& idstr, const Id& id = -1);

			bool isRegisteredIdFormat(const detail::IdFormat& idf) const;
			bool isRegisteredIdFormat(const std::string& key, const int& id, const std::string& idstr = "none") const;
			bool isRegisteredIdFormat(const std::string& key, const std::string& idstr, const Id& id = -1) const;

			bool isRegisteredId(const Id& id) const;

			bool isValidId(const int& id) const;

			void unregisteredId(const std::vector<Id>& vid);
			void unregisteredId(const Id& vid);

			void registerIdf(const detail::IdFormat& idf, const Id& id);

		};

	}
}
#endif
