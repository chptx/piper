#ifndef IDGENERATOR__H
#define IDGENERATOR__H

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

#include<iostream>
#include<string>
#include<map>

namespace piper { 
	namespace hbm {
		namespace detail {
			class IdVendor {

			public:
				IdVendor();
				IdVendor ( const int& id);
				IdVendor ( const std::string& idstr);
				IdVendor ( const int& id, const std::string& idstr);

				bool operator <(const IdVendor& other) const;
				bool operator ==(const IdVendor& other) const;
				bool operator !=(const IdVendor& other) const;
				int m_id() const;
				std::string m_idstr() const;
				std::string infoId() const;

			protected:
				std::string idstr;
				int id;

			};

			class HBM_EXPORT IdFormat {


			public:
				IdFormat();
				IdFormat (const std::string& k, const int& idv, const std::string& idstr="none");
				IdFormat (const std::string& k, const std::string& idstr, const int& idv=-1);
				IdFormat (const std::string& k, const IdVendor& idv);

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
					if(first < second) return true;
					else return false;
				}
			};

		}

		template <typename T>
		class HBM_EXPORT IdGenerator {

			friend class FEModel;

			static std::map<detail::IdFormat, int, detail::IdFormatCompare> m_map_idf_id;
			static std::map<int, detail::IdFormat> m_map_id_idf;
		public:
			IdGenerator();
			~IdGenerator();

			static bool searchId(Id& idpiper, const std::string& key, const int& id, const std::string& idstr="none");
			static bool searchId(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id=-1);
			static bool searchId(Id& idpiper, const std::set<std::string>& key, const int& id, const std::string& idstr="none");
			static bool searchId(Id& idpiper, const std::set<std::string>& key, const std::string& idstr, const Id& id=-1);


			static size_t getMapSize();
			static bool checkMapSize();
			static VId getIdfromIdFormat( const std::string& key);

			static void serializeIdXml(tinyxml2::XMLElement* element);
			static void serializeIdXml(tinyxml2::XMLElement* element, VId const& vid);
			static void parseIdXml(tinyxml2::XMLElement* element);

			static std::string infoIds();

			static unsigned int getcount() {return counter;};
			static int getlastId() {return lastId;};
			static Id getNextId() {return ++lastId;};

		protected:
			static std::string infoId( Id const& id) ;

			static Id getIdfromIdFormat( const detail::IdFormat& idf);
			static Id getIdfromIdFormat( const std::string& key, const int& id, const std::string& idstr="none");
			static Id getIdfromIdFormat( const std::string& key, const std::string& idstr, const Id& id=-1);

			bool static isRegisteredIdFormat( const std::string& key, const int& id, const std::string& idstr="none");
			bool static isRegisteredIdFormat( const std::string& key, const std::string& idstr, const Id& id=-1);
			bool static isRegisteredIdFormat( const detail::IdFormat& idf);

			static bool isValidId(const int& id);

			static void unregisteredId( const std::vector<Id>& vid);
			static void unregisteredId( const Id& vid);

			static void registerIdf( const detail::IdFormat& idf, const Id& id);

			static int lastId;
			static unsigned int counter;
		};

	}
}

#endif
