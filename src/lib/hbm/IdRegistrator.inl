#include <iterator>
#include "IdRegistrator.h"


namespace piper {
	namespace hbm {

		template< typename T>
		void IdRegistrator<T>::clear() {
			for (map_kw::iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				it->second.clear();
			}
			m_registered.clear();
		}



		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) {
			map_kw::const_iterator it = m_registered.find(idf.k);
			if (it == m_registered.end()) return false;
			else {
				map_idv::const_iterator itv = it->second.find(idf.idv);
				if (itv == it->second.end())
					return false;
				else {
					idpiper = itv->second;
					return true;
				}
			}
		}

		template <typename T>
		bool IdRegistrator<T>::getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) const{
			map_kw::const_iterator it = m_registered.find(idf.k);
			if (it == m_registered.end()) return false;
			else {
				map_idv::const_iterator itv = it->second.find(idf.idv);
				if (itv == it->second.end())
					return false;
				else {
					idpiper = itv->second;
					return true;
				}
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
			for (map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					if (itv->second == idpiper) {
						key = it->first;
						id = itv->first.id;
						if (itv->first.idstr != "none")
							idstr = "";
						else
							idstr = itv->first.idstr;
						return;
					}
				}
			}
		}

		template <typename T>
		void IdRegistrator<T>::getId_FE(const Id& idpiper, std::string& key, std::string& idstr, Id& id) const {
			getId_FE(idpiper, key, idstr, id);
		}


		template <typename T>
		void IdRegistrator<T>::registerIdf(detail::IdFormat& idf, const Id& id) {
			m_registered[idf.k][idf.idv] = id ;
		}


		template <typename T>
		VId IdRegistrator<T>::getIdfromIdFormat(const std::string& key) {
			std::vector<Id> vid;
			map_kw::const_iterator it = m_registered.find(key);
			if (it != m_registered.end()) {
				for (map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv)
					vid.push_back(itv->second);
			}
			return vid;
		}

		template <typename T>
		VId IdRegistrator<T>::getIdfromIdFormat(const std::string& key) const{
			std::vector<Id> vid;
			map_kw::const_iterator it = m_registered.find(key);
			if (it != m_registered.end()) {
				for (map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv)
					vid.push_back(itv->second);
			}
			return vid;
		}

		template <typename T>
		void IdRegistrator<T>::unregisteredId(const std::vector<Id>& vid) {
			for (std::vector<Id>::const_iterator it = vid.begin(); it != vid.end(); ++it) {
				for (map_kw::iterator itt = m_registered.begin(); itt != m_registered.end(); ++itt) {
					for (map_idv::iterator itv = itt->second.begin(); itv != itt->second.end();) {
						if (itv->second == *it)
							itt->second.erase(itv++);
						else
							++itv;
					}
				}
			}
		}

		template <typename T>
		void IdRegistrator<T>::unregisteredId(const Id& vid) {
			std::vector<Id> vvid;
			vvid.push_back(vid);
			IdRegistrator<T>::unregisteredId(vvid);
		}

		template <typename T>
		void IdRegistrator<T>::serializeIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			int maxSize = 100000;
			int count = 0;
			for (map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					vidpiper.push_back(itv->second);
					vidvendor.push_back(itv->first.id);
					vidstrvendor.push_back(itv->first.idstr);
					vkey.push_back(it->first);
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
			for (map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					std::string strcur;
					std::ostringstream oss;
					oss << itv->second << " - ";
					strcur = oss.str();
					strcur += it->first;
					strcur += "-";
					strcur += itv->first.infoId();
					strcur += "\n";
					str += strcur;
				}
			}
			return str;
		}


		template <typename T>
		std::string IdRegistrator<T>::infoId(Id const& id) const {
			std::string str;
			for (map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					if (itv->second == id) {
						std::ostringstream oss;
						oss << itv->second << " - ";
						str = oss.str();
						str += it->first;
						str += "-";
						str += itv->first.infoId();
						str += "\n";
						return str;
					}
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
			return registerIdf(idf, idcomp);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key, const int& id, const std::string& idstr) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerIdf(idf, idcomp);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, const std::string& key, const std::string& idstr, const Id& id) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerIdf(idf, idcomp);
		}

		template <typename T>
		void IdRegistrator<T>::registerId(const Id& idcomp, detail::IdFormat& idf) {
			registerIdf(idf, idcomp);
		}
	}
}
