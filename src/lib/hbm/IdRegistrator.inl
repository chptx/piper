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
        bool IdRegistrator<T, TT>::getIdfromIdFormat(Id& idpiper, const std::string& key, const IdKey& id) {
            typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
            if (it == m_registered.end()) return false;
            else {
                typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(id);
                if (itv == it->second.end())
                    return false;
                else {
                    idpiper = itv->second;
                    return true;
                }
            }
        }

		template <typename T, typename TT>
        bool IdRegistrator<T, TT>::getIdfromIdFormat(Id& idpiper, const std::string& key, const IdKey& id) const {
            typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
            if (it == m_registered.end()) return false;
            else {
                typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(id);
                if (itv == it->second.end())
                    return false;
                else {
                    idpiper = itv->second;
                    return true;
                }
            }
        }


		template <typename T, typename TT>
        void IdRegistrator<T, TT>::getId_FE(const Id& idpiper, std::string& key, IdKey& id) const {
			for (typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
					if (itv->second == idpiper) {
						key = it->first;
						id = itv->first;
						return;
					}
				}
			}
		}


		template <typename T, typename TT>
		VId IdRegistrator<T,TT>::getIdfromIdFormat(const std::string& key) {
			std::vector<Id> vid;
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
			if (it != m_registered.end()) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv)
					vid.push_back(itv->second);
			}
			return vid;
		}

		template <typename T, typename TT>
		VId IdRegistrator<T,TT>::getIdfromIdFormat(const std::string& key) const{
			std::vector<Id> vid;
			typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
			if (it != m_registered.end()) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv)
					vid.push_back(itv->second);
			}
			return vid;
		}

		template <typename T, typename TT>
		void IdRegistrator<T,TT>::unregisteredId(const std::vector<Id>& vid) {
			for (std::vector<Id>::const_iterator it = vid.begin(); it != vid.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_kw::iterator itt = m_registered.begin(); itt != m_registered.end(); ++itt) {
					for (typename IdRegistrator<T, TT>::map_idv::iterator itv = itt->second.begin(); itv != itt->second.end();) {
						if (itv->second == *it)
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
			VId vidpiper, vIdKey;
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
				std::vector<IdKey> idf_list;
				idf_list.reserve(m_registered[*it].size());
				for (auto itt = m_registered[*it].begin(); itt != m_registered[*it].end(); ++itt) {
					idf_list.push_back(itt->first);
				}
				std::sort(idf_list.begin(), idf_list.end());
				//std::map<IdKey, TT*> orderedidv(it->second.begin(), it->second.end());
				for (std::vector<IdKey>::const_iterator itv = idf_list.begin(); itv != idf_list.end(); ++itv) {
					vidpiper.push_back(m_registered[*it][*itv]);
					vIdKey.push_back(itv->id);
                    if (itv->idstr=="")
                        vidstrvendor.push_back("none");
                    else
                        vidstrvendor.push_back(itv->idstr);
					vkey.push_back(*it);
					count++;
					if (count == maxSize) {
						tinyxml2::XMLElement* xmlIdpiper;
						xmlIdpiper = element->GetDocument()->NewElement("idPiper");
						serializeValueCont(xmlIdpiper, vidpiper);
						element->InsertEndChild(xmlIdpiper);

						tinyxml2::XMLElement* xmlIdformat;
						xmlIdformat = element->GetDocument()->NewElement("idFormat");
						serializeValueCont(xmlIdformat, vIdKey);
						element->InsertEndChild(xmlIdformat);

						tinyxml2::XMLElement* xmlName;
						xmlName = element->GetDocument()->NewElement("NameFormat");
						serializeValueCont(xmlName, vidstrvendor);
						element->InsertEndChild(xmlName);

						tinyxml2::XMLElement* xmlKey;
						xmlKey = element->GetDocument()->NewElement("key");
						serializeValueCont(xmlKey, vkey);
						element->InsertEndChild(xmlKey);


						//clear
						count = 0;
						vidpiper.clear();
						vIdKey.clear();
						vidstrvendor.clear();
						vkey.clear();
					}
				}
			}

			if (count != 0) {
				tinyxml2::XMLElement* xmlIdpiper;
				xmlIdpiper = element->GetDocument()->NewElement("idPiper");
				serializeValueCont(xmlIdpiper, vidpiper);
				element->InsertEndChild(xmlIdpiper);

				tinyxml2::XMLElement* xmlIdformat;
				xmlIdformat = element->GetDocument()->NewElement("idFormat");
				serializeValueCont(xmlIdformat, vIdKey);
				element->InsertEndChild(xmlIdformat);

				tinyxml2::XMLElement* xmlName;
				xmlName = element->GetDocument()->NewElement("NameFormat");
				serializeValueCont(xmlName, vidstrvendor);
				element->InsertEndChild(xmlName);

				tinyxml2::XMLElement* xmlKey;
				xmlKey = element->GetDocument()->NewElement("key");
				serializeValueCont(xmlKey, vkey);
				element->InsertEndChild(xmlKey);
			}
		}

		template <typename T, typename TT>
		std::string IdRegistrator<T,TT>::infoIds() const{
			std::string str;
			for (typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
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


		template <typename T, typename TT>
		std::string IdRegistrator<T,TT>::infoId(Id const& id) const {
			std::string str;
			for (typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.begin(); it != m_registered.end(); ++it) {
				for (typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.begin(); itv != it->second.end(); ++itv) {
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


		template <typename T, typename TT>
		void IdRegistrator<T,TT>::registerId(std::shared_ptr<TT> idcomp, const std::string& key) {
			VId vid = getIdfromIdFormat(key);
			IdKey idk;
			if (vid.size() > 0) {
				std::sort(vid.begin(), vid.end());
                idk = IdKey( vid.back() + 1);
			}
			else
                idk = IdKey(0);
			return registerId( idcomp, key, idk);
		}


		template <typename T, typename TT>
        void IdRegistrator<T, TT>::registerId(std::shared_ptr<TT> piper, const std::string& key, const IdKey& id) {
            m_registered[key][id] = piper->getId();
		}



		//template <typename T, typename TT>
		//TT* IdRegistrator<T, TT>::get(const std::string& key, const IdKey& id) {
  //          typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
  //          if (it == m_registered.end()) return nullptr;
  //          else {
  //              typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(id);
  //              if (itv == it->second.end())
  //                  return nullptr;
  //              else {
  //                  return itv->second;
  //              }
  //          }
		//}


		//template <typename T, typename TT>
  //      unsigned int IdRegistrator<T, TT>::get(const std::string& key, const IdKey& id) const {
  //          typename IdRegistrator<T, TT>::map_kw::const_iterator it = m_registered.find(key);
  //          if (it == m_registered.end()) return nullptr;
  //          else {
  //              typename IdRegistrator<T, TT>::map_idv::const_iterator itv = it->second.find(id);
  //              if (itv == it->second.end())
  //                  return nullptr;
  //              else {
  //                  return itv->second;
  //              }
  //          }
		//}


	}
}
