#include <iterator>
#include "IdRegistrator.h"


namespace piper {
	namespace hbm {

		//template <typename T>
		//std::map<detail::IdFormat, int, IdFormatCompare > IdRegistrator<T>::m_map_idf_id;
		//template <typename T>
		//std::map<int, detail::IdFormat> IdRegistrator<T>::m_map_id_idf;

		template< typename T>
		void IdRegistrator<T>::clear() {
			m_map_idf_id.clear();
			m_map_id_idf.clear();
		}

		template< typename T>
		bool IdRegistrator<T>::searchId(Id& idpiper, const detail::IdFormat& idf) {
			if (isRegisteredIdFormat(idf)) {
				idpiper = getIdfromIdFormat(idf);
				return true;
			}
			return false;
		}

		template< typename T>
		bool IdRegistrator<T>::searchId(Id& idpiper, const std::string& key, const int& id, const std::string& idstr = "none") {
			detail::IdFormat idf(key, id, idstr);
			return searchId(idpiper, idf);
		}

		template< typename T>
		bool IdRegistrator<T>::searchId(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id = -1) {
			return searchId(idpiper, key, id, idstr);
		}


		template< typename T>
		bool IdRegistrator<T>::searchId(Id& idpiper, const std::set<std::string>& key, const int& id, const std::string& idstr = "none") {
			for (std::set<std::string>::const_iterator it = key.begin(); it != key.end(); ++it) {
				detail::IdFormat idf(*it, id, idstr);
				if (searchId(idpiper, idf))
					return true;
			}
			return false;
		}

		template< typename T>
		bool IdRegistrator<T>::searchId(Id& idpiper, const std::set<std::string>& key, const std::string& idstr, const Id& id = -1) {
			return searchId(idpiper, key, id, idstr);
		}


		template <typename T>
		Id IdRegistrator<T>::getIdfromIdFormat(const detail::IdFormat& idf) {
			return m_map_idf_id[idf];
		}

		template <typename T>
		Id IdRegistrator<T>::getIdfromIdFormat(const detail::IdFormat& idf) const{
			return m_map_idf_id.at(idf);
		}

