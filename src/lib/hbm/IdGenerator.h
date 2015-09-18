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

#include "MeshComponent.h"
#include "xmlTools.h"
#include "types.h"

#include<iostream>
#include<string>

namespace piper { 
	namespace hbm {

    /** Id from the original FE format, to update original FEM file.
     */
    class IdVendor {
		public:
			IdVendor(): idstr("none"), id(-1) {};
			IdVendor ( const unsigned int& id): idstr("none"), id(id) {}
			IdVendor ( const std::string& idstr): idstr(idstr), id(-1) {}
			IdVendor ( const unsigned int& id, const std::string& idstr): idstr(idstr), id(id) {}

            bool operator <(const IdVendor& other) const {
				if (idstr.compare(other.idstr)==0)
					return id<other.id;
				return idstr.compare(other.idstr)<0;
			}
            bool operator ==(const IdVendor& other) const {
				return ((idstr==other.idstr) && (id==other.id));
			}
            bool operator !=(const IdVendor& other) const {
				return (!(*this==other));
			}
			int m_id() const {return id;};
			std::string m_idstr() const {return idstr;};
			std::string IdVendorstring() const;

		protected:
			std::string idstr;
			int id;

		};

		struct IdVendorCompare {
			bool operator() (const IdVendor& first, const IdVendor& second){
				if(first < second) return true;
				else return false;
			}
		};


		class HBM_EXPORT IdFormat {
		public:
            IdFormat() {}
			IdFormat (const std::string& k, const unsigned int& idv): k(k), id(IdVendor(idv))  {}
			IdFormat (const std::string& k, const std::string& idstr): k(k), id(IdVendor(idstr))  {}
			IdFormat (const std::string& k, const unsigned int& idv, const std::string& idstr):k(k), id(IdVendor(idv, idstr)) {}
			IdFormat (const std::string& k, const IdVendor& idv):k(k), id(idv) {}

            bool operator <(const IdFormat& other) const {
				if (k.compare(other.k)==0)
					return id < other.id;
				return k.compare(other.k)<0;
			}
            bool operator ==(const IdFormat& other) const {
				return ((k==other.k) && (id == other.id));
			}
            bool operator !=(const IdFormat& other) const {
				return (!(*this==other));
			}
			std::string m_k() const {return k;};
			const IdVendor& m_id() const {return id;};

			std::string IdFormatstring() const;

		protected:
			std::string k;
			IdVendor id;
		};


		struct IdFormatCompare {
			bool operator() (const IdFormat& first, const IdFormat& second){
				if(first < second) return true;
				else return false;
			}
		};


		template <typename T>
		class HBM_EXPORT IdGenerator {
			static std::map<IdFormat, unsigned int, IdFormatCompare> m_map_idf_id;
			static std::map<unsigned int, IdFormat> m_map_id_idf;
			static unsigned cs_count_;
		public:
			IdGenerator( const std::string& k, const unsigned int& id) {
				++cs_count_;
				// register idFormat
				IdFormat idf(k, id);
				registerIdf( idf, count());
			}
			IdGenerator( const std::string& k, const std::string& id) {
				++cs_count_;
				// register idFormat
				IdFormat idf(k, id);
				registerIdf( idf, count());
			}
			IdGenerator() {
				//++cs_count_; 
			}
			IdGenerator( IdGenerator const& other) {
				//++cs_count_; 
			}
			static void registerIdf( const IdFormat& idf, const Id& id) {
				m_map_idf_id[idf] = id;
				m_map_id_idf[m_map_idf_id[idf]] = idf;
			}
			virtual ~IdGenerator() {
			}

			static unsigned int count() { return cs_count_; }
			static size_t getMapSize();
			static bool checkMapSize();
			static IdFormat getIdFormat(const unsigned int& id) {return m_map_id_idf[id];}
			static Id getIdfromIdFormat( const IdFormat& idf) {
				if ( !isRegisteredIdFormat( idf)) {
					++cs_count_;
					registerIdf( idf, count());
				}
				return m_map_idf_id[idf];
			}
			static Id getIdfromIdFormat( const std::string& key, const unsigned int& id) {
				return getIdfromIdFormat( IdFormat( key, id)); 
			}
			static Id getIdfromIdFormat( const std::string& key, const std::string& name) {
				return getIdfromIdFormat( IdFormat( key, name)); 
			}
			static Id getIdfromIdFormat( const std::string& key, const IdVendor& idv) {
				return getIdfromIdFormat( IdFormat( key, idv)); 
			}
			static VId getIdfromIdFormat( const std::string& key);

			bool static isRegisteredIdFormat( const IdFormat& idf) {
				return m_map_idf_id.find(idf)!=m_map_idf_id.end();
			}
			bool static isRegisteredIdFormat( const std::string& key, const unsigned int& id) {
				return IdGenerator<T>::isRegisteredIdFormat( IdFormat( key, id));
			}
			bool static isRegisteredIdFormat( const std::string& key, const std::string& name) {
				return IdGenerator<T>::isRegisteredIdFormat( IdFormat( key, name));
			}
			bool static isRegisteredIdFormat( const std::string& key, const IdVendor& idv) {
				return IdGenerator<T>::isRegisteredIdFormat( IdFormat( key, idv));
			}
			static bool isValidId(const unsigned int& id) {
				return m_map_id_idf.find(id)!=m_map_id_idf.end();
			}

			static void unregisteredId( const std::vector<Id>& vid);
			static void unregisteredId( const Id& vid);

			static void serializeIdXml(tinyxml2::XMLElement* element);
			static void serializeIdXml(tinyxml2::XMLElement* element, VId const& vid);
			static void parseIdXml(tinyxml2::XMLElement* element);
		};

	}
}

#endif
