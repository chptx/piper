#include <iterator>
#include "IdRegistrator.h"


namespace piper {
	namespace hbm {

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::clear() {
			for (typename IdRegistrator<T, TT>::map_kw::iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				it->second.clear();
			}
			m_registered.clear();
		}



		template <typename T, typename TT>
		bool IdRegistrator<T,TT>::getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) {
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(idf.k);
			if (it == m_registered.end()) return false;
			else {
				typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(idf.idv);
				if (itv == it->second.end())
					return false;
				else {
					idpiper = itv->second->getId();
					return true;
				}
			}
		}

		template <typename T, typename TT>
		bool IdRegistrator<T,TT>::getIdfromIdFormat(Id& idpiper, const detail::IdFormat& idf) const{
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(idf.k);
			if (it == m_registered.end()) return false;
			else {
				typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(idf.idv);
				if (itv == it->second.end())
					return false;
				else {
					idpiper = itv->second->getId();
					return true;
				}
			}
		}

		template <typename T, typename TT>
		bool IdRegistrator<T,TT>::getIdfromIdFormat(Id& idpiper, const std::string& key, const int& id, const std::string& idstr) {
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T, typename TT>
		bool IdRegistrator<T,TT>::getIdfromIdFormat(Id& idpiper, const std::string& key, const int& id, const std::string& idstr) const {
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T, typename TT>
		bool IdRegistrator<T,TT>::getIdfromIdFormat(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id) {
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T, typename TT>
		bool IdRegistrator<T,TT>::getIdfromIdFormat(Id& idpiper, const std::string& key, const std::string& idstr, const Id& id) const{
			return getIdfromIdFormat(idpiper, detail::IdFormat(key, id, idstr));
		}

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::getId_FE(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const {
			for (typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					if (itv->second->getId() == idpiper) {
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

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::getId_FE(const Id& idpiper, std::string& key, std::string& idstr, Id& id) const {
			getId_FE(idpiper, key, idstr, id);
		}


		template <typename T, typename TT>
		void IdRegistrator<T,TT>::registerIdf(const detail::IdFormat& idf, TT* piper) {
			m_registered[idf.k][idf.idv] = piper;
		}


		template <typename T, typename TT>
		VId IdRegistrator<T,TT>::getIdfromIdFormat(const std::string& key) {
			std::vector<Id> vid;
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
			if (it != m_registered.end()) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv)
					vid.push_back(itv->second->getId());
			}
			return vid;
		}

		template <typename T, typename TT>
		VId IdRegistrator<T,TT>::getIdfromIdFormat(const std::string& key) const{
			std::vector<Id> vid;
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
			if (it != m_registered.end()) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv)
					vid.push_back(itv->second->getId());
			}
			return vid;
		}

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::unregisteredId(const std::vector<Id>& vid) {
			for (std::vector<Id>::const_iterator it = vid.begin(); it != vid.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_kw::iterator itt = m_registered.begin(); itt != m_registered.end(); ++itt) {
					for (typename IdRegistrator<T, TT>::map_idv::iterator itv = itt->second.begin(); itv != itt->second.end();) {
						if (itv->second->getId() == *it)
							itt->second.erase(itv++);
						else
							++itv;
					}
				}
			}
		}

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::unregisteredId(const Id& vid) {
			std::vector<Id> vvid;
			vvid.push_back(vid);
			IdRegistrator<T,TT>::unregisteredId(vvid);
		}

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::serializeIdXml(tinyxml2::XMLElement* element) {
			VId vidpiper, vidvendor;
			std::vector<std::string> vkey, vidstrvendor;
			int maxSize = 100000; 
			int count = 0;

			std::vector<std::string> k_list;
			k_list.reserve(m_registered.size());
			for (auto it = m_registered.begin(); it != m_registered.end(); ++it) {
				k_list.push_back(it->first);
			}
			std::sort(k_list.begin(), k_list.end());
			for (std::vector<std::string>::const_iterator it = k_list.begin(); it != k_list.end(); ++it) {
				std::vector<detail::IdVendor> idf_list;
				idf_list.reserve(m_registered[*it].size());
				for (auto itt = m_registered[*it].begin(); itt != m_registered[*it].end(); ++itt) {
					idf_list.push_back(itt->first);
				}
				std::sort(idf_list.begin(), idf_list.end());
				//std::map<detail::IdVendor, TT*> orderedidv(it->second.begin(), it->second.end());
				for (std::vector<detail::IdVendor>::const_iterator itv = idf_list.begin(); itv != idf_list.end(); ++itv) {
					vidpiper.push_back(m_registered[*it][*itv]->getId());
					vidvendor.push_back(itv->id);
					vidstrvendor.push_back(itv->idstr);
					vkey.push_back(*it);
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

		template <typename T, typename TT>
		void IdRegistrator<T, TT>::parseIdXml(tinyxml2::XMLElement* element, VId& vid, std::vector<detail::IdFormat>& vidf) {
			VId vidvendor;
			std::vector<std::string> vkey, vidstrvendor;

			tinyxml2::XMLElement* etlparse = element->FirstChildElement("idPiper");
			while (etlparse != nullptr) {
				VId tmp;
				parseIds(tmp, etlparse);
				vid.insert(vid.end(), tmp.begin(), tmp.end());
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
			//VId::const_iterator itvid;
			VId::const_iterator itvidvendor;
			std::vector<std::string>::const_iterator itvidstrvendor = vidstrvendor.begin();
			std::vector<std::string>::const_iterator itvkey = vkey.begin();
			for (itvidvendor = vidvendor.begin(); itvidvendor != vidvendor.end(); ++itvidvendor) {
				detail::IdFormat idf(*itvkey, *itvidvendor, *itvidstrvendor);	
				vidf.push_back(idf);
				//registerIdf(idf, femodel->get<TT>(*itvidpiper));
				//++itvidvendor;
				++itvidstrvendor;
				++itvkey;
			}
		}

		template <typename T, typename TT>
		std::string IdRegistrator<T,TT>::infoIds() const{
			std::string str;
			for (typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					std::string strcur;
					std::ostringstream oss;
					oss << itv->second->getId() << " - ";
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


		template <typename T, typename TT>
		std::string IdRegistrator<T,TT>::infoId(Id const& id) const {
			std::string str;
			for (typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					if (itv->second->getId() == id) {
						std::ostringstream oss;
						oss << itv->second->getId() << " - ";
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


		template <typename T, typename TT>
		void IdRegistrator<T,TT>::registerId(TT* idcomp, const std::string& key) {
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


		template <typename T, typename TT>
		void IdRegistrator<T,TT>::registerId(TT* idcomp, const std::string& key, const int& id, const std::string& idstr) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerIdf(idf, idcomp);
		}


		template <typename T, typename TT>
		void IdRegistrator<T,TT>::registerId(TT* idcomp, const std::string& key, const std::string& idstr, const Id& id) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return registerIdf(idf, idcomp);
		}


		template <typename T, typename TT>
		void IdRegistrator<T,TT>::registerId(TT* idcomp, detail::IdFormat& idf) {
			registerIdf(idf, idcomp);
		}

		template <typename T, typename TT>
		TT* IdRegistrator<T, TT>::get(const detail::IdFormat& idf) {
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(idf.k);
			if (it == m_registered.end()) return nullptr;
			else {
				typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(idf.idv);
				if (itv == it->second.end())
					return nullptr;
				else {
					return itv->second;
				}
			}
		}


		template <typename T, typename TT>
		TT* IdRegistrator<T, TT>::get(const std::string& key, const Id& id, const std::string& idstr = "none") {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return get(idf);
		}

		template <typename T, typename TT>
		TT* IdRegistrator<T, TT>::get(const std::string& key, const std::string& idstr, const Id& id = -1) {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return get(idf);
		}

		template <typename T, typename TT>
		const TT* IdRegistrator<T, TT>::get(const detail::IdFormat& idf) const {
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(idf.k);
			if (it == m_registered.end()) return nullptr;
			else {
				typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(idf.idv);
				if (itv == it->second.end())
					return nullptr;
				else {
					return itv->second;
				}
			}
		}


		template <typename T, typename TT>
		const TT* IdRegistrator<T, TT>::get(const std::string& key, const Id& id, const std::string& idstr = "none") const {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return get(idf);
		}

		template <typename T, typename TT>
		const TT* IdRegistrator<T, TT>::get(const std::string& key, const std::string& idstr, const Id& id = -1) const {
			detail::IdFormat idf = detail::IdFormat(key, id, idstr);
			return get(idf);
		}

	}
}
