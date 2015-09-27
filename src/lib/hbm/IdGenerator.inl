#include <iterator>
#include "IdGenerator.h"

namespace piper {
	namespace hbm {

		template <typename T>
		int IdGenerator<T>::lastId =-1;
		template <typename T>
		unsigned int IdGenerator<T>::counter =0;

		template <typename T>
		std::map<detail::IdFormat, int, detail::IdFormatCompare > IdGenerator<T>::m_map_idf_id;
		template <typename T>
		std::map<int, detail::IdFormat> IdGenerator<T>::m_map_id_idf;


		template <typename T>
		IdGenerator<T>::IdGenerator( ) {
			++counter;
		}

		template <typename T>
		IdGenerator<T>::~IdGenerator( ) {

		}


		template< typename T>
		bool IdGenerator<T>::searchId(Id& idpiper, const std::set<std::string>& key, const int& id, const std::string& idstr="none") {
			for(std::set<std::string>::const_iterator it=key.begin(); it!=key.end(); ++it) {
				if (T::isRegisteredIdFormat(*it, id, idstr)) {
					idpiper =  T::getIdfromIdFormat( *it, id, idstr);
					return true;
				}
			}
			return false;
		}

		template< typename T>
		bool IdGenerator<T>::searchId(Id& idpiper, const std::set<std::string>& key, const std::string& idstr, const Id& id=-1) {
			for(std::set<std::string>::const_iterator it=key.begin(); it!=key.end(); ++it) {
				if (T::isRegisteredIdFormat(*it, id, idstr)) {
					idpiper =  T::getIdfromIdFormat( *it, id, idstr);
					return true;
				}
			}
			return false;
		}

		template< typename T>
		bool IdGenerator<T>::searchId(Id& idpiper, const std::string& key, const int& id, const std::string& idstr="none") {
			if (T::isRegisteredIdFormat(key, id, idstr)) {
				idpiper =  T::getIdfromIdFormat( key, id, idstr);
				return true;
			}
			return false;
		}

		template< typename T>
		bool IdGenerator<T>::searchId(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id=-1) {
			if (T::isRegisteredIdFormat(key, id, idstr)) {
				idpiper =  T::getIdfromIdFormat( key, id, idstr);
				return true;
			}
			return false;
		}

		template <typename T>
		Id IdGenerator<T>::getIdfromIdFormat( const detail::IdFormat& idf) {
			if ( !isRegisteredIdFormat( idf)) {
				++lastId;
				registerIdf( idf, lastId);
			}
			return m_map_idf_id[idf];
		}

		template <typename T>
		Id IdGenerator<T>::getIdfromIdFormat( const std::string& key, const int& id, const std::string& idstr) {
			return getIdfromIdFormat( detail::IdFormat( key, id, idstr)); 
		}

		template <typename T>
		Id IdGenerator<T>::getIdfromIdFormat( const std::string& key, const std::string& idstr, const Id& id) {
			return getIdfromIdFormat( detail::IdFormat( key, id, idstr)); 
		}

		template <typename T>
		bool IdGenerator<T>::isRegisteredIdFormat( const detail::IdFormat& idf) {
			return m_map_idf_id.find(idf)!=m_map_idf_id.end();
		}

		template <typename T>
		bool IdGenerator<T>::isRegisteredIdFormat( const std::string& key, const int& id, const std::string& idstr) {
			return IdGenerator<T>::isRegisteredIdFormat( detail::IdFormat( key, id, idstr));
		}

		template <typename T>
		bool IdGenerator<T>::isRegisteredIdFormat( const std::string& key, const std::string& idstr, const Id& id) {
			return IdGenerator<T>::isRegisteredIdFormat( detail::IdFormat( key, id, idstr));
		}

		template <typename T>
		bool IdGenerator<T>::isValidId(const int& id) {
			return m_map_id_idf.find(id)!=m_map_id_idf.end();
		}


		template <typename T>
		void IdGenerator<T>::registerIdf( const detail::IdFormat& idf, const Id& id) {
			m_map_idf_id[idf] = id;
			m_map_id_idf[m_map_idf_id[idf]] = idf;
		}


		template <typename T>
		VId IdGenerator<T>::getIdfromIdFormat( const std::string& key) {
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			std::map<detail::IdFormat, int, detail::IdFormatCompare>::const_iterator it;
			for (it=m_map_idf_id.begin(); it!=m_map_idf_id.end(); ++it) {
				if ((it->first).m_k() == key)
					vid.push_back( it->second);
			}
			return vid;
		}

