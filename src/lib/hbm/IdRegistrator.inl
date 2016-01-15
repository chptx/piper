#include <iterator>
#include "IdRegistrator.h"


namespace piper {
	namespace hbm {

		template< typename T>
		void IdRegistrator<T>::clear() {
			m_map_idf_id.clear();
			//m_map_id_idf.clear();
		}



		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) {
			map_idf::const_iterator it = m_map_idf_id.find(idf);
			if (it == m_map_idf_id.end()) return false;
			else {
				idpiper = it->second;
				return true;
			}
		}

		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) const{
			map_idf::const_iterator it = m_map_idf_id.find(idf);
			if (it == m_map_idf_id.end()) return false;
			else {
				idpiper = it->second;
				return true;
			}
		}

		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const std::string& key, const int& id, const std::string& idstr) {
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const std::string& key, const int& id, const std::string& idstr) const {
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id) {
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id) const{
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

        template <typename T>
        void IdRegistrator<T>::getId_FE(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const {
			for (auto it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				if (it->second == idpiper) {
					detail::IdFormat idf = it->first;
					key = idf.k;
					id = idf.idv.id;
					if (idf.idv.idstr != "none")
						idstr = "";
					else
						idstr = idf.idv.idstr;
					return;
				}
			}
        }

        template <typename T>
        void IdRegistrator<T>::getId_FE(const Id& idpiper, std::string& key, std::string& idstr, Id& id) const {
            getId_FE(idpiper, key, idstr, id);
        }
        
        
        
  //      template <typename T>
		//bool IdRegistrator<T>::isRegisteredIdFormat(const detail::IdFormat& idf) const{
		//	return m_map_idf_id.find(idf) != m_map_idf_id.end();
		//}


		//template <typename T>
		//bool IdRegistrator<T>::isRegisteredIdFormat(const std::string& key, const int& id, const std::string& idstr) const{
		//	return IdRegistrator<T>::isRegisteredIdFormat(detail::IdFormat(key, id, idstr));
		//}

		//template <typename T>
		//bool IdRegistrator<T>::isRegisteredIdFormat(const std::string& key, const std::string& idstr, const Id& id) const{
		//	return IdRegistrator<T>::isRegisteredIdFormat(detail::IdFormat(key, id, idstr));
		//}

		//template <typename T>
		//bool IdRegistrator<T>::isValidId(const int& id) const {
		//	return m_map_id_idf.find(id) != m_map_id_idf.end();
		//}

		//template <typename T>
		//bool IdRegistrator<T>::isRegisteredId(const Id& id) const {
		//	return m_map_id_idf.find(id) != m_map_id_idf.end();
		//}

		template <typename T>
		void IdRegistrator<T>::registerIdf(detail::IdFormat& idf, const Id& id) {
			idf.idpiper = id;
			m_map_idf_id[idf] = id;
			//m_map_id_idf[id] = idf;
		}


		template <typename T>
		VId IdRegistrator<T>::getIdfromIdFormat(const std::string& key) {
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			map_idf::const_iterator it;
			for (it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				if ((it->first).k == key)
					vid.push_back(it->second);
			}
			return vid;
		}

		template <typename T>
		VId IdRegistrator<T>::getIdfromIdFormat(const std::string& key) const{
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			map_idf::const_iterator it;
			for (it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				if ((it->first).k == key)
					vid.push_back(it->second);
			}
			return vid;
		}

		template <typename T>
		void IdRegistrator<T>::unregisteredId(const std::vector<Id>& vid) {
			for (std::vector<Id>::const_iterator it = vid.begin(); it != vid.end(); ++it) {
				for (auto itt = m_map_idf_id.begin(); itt != m_map_idf_id.end();) {
					if (itt->second == *it)
						m_map_idf_id.erase(itt++);
					else
						++itt;
				}
			}
		}

		template <typename T>
		void IdRegistrator<T>::unregisteredId(const Id& vid) {
			std::vector<Id> vvid;
			vvid.push_back(vid);
			IdRegistrator<T>::unregisteredId(vvid);
		}

		//template <typename T>
		//void IdRegistrator<T>::serializeIdXml(tinyxml2::XMLElement* element, VId const& vid) {
		//	VId vidpiper, vidvendor;
		//	std::vector<std::string> vkey, vidstrvendor;
		//	map_id::const_iterator it;
		//	int maxSize = 100000;
		//	int count = 0;
		//	for (it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
		//		if (std::find(vid.begin(), vid.end(), it->first) != vid.end()) {
		//			vidpiper.push_back(it->first);
		//			vidvendor.push_back(it->second.idv.id);
		//			vidstrvendor.push_back(it->second.idv.idstr);
		//			vkey.push_back(it->second.k);
		//			count++;
		//			if (count == maxSize) {
		//				tinyxml2::XMLElement* xmlIdpiper;
		//				xmlIdpiper = element->GetDocument()->NewElement("idPiper");
		//				serializeIds(xmlIdpiper, vidpiper);
		//				element->InsertEndChild(xmlIdpiper);

		//				tinyxml2::XMLElement* xmlIdformat;
		//				xmlIdformat = element->GetDocument()->NewElement("idFormat");
		//				serializeIds(xmlIdformat, vidvendor);
		//				element->InsertEndChild(xmlIdformat);

		//				tinyxml2::XMLElement* xmlName;
		//				xmlName = element->GetDocument()->NewElement("NameFormat");
		//				serializeStr(xmlName, vidstrvendor);
		//				element->InsertEndChild(xmlName);

		//				tinyxml2::XMLElement* xmlKey;
		//				xmlKey = element->GetDocument()->NewElement("key");
		//				serializeStr(xmlKey, vkey);
		//				element->InsertEndChild(xmlKey);


		//				//clear
		//				count = 0;
		//				vidpiper.clear();
		//				vidvendor.clear();
		//				vidstrvendor.clear();
		//				vkey.clear();
		//			}
		//		}
		//	}

		//	if (count != 0) {
		//		tinyxml2::XMLElement* xmlIdpiper;
		//		xmlIdpiper = element->GetDocument()->NewElement("idPiper");
		//		serializeIds(xmlIdpiper, vidpiper);
		//		element->InsertEndChild(xmlIdpiper);

		//		tinyxml2::XMLElement* xmlIdformat;
		//		xmlIdformat = element->GetDocument()->NewElement("idFormat");
		//		serializeIds(xmlIdformat, vidvendor);
		//		element->InsertEndChild(xmlIdformat);

		//		tinyxml2::XMLElement* xmlName;
		//		xmlName = element->GetDocument()->NewElement("NameFormat");
		//		serializeStr(xmlName, vidstrvendor);
		//		element->InsertEndChild(xmlName);

		//		tinyxml2::XMLElement* xmlKey;
		//		xmlKey = element->GetDocument()->NewElement("key");
		//		serializeStr(xmlKey, vkey);
		//		element->InsertEndChild(xmlKey);
		//	}
		//}

		template <typename T>
		void IdRegistrator<T>::serializeIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			int maxSize = 100000;
			int count = 0;
			for (auto it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				vidpiper.push_back(it->second);
				vidvendor.push_back(it->first.idv.id);
				vidstrvendor.push_back(it->first.idv.idstr);
				vkey.push_back(it->first.k);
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
			for (auto it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				std::string strcur;
				std::ostringstream oss;
				oss << it->second << " - ";
				strcur = oss.str();
				strcur += it->first.infoId();
				strcur += "\n";
				str += strcur;
			}
			return str;
		}


		template <typename T>
		std::string IdRegistrator<T>::infoId(Id const& id) const {
			std::string str;
			for (auto it = m_map_idf_id.begin(); it != m_map_idf_id.end(); ++it) {
				if (it->second == id) {
					std::ostringstream oss;
					oss << id << " - ";
					str = oss.str();
					str += it->first.infoId();
					return str;
				}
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
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key, const int& id, const std::string& idstr) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerId(idcomp, idf);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key, const std::string& idstr, const Id& id) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerId(idcomp, idf);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, detail::IdFormat& idf) {
			registerIdf(idf, idcomp);
		}
	}
}