		template <typename T>
		Id IdRegistrator<T>::getIdfromIdFormat(const std::string& key, const int& id, const std::string& idstr) {
			return getIdfromIdFormat(detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		Id IdRegistrator<T>::getIdfromIdFormat(const std::string& key, const int& id, const std::string& idstr) const {
			return getIdfromIdFormat(detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		Id IdRegistrator<T>::getIdfromIdFormat(const std::string& key, const std::string& idstr, const Id& id) {
			return getIdfromIdFormat(detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		Id IdRegistrator<T>::getIdfromIdFormat(const std::string& key, const std::string& idstr, const Id& id) const{
			return getIdfromIdFormat(detail::IdFormat(key, id, idstr));
		}

		//template <typename T>
		//bool IdRegistrator<T>::isRegisteredIdFormat(const detail::IdFormat& idf) {
		//	return m_map_idf_id.find(idf) != m_map_idf_id.end();
		//}

		template <typename T>
		bool IdRegistrator<T>::isRegisteredIdFormat(const detail::IdFormat& idf) const{
			return m_map_idf_id.find(idf) != m_map_idf_id.end();
		}

		//template <typename T>
		//bool IdRegistrator<T>::isRegisteredIdFormat(const std::string& key, const int& id, const std::string& idstr) {
		//	return IdRegistrator<T>::isRegisteredIdFormat(detail::IdFormat(key, id, idstr));
		//}

		template <typename T>
		bool IdRegistrator<T>::isRegisteredIdFormat(const std::string& key, const int& id, const std::string& idstr) const{
			return IdRegistrator<T>::isRegisteredIdFormat(detail::IdFormat(key, id, idstr));
		}

		//template <typename T>
		//bool IdRegistrator<T>::isRegisteredIdFormat(const std::string& key, const std::string& idstr, const Id& id) {
		//	return IdRegistrator<T>::isRegisteredIdFormat(detail::IdFormat(key, id, idstr));
		//}

		template <typename T>
		bool IdRegistrator<T>::isRegisteredIdFormat(const std::string& key, const std::string& idstr, const Id& id) const{
			return IdRegistrator<T>::isRegisteredIdFormat(detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		bool IdRegistrator<T>::isValidId(const int& id) const {
			return m_map_id_idf.find(id) != m_map_id_idf.end();
		}

		template <typename T>
		bool IdRegistrator<T>::isRegisteredId(const Id& id) const {
			return m_map_id_idf.find(id) != m_map_id_idf.end();
		}

		template <typename T>
		void IdRegistrator<T>::registerIdf(const detail::IdFormat& idf, const Id& id) {
			m_map_idf_id[idf] = id;
			m_map_id_idf[m_map_idf_id[idf]] = idf;
		}


		template <typename T>
		VId IdRegistrator<T>::getIdfromIdFormat(const std::string& key) {
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			std::map<detail::IdFormat, int, detail::IdFormatCompare>::const_iterator it;
			for (it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				if ((it->first).m_k() == key)
					vid.push_back(it->second);
			}
			return vid;
		}

		template <typename T>
		VId IdRegistrator<T>::getIdfromIdFormat(const std::string& key) const{
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			std::map<detail::IdFormat, int, detail::IdFormatCompare>::const_iterator it;
			for (it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				if ((it->first).m_k() == key)
					vid.push_back(it->second);
			}
			return vid;
		}

		template <typename T>
		void IdRegistrator<T>::unregisteredId(const std::vector<Id>& vid) {
			for (std::vector<Id>::const_iterator it = vid.begin(); it != vid.end(); ++it) {
				detail::IdFormat idf;
				idf = m_map_id_idf[*it];
				m_map_id_idf.erase(*it);
				m_map_idf_id.erase(idf);
			}
		}

		template <typename T>
		void IdRegistrator<T>::unregisteredId(const Id& vid) {
			std::vector<Id> vvid;
			vvid.push_back(vid);
			IdRegistrator<T>::unregisteredId(vvid);
		}

		template <typename T>
		size_t IdRegistrator<T>::getMapSize()  {
			return m_map_idf_id.size();
		}

		template <typename T>
		bool IdRegistrator<T>::checkMapSize()  {
			return (m_map_idf_id.size() == m_map_id_idf.size());
		}

		template <typename T>
		void IdRegistrator<T>::serializeIdXml(tinyxml2::XMLElement* element, VId const& vid) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			std::map<int, detail::IdFormat>::const_iterator it;
			int maxSize = 100000;
			int count = 0;
			for (it = m_map_id_idf.begin(); it != m_map_id_idf.end(); ++it) {
				if (std::find(vid.begin(), vid.end(), it->first) != vid.end()) {
					vidpiper.push_back(it->first);
					vidvendor.push_back(it->second.m_id().m_id());
					vidstrvendor.push_back(it->second.m_id().m_idstr());
					vkey.push_back(it->second.m_k());
					count++;
					if (count == maxSize) {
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
						count = 0;
						vidpiper.clear();
						vidvendor.clear();
						vidstrvendor.clear();
						vkey.clear();
					}
				}
			}

			if (count != 0) {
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
		void IdRegistrator<T>::serializeIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			std::map<int, detail::IdFormat>::const_iterator it;
			int maxSize = 100000;
			int count = 0;
			for (it = m_map_id_idf.begin(); it != m_map_id_idf.end(); ++it) {
				vidpiper.push_back(it->first);
				vidvendor.push_back(it->second.m_id().m_id());
				vidstrvendor.push_back(it->second.m_id().m_idstr());
				vkey.push_back(it->second.m_k());
				count++;
				if (count == maxSize) {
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
					count = 0;
					vidpiper.clear();
					vidvendor.clear();
					vidstrvendor.clear();
					vkey.clear();
				}
			}

			if (count != 0) {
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
		void IdRegistrator<T>::parseIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;

			tinyxml2::XMLElement* etlparse = element->FirstChildElement("idPiper");
			while (etlparse != nullptr) {
				VId tmp;
				parseIds(tmp, etlparse);
				vidpiper.insert(vidpiper.end(), tmp.begin(), tmp.end());
				etlparse = etlparse->NextSiblingElement("idPiper");
			}

			etlparse = element->FirstChildElement("idFormat");
			while (etlparse != nullptr) {
				VId tmp;
				parseIds(tmp, etlparse);
				vidvendor.insert(vidvendor.end(), tmp.begin(), tmp.end());
				etlparse = etlparse->NextSiblingElement("idFormat");
			}

			etlparse = element->FirstChildElement("key");
			while (etlparse != nullptr) {
				std::vector<std::string> tmp;
				parseNames(tmp, etlparse);
				vkey.insert(vkey.end(), tmp.begin(), tmp.end());
				etlparse = etlparse->NextSiblingElement("key");
			}

			etlparse = element->FirstChildElement("NameFormat");
			while (etlparse != nullptr) {
				std::vector<std::string> tmp;
				parseNames(tmp, etlparse);
				vidstrvendor.insert(vidstrvendor.end(), tmp.begin(), tmp.end());
				etlparse = etlparse->NextSiblingElement("NameFormat");
			}


			//parseIds(vidpiper, element->FirstChildElement("idPiper"));
			//parseIds(vidvendor, element->FirstChildElement("idFormat"));
			//parseNames(vkey, element->FirstChildElement("key"));
			//parseNames(vidstrvendor, element->FirstChildElement("NameFormat"));
			//
			VId::const_iterator itvidpiper;
			VId::const_iterator itvidvendor = vidvendor.begin();
			std::vector<std::string>::const_iterator itvidstrvendor = vidstrvendor.begin();
			std::vector<std::string>::const_iterator itvkey = vkey.begin();
			for (itvidpiper = vidpiper.begin(); itvidpiper != vidpiper.end(); ++itvidpiper) {
				detail::IdFormat idf(*itvkey, *itvidvendor, *itvidstrvendor);
				registerIdf(idf, *itvidpiper);
				++itvidvendor;
				++itvidstrvendor;
				++itvkey;
			}
		}

		template <typename T>
		std::string IdRegistrator<T>::infoIds() const{
			std::string str;
			std::map<int, detail::IdFormat>::const_iterator it;
			for (it = m_map_id_idf.begin(); it != m_map_id_idf.end(); ++it) {
				std::string strcur = IdRegistrator<T>::infoId(it->first);
				strcur += "\n";
				str += strcur;
			}
			return str;
		}


		template <typename T>
		std::string IdRegistrator<T>::infoId(Id const& id) const {
			std::string str;
			if (isValidId(id)) {
				std::ostringstream oss;
				oss << id << " - ";
				str = oss.str();
				str += m_map_id_idf.at(id).infoId();
			}
			return str;
		}


		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key) {
			VId vid = getIdfromIdFormat(key);
			detail::IdFormat idf;
			if (vid.size() > 0) {
				std::sort(vid.begin(), vid.end());
				idf = detail::IdFormat(key, vid.back() + 1);
			}
			else
				idf = detail::IdFormat(key, 0);
			return registerId(idcomp, idf);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key, const int& id, const std::string& idstr = "none") {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerId(idcomp, idf);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key, const std::string& idstr, const Id& id = -1) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerId(idcomp, idf);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const detail::IdFormat& idf) {
			registerIdf(idf, idcomp);
		}
	}
}