		template <typename T>
		void IdGenerator<T>::unregisteredId( const std::vector<Id>& vid) {			
			for (std::vector<Id>::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
				detail::IdFormat idf;
				idf =  m_map_id_idf[ *it];
				m_map_id_idf.erase( *it);
				m_map_idf_id.erase ( idf);
			}
		}

		template <typename T>
		void IdGenerator<T>::unregisteredId( const Id& vid) {	
			std::vector<Id> vvid;
			vvid.push_back( vid);
			IdGenerator<T>::unregisteredId( vvid);
		}

		template <typename T>
		size_t IdGenerator<T>::getMapSize()  {
			return m_map_idf_id.size();
		}

		template <typename T>
		bool IdGenerator<T>::checkMapSize()  {
			return (m_map_idf_id.size() == m_map_id_idf.size()) ;
		}

		template <typename T>
		void IdGenerator<T>::serializeIdXml(tinyxml2::XMLElement* element, VId const& vid) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			std::map<int, detail::IdFormat>::const_iterator it;
			int maxSize=100000;
			int count=0;
			for (it=m_map_id_idf.begin(); it!=m_map_id_idf.end(); ++it ) {
				if (std::find(vid.begin(), vid.end(), it->first)!=vid.end()) {
					vidpiper.push_back( it->first);
					vidvendor.push_back( it->second.m_id().m_id());
					vidstrvendor.push_back( it->second.m_id().m_idstr());
					vkey.push_back( it->second.m_k());
					count++;
					if (count==maxSize) {
						tinyxml2::XMLElement* xmlIdpiper;
						xmlIdpiper = element->GetDocument()->NewElement("idPiper");
						serializeIds(xmlIdpiper, vidpiper);
						element->InsertEndChild(xmlIdpiper);

						tinyxml2::XMLElement* xmlIdformat;
						xmlIdformat = element->GetDocument()->NewElement("idFormat");
						serializeIds(xmlIdformat, vidvendor);
						element->InsertEndChild(xmlIdformat);

						tinyxml2::XMLElement* xmlName;
						xmlName = element->GetDocument()->NewElement("NameFormat");
						serializeStr(xmlName, vidstrvendor);
						element->InsertEndChild(xmlName);

						tinyxml2::XMLElement* xmlKey;
						xmlKey = element->GetDocument()->NewElement("key");
						serializeStr(xmlKey, vkey);			
						element->InsertEndChild(xmlKey);


						//clear
						count=0;
						vidpiper.clear();
						vidvendor.clear();
						vidstrvendor.clear();
						vkey.clear();
					}
				}
			}

			if (count!=0) {
				tinyxml2::XMLElement* xmlIdpiper;
				xmlIdpiper = element->GetDocument()->NewElement("idPiper");
				serializeIds(xmlIdpiper, vidpiper);
				element->InsertEndChild(xmlIdpiper);

				tinyxml2::XMLElement* xmlIdformat;
				xmlIdformat = element->GetDocument()->NewElement("idFormat");
				serializeIds(xmlIdformat, vidvendor);
				element->InsertEndChild(xmlIdformat);

				tinyxml2::XMLElement* xmlName;
				xmlName = element->GetDocument()->NewElement("NameFormat");
				serializeStr(xmlName, vidstrvendor);
				element->InsertEndChild(xmlName);

				tinyxml2::XMLElement* xmlKey;
				xmlKey = element->GetDocument()->NewElement("key");
				serializeStr(xmlKey, vkey);			
				element->InsertEndChild(xmlKey);
			}
		}

		template <typename T>
		void IdGenerator<T>::serializeIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			std::map<int, detail::IdFormat>::const_iterator it;
			int maxSize=100000;
			int count=0;
			for (it=m_map_id_idf.begin(); it!=m_map_id_idf.end(); ++it ) {
				vidpiper.push_back( it->first);
				vidvendor.push_back( it->second.m_id().m_id());
				vidstrvendor.push_back( it->second.m_id().m_idstr());
				vkey.push_back( it->second.m_k());
				count++;
				if (count==maxSize) {
					tinyxml2::XMLElement* xmlIdpiper;
					xmlIdpiper = element->GetDocument()->NewElement("idPiper");
					serializeIds(xmlIdpiper, vidpiper);
					element->InsertEndChild(xmlIdpiper);

					tinyxml2::XMLElement* xmlIdformat;
					xmlIdformat = element->GetDocument()->NewElement("idFormat");
					serializeIds(xmlIdformat, vidvendor);
					element->InsertEndChild(xmlIdformat);

					tinyxml2::XMLElement* xmlName;
					xmlName = element->GetDocument()->NewElement("NameFormat");
					serializeStr(xmlName, vidstrvendor);
					element->InsertEndChild(xmlName);

					tinyxml2::XMLElement* xmlKey;
					xmlKey = element->GetDocument()->NewElement("key");
					serializeStr(xmlKey, vkey);			
					element->InsertEndChild(xmlKey);


					//clear
					count=0;
					vidpiper.clear();
					vidvendor.clear();
					vidstrvendor.clear();
					vkey.clear();
				}
			}

