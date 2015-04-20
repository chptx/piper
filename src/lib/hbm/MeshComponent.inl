#include <iterator>

namespace piper {
	namespace hbm {

		template <typename T>
		unsigned int IdGenerator<T>::cs_count_ =-1;
		template <typename T>
		std::map<IdFormat, unsigned int, IdFormatCompare > IdGenerator<T>::m_map_idf_id;
		template <typename T>
		std::map<unsigned int, IdFormat> IdGenerator<T>::m_map_id_idf;

		template <typename T>
		VId IdGenerator<T>::getIdfromIdFormat( const std::string& key) {
			std::vector<Id> vid;
			//std::vector<string> vidstr;
			std::map<IdFormat, unsigned int, IdFormatCompare>::const_iterator it;
			for (it=m_map_idf_id.begin(); it!=m_map_idf_id.end(); ++it) {
				if ((it->first).m_k() == key)
					vid.push_back( it->second);
			}
			return vid;
		}

		template <typename T>
		void IdGenerator<T>::unregisteredId( const std::vector<Id>& vid) {			
			for (std::vector<Id>::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
				IdFormat idf;
				idf =  m_map_id_idf[ *it];
				m_map_id_idf.erase( *it);
				m_map_idf_id.erase ( idf);
			}
			if (m_map_id_idf.size()>0)
				cs_count_= m_map_id_idf.rbegin()->first;
			else
				cs_count_ = -1;

		}


		template <typename T>
		void IdGenerator<T>::serializeIdXml(tinyxml2::XMLElement* element) {
			std::vector<unsigned int> vidpiper, vidvendor;
			std::vector<std::string> vkey;
			std::map<unsigned int, IdFormat>::const_iterator it;
			for (it=m_map_id_idf.begin(); it!=m_map_id_idf.end(); ++it ) {

			}
		}



	}
}