			if (count!=0) {
				tinyxml2::XMLElement* xmlIdpiper;
				xmlIdpiper = element->GetDocument()->NewElement("idPiper");
				serializeIds(xmlIdpiper, vidpiper);
				element->InsertEndChild(xmlIdpiper);

				tinyxml2::XMLElement* xmlIdformat;
				xmlIdformat = element->GetDocument()->NewElement("idFormat");
				serializeIds(xmlIdformat, vidvendor);
				element->InsertEndChild(xmlIdformat);

				tinyxml2::XMLElement* xmlName;
				xmlName = element->GetDocument()->NewElement("NameFormat");
				serializeStr(xmlName, vidstrvendor);
				element->InsertEndChild(xmlName);

				tinyxml2::XMLElement* xmlKey;
				xmlKey = element->GetDocument()->NewElement("key");
				serializeStr(xmlKey, vkey);			
				element->InsertEndChild(xmlKey);
			}
		}


		template <typename T>
		std::string IdGenerator<T>::infoIds() {
			std::string str;
			std::map<int, detail::IdFormat>::const_iterator it;
			for(it=m_map_id_idf.begin(); it!=m_map_id_idf.end(); ++it) {
				std::string strcur = IdGenerator<T>::infoId( it->first);
				strcur += "\n";
				str += strcur;
			}
			return str;
		}


		template <typename T>
		std::string IdGenerator<T>::infoId( Id const& id) {
			std::string str;
			if (isValidId( id)) {
				std::ostringstream oss;
				oss << id << " - ";
				str = oss.str();
				str +=	m_map_id_idf[id].infoId();
			}
			return str;
		}


		template <typename T>
		void IdGenerator<T>::parseIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;

			tinyxml2::XMLElement* etlparse = element->FirstChildElement("idPiper");
			while ( etlparse != nullptr) {
				VId tmp;
				parseIds(tmp, etlparse);
				vidpiper.insert( vidpiper.end(), tmp.begin(), tmp.end() );
				etlparse = etlparse->NextSiblingElement("idPiper");
			}

			etlparse = element->FirstChildElement("idFormat");
			while ( etlparse != nullptr) {
				VId tmp;
				parseIds(tmp, etlparse);
				vidvendor.insert( vidvendor.end(), tmp.begin(), tmp.end() );
				etlparse = etlparse->NextSiblingElement("idFormat");
			}

			etlparse = element->FirstChildElement("key");
			while ( etlparse != nullptr) {
				std::vector<std::string> tmp;
				parseNames(tmp, etlparse);
				vkey.insert( vkey.end(), tmp.begin(), tmp.end() );
				etlparse = etlparse->NextSiblingElement("key");
			}

			etlparse = element->FirstChildElement("NameFormat");
			while ( etlparse != nullptr) {
				std::vector<std::string> tmp;
				parseNames(tmp, etlparse);
				vidstrvendor.insert( vidstrvendor.end(), tmp.begin(), tmp.end() );
				etlparse = etlparse->NextSiblingElement("NameFormat");
			}


			//parseIds(vidpiper, element->FirstChildElement("idPiper"));
			//parseIds(vidvendor, element->FirstChildElement("idFormat"));
			//parseNames(vkey, element->FirstChildElement("key"));
			//parseNames(vidstrvendor, element->FirstChildElement("NameFormat"));
			//
			VId::const_iterator itvidpiper;
			VId::const_iterator itvidvendor=vidvendor.begin();
			std::vector<std::string>::const_iterator itvidstrvendor=vidstrvendor.begin();
			std::vector<std::string>::const_iterator itvkey=vkey.begin();
			for (itvidpiper=vidpiper.begin(); itvidpiper!=vidpiper.end(); ++itvidpiper) {
				detail::IdFormat idf( *itvkey, *itvidvendor, *itvidstrvendor);
				registerIdf( idf, *itvidpiper);
				++itvidvendor;
				++itvidstrvendor;
				++itvkey;
			}
			if (vidpiper.size() > 0) {
				lastId = vidpiper.back();
			}
			else
				lastId = -1;



		}

	}
}
